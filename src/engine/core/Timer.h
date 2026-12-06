
#ifndef SUNNYLAND_TIMER_H
#define SUNNYLAND_TIMER_H

#include <SDL3/SDL_stdinc.h>

namespace engine::core {

    class Timer final{

    private:
        Uint64 start_time_ = 0;
        Uint64 end_time_ = 0;
        float delta_time_ = 0.0f;
        float time_scale_ = 1.0f;

        int target_fps_ = 0;
        unsigned long long target_frame_time_ = 0;

    public:
        Timer() = default;

        Timer(const Timer&) = delete;
        Timer& operator=(const Timer&) = delete;
        Timer(Timer&&) = delete;
        Timer& operator=(Timer&&) = delete;

        void update();

        [[nodiscard]] float getDeltaTime() const;

        [[nodiscard]] float getUnscaledDeltaTime()const;

        void setFPS(int fps);

        void setTimeScale(float scale);
    };



}



#endif //SUNNYLAND_TIMER_H
