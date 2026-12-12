// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <stdint.h>
#include <memory>
#include "Config.h"

namespace flux {
enum class Phase { Idle, Ramp, Jump, Cool };
class Capacitor {
public:
    bool begin(int width,int height);
    void update(uint32_t dt);
    void trigger();
    bool shake(float x,float y,float z);
    void toggleAuto() { auto_=!auto_; }
    bool automatic() const { return auto_; }
    Phase phase() const;
    int speed() const;
    int width() const { return w_; }
    int height() const { return h_; }
    size_t memoryBytes() const { return sizeof(*this)+135*240*3; }
    void composeRows(int y,int count,uint16_t* out,bool swap=false) const;

private:
    int w_=0,h_=0;
    uint32_t time_=0;
    bool auto_=true, armed_=true;
    std::unique_ptr<uint16_t[]> pixels_;
    std::unique_ptr<uint8_t[]> light_;
    void bake();
    void display();
    void glow(int x,int y,int radius,int power);
    void box(int x,int y,int w,int h,uint16_t color);
    void disc(int x,int y,int radius,uint16_t color);
    void label(int x,int y,const char* s,uint16_t c);
};
}
