// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <M5Unified.h>
#include "Capacitor.h"
namespace flux {
class CapacitorSound {
    uint32_t last_ = 0;
    bool enabled_ = false;
public:
    void begin() {
        enabled_ = config::SoundEnabled && M5.Speaker.isEnabled();
        if (enabled_) M5.Speaker.setVolume(config::SoundVolume);
    }
    void update(const Capacitor& scene, uint32_t now) {
        if (!enabled_ || now-last_ < 90) return;
        last_=now;
        if (scene.phase()==Phase::Ramp) M5.Speaker.tone(180+scene.speed()*10, 48, 0, true);
        if (scene.phase()==Phase::Jump) M5.Speaker.tone(1400, 80, 0, true);
    }
    void click() {
        if (enabled_) M5.Speaker.tone(1140, 55, 0, true);
    }
};
}
