// Copyright 2026 Luis Llamas. SPDX-License-Identifier: Apache-2.0
// Original procedural flux capacitor, with the bitmap font adapted from ESP32-EnterpriseD.
#include "Capacitor.h"
#include <new>
#include <math.h>
#include <string.h>
#include <algorithm>

namespace flux {
constexpr int W=135,H=240,CX=67,CY=113;
constexpr uint32_t start=config::IdleMs, jump=start+config::RampMs;
constexpr uint32_t cool=jump+config::JumpMs, cycle=cool+config::CoolMs;
static_assert(config::RampMs && config::JumpMs && config::CoolMs && config::IdleMs,"Positive durations required");
struct Point { int x,y; };
constexpr Point tips[]={{25,66},{109,66},{67,184}};
static int sat(int n) { return n<0?0:n>255?255:n; }
static uint16_t rgb(int r,int g,int b) {
    return uint16_t((sat(r)>>3)<<11 | (sat(g)>>2)<<5 | (sat(b)>>3));
}
bool Capacitor::begin(int w,int h) {
    if (w<90 || w>270 || h<160 || h>480) return false;
    pixels_.reset(new(std::nothrow) uint16_t[W*H]);
    light_.reset(new(std::nothrow) uint8_t[W*H]);
    if (!pixels_ || !light_) return false;
    w_=w; h_=h; time_=0; auto_=config::AutoStart; armed_=true;
    bake();
    update(0);
    return true;
}
Phase Capacitor::phase() const {
    return time_<start?Phase::Idle:time_<jump?Phase::Ramp:time_<cool?Phase::Jump:Phase::Cool;
}
int Capacitor::speed() const {
    if (time_<start) return 0;
    if (time_<jump) return int(88*(time_-start)/config::RampMs);
    if (time_<cool) return 88;
    return int(88*(cycle-time_)/config::CoolMs);
}
bool Capacitor::shake(float x,float y,float z) {
    float g2=x*x+y*y+z*z;
    if (g2<1.44f) armed_=true;
    if (!armed_ || g2<config::ShakeG*config::ShakeG) return false;
    armed_=false;
    return true;
}
void Capacitor::trigger() {
    if (phase()==Phase::Idle) time_=start;
}
void Capacitor::box(int x,int y,int w,int h,uint16_t c) {
    for (int j=y;j<y+h;j++) for (int i=x;i<x+w;i++)
        if (unsigned(i)<W && unsigned(j)<H) pixels_[j*W+i]=c;
}
void Capacitor::disc(int x,int y,int r,uint16_t c) {
    for (int j=-r;j<=r;j++) for (int i=-r;i<=r;i++)
        if (i*i+j*j<=r*r) box(x+i,y+j,1,1,c);
}
void Capacitor::label(int x,int y,const char* s,uint16_t c) {
    static const char keys[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static const uint16_t glyphs[]={
        075557,026227,071747,071717,055711,074717,074757,071111,075757,075717,
        027575,065656,074447,065556,074647,074644,074557,055755,072227,011157,
        055655,044447,057755,057775,075557,075744,075573,075765,074717,072222,
        055557,055552,055775,055255,055222,071247
    };
    for (;*s;s++,x+=4) {
        const char* p=strchr(keys,*s);
        if (!p) continue;
        for (int j=0;j<5;j++) for (int i=0;i<3;i++)
            if (glyphs[p-keys] & (1<<(14-3*j-i))) box(x+i,y+j,1,1,c);
    }
}

void Capacitor::bake() {
    // Rounded gasket and recessed glass with diagonal reflections.
    for (int y=0;y<H;y++) for (int x=0;x<W;x++) {
        int dx=std::max(0,abs(x-CX)-32),dy=std::max(0,abs(y-116)-65);
        float d=sqrtf(float(dx*dx+dy*dy));
        int grain=((x*713+y*97+x*y*33)%13)-6;
        int v=86+grain+(x<3 || y<2?70:0)-(x>131 || y>237?36:0);
        uint16_t c=rgb(v,v+1,v+2);
        if (d<32) {
            v=int(11+1.6f*(d-25)*(d-25))+grain/2;
            c=rgb(v,v,v+3);
        }
        if (d<24) {
            int reflection=std::max(0,23-abs(2*x+y-126));
            reflection+=std::max(0,60-4*abs(abs(x-CX)-55)-abs(y-175));
            v=34+grain/2+reflection+int(d*.55f);
            c=rgb(v,v+6,v+24);
        }
        pixels_[y*W+x]=c;
    }
    for (int x:{7,127}) for (int y:{10,226}) {
        disc(x,y,4,rgb(29,31,34)); disc(x,y-1,3,rgb(174,172,161));
        box(x-2,y-1,5,1,rgb(48,46,43));
    }
    for (auto p:tips) {
        // Metal mounting discs and small slotted screws.
        disc(p.x+1,p.y+3,14,rgb(14,18,31));
        for (int j=-13;j<=13;j++) for (int i=-13;i<=13;i++) {
            if (i*i+j*j>169) continue;
            int v=131-3*j-i+(i*i+j*j>143?28:0);
            box(p.x+i,p.y+j,1,1,rgb(v,v,v-6));
        }
        for (int i:{-9,9}) {
            disc(p.x+i,p.y-4,2,rgb(66,63,72));
            box(p.x+i-1,p.y-5,3,1,rgb(187,188,190));
        }
        // Parallel edges and bright collars of the glass tubes.
        for (int pass=0;pass<4;pass++) for (int t=0;t<=100;t++) {
            int x=CX+(p.x-CX)*t/100, y=CY+(p.y-CY)*t/100;
            bool collar=(t>=25 && t<30) || (t>69 && t<74);
            int r=t>=25 && t<74?3:2;
            if (pass==0) disc(x+1,y+2,r+1,rgb(20,25,42));
            if (pass==1) disc(x,y,r,collar?rgb(248,240,217):rgb(158,174,205));
            if (pass==2) disc(x,y,r-1,collar?rgb(168,167,158):rgb(79,98,132));
            if (pass==3) box(x-1,y,1,1,rgb(196,214,238));
        }
    }
    disc(CX,CY,4,rgb(228,235,255));
    // Flexible leads with cast shadows, rubber boots and small highlights.
    for (auto p:tips) {
        for (int pass=0;pass<4;pass++) for (int t=0;t<=60;t++) {
            float u=t/60.f;
            int x=p.x+(p.y>CY?int(39*u):int((p.x<CX?-1:1)*5*sinf(u*3.6f)));
            int y=p.y+(p.y>CY?int(4*sinf(u*2.7f)):int(46*u-3*powf(u,16)));
            if (pass==0) disc(x+2,y+4,3,rgb(21,24,39));
            if (pass==1) disc(x,y,2,rgb(147,93,30));
            if (pass==2) disc(x,y,1,rgb(248,197,75));
            if (pass==3) box(x-1,y-1,1,1,rgb(255,239,155));
        }
        for (int pass=0;pass<3;pass++) for (int t=0;t<=12;t++) {
            int x=p.x+(p.y>CY?t:(p.x<CX?-1:1)*t/5),y=p.y+(p.y>CY?t/9:t);
            if (pass==0) disc(x,y,5-t/6,rgb(119,34,40));
            if (pass==1) disc(x-1,y-1,4-t/6,rgb(201,54,60));
            if (pass==2) disc(x-2,y-2,2-t/6,rgb(244,111,103));
        }
    }
    uint16_t paint=rgb(171,43,29), ink=rgb(255,228,196);
    box(13,4,109,9,paint); label(16,6,"DISCONNECT CAPACITOR DRIVE",ink);
    box(37,13,61,9,paint); label(40,15,"BEFORE OPENING",ink);
    box(22,144,91,9,paint); label(24,146,"SHIELD EYES FROM LIGHT",ink);
}

void Capacitor::display() {
    box(19,215,97,21,rgb(23,18,16));
    uint16_t amber=rgb(255,142,36);
    label(25,223,auto_?"AUTO":"MAN",amber);
    label(90,223,"MPH",amber);
    static const int segments[]={63,6,91,79,102,109,125,7,127,111};
    int mph=speed();
    for (int i=0;i<2;i++) {
        int x=52+i*15,mask=segments[i?mph%10:mph/10];
        for (int k=0;k<7;k++) {
            uint16_t c=(mask&(1<<k))?rgb(255,71,26):rgb(69,28,21);
            if (k%3==0) box(x+1,217+(k==0?0:k==3?14:7),8,2,c);
            else box(x+(k<3?9:0),219+(k==2 || k==4?7:0),2,5,c);
        }
    }
}

void Capacitor::glow(int x,int y,int r,int power) {
    int rr=r*r;
    for (int j=-r;j<=r;j++) for (int i=-r;i<=r;i++) {
        int f=rr-i*i-j*j;
        if (f<=0 || unsigned(x+i)>=W || unsigned(y+j)>=H) continue;
        auto& p=light_[(y+j)*W+x+i];
        p=uint8_t(sat(p+power*f/rr*f/rr));
    }
}

void Capacitor::update(uint32_t dt) {
    if (auto_) time_=(time_+dt%cycle)%cycle;
    else if (time_<start) time_=(time_+dt%start)%start;
    else if (dt>=cycle-time_) time_=0;
    else time_+=dt;
    memset(light_.get(),0,W*H);
    display();
    float energy=speed()/88.f;
    float t=time_*.001f;
    // Integrate the changing pulse rate, keeping all three fronts in phase.
    float a=std::min<uint32_t>(config::RampMs,time_>start?time_-start:0u)*.001f;
    float b=std::min<uint32_t>(config::JumpMs,time_>jump?time_-jump:0u)*.001f;
    float c=(time_>cool?time_-cool:0u)*.001f;
    float wave=fmodf(t+3*(a*a*500/config::RampMs+b+c-c*c*500/config::CoolMs),1.f);
    float burst=phase()==Phase::Jump?sinf(3.14159265f*b*1000/config::JumpMs):0.f;
    for (auto p:tips) {
        for (int k=0;k<=32;k++) {
            float u=k/32.f;
            int x=CX+int((p.x-CX)*u*.77f),y=CY+int((p.y-CY)*u*.77f);
            float d=fabsf(u+wave-1);
            float pulse=std::max(0.f,1-d*6);
            int power=int(9+22*energy+150*pulse+110*burst);
            glow(x,y,5,power);
            glow(x,y,13,power/10);
        }
    }
    glow(CX,CY,25,int(28+energy*65+burst*145));
    glow(CX,CY,7,185);
    glow(CX,CY,62,int(105*burst));
}

void Capacitor::composeRows(int y,int count,uint16_t* out,bool swap) const {
    if (!out || y<0 || y>=h_ || count<1 || count>h_-y) return;
    for (int j=y;j<y+count;j++) {
        int row=j*H/h_;
        for (int i=0;i<w_;i++) {
            int x=i*W/w_,index=row*W+x;
            uint16_t c=pixels_[index];
            int l=light_[index];
            if (l && !(row>=144 && row<153 && x>=22 && x<113))
                c=rgb((c>>11)*8+l,((c>>5)&63)*4+l*3/2,(c&31)*8+l*2);
            *out++=swap?uint16_t((c<<8)|(c>>8)):c;
        }
    }
}
}
