//
// Created by 25738 on 2026/10/25.
//

#include "Timer.h"
#include <SDL3/SDL_timer.h>

namespace engine::core {

    void Timer::update() {
        end_time_ = SDL_GetTicksNS();

        auto elapsed = end_time_ - start_time_;
        if (elapsed < target_frame_time_) {
            SDL_DelayNS(target_frame_time_ - elapsed);
            delta_time_ = target_frame_time_ / 1.0e9;
        }
        else {
            delta_time_ = elapsed / 1.0e9;
        }
        start_time_ = SDL_GetTicksNS();
    }

    float Timer::getDeltaTime() const{
        return delta_time_*time_scale_;
    }

    float Timer::getUnscaledDeltaTime() const {
        return delta_time_;
    }

    void Timer::setFPS(int fps) {
        target_fps_ = fps;
        target_frame_time_ = 1.0e9/target_fps_;
    }

    void Timer::setTimeScale(float scale) {
        time_scale_ = scale;
    }
}
