// SPDX-License-Identifier: Apache-2.0
#include "Capacitor.h"
#include <vector>
#include <cstdio>
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"Failed at %d: %s\n",__LINE__,#x); return 1; } } while(0)
using namespace flux;

int main() {
    for (int w : {135,180}) {
        int h=w==135?240:320;
        Capacitor p,q;
        CHECK(!p.begin(0,0));
        CHECK(p.begin(w,h) && q.begin(w,h));
        CHECK(p.phase()==Phase::Idle && p.speed()==0);
        CHECK(!p.shake(0,0,1) && p.shake(2.2f,0,0));
        CHECK(!p.shake(0,0,3) && !p.shake(0,0,1) && p.shake(0,0,-3));
        p.update(config::IdleMs);
        CHECK(p.phase()==Phase::Ramp);
        p.update(config::RampMs-1);
        p.trigger();
        CHECK(p.speed()==87);
        p.update(1);
        CHECK(p.phase()==Phase::Jump && p.speed()==88);
        for (int t=0;t<5600;t+=50) q.update(50);
        std::vector<uint16_t> a(w*h),b(w*h),guard(w*h+2,1234);
        p.composeRows(0,h,a.data());
        q.composeRows(0,h,b.data());
        CHECK(a==b);
        for (int y=0;y<h;y+=7)
            p.composeRows(y,h-y<7?h-y:7,guard.data()+1+y*w,true);
        CHECK(guard.front()==1234 && guard.back()==1234);
        for (int i=0;i<w*h;i++) CHECK(guard[i+1]==uint16_t((a[i]<<8)|(a[i]>>8)));
        p.update(config::JumpMs);
        CHECK(p.phase()==Phase::Cool);
        p.update(config::CoolMs);
        CHECK(p.phase()==Phase::Idle);
        p.toggleAuto();
        p.update(5000);
        CHECK(!p.automatic() && p.phase()==Phase::Idle);
        p.trigger();
        CHECK(p.phase()==Phase::Ramp);
        p.update(UINT32_MAX);
        CHECK(p.phase()==Phase::Idle);
    }
}
