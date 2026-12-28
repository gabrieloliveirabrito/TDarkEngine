#pragma once

#include <cstddef>
#include <cstdint>
#include <unordered_map>

namespace TDarkEngine::Timing {
    using TimerId = std::uint64_t;

    struct TimerInfo {
        float elapsed = 0.0f;
        float duration = 0.0f;
        float progress = 0.0f;
        bool running = false;
        bool finished = false;
        std::uint64_t cycles = 0;
    };

    class TimerManager {
    public:
        TimerId Create(float durationSeconds, bool looping);
        bool Destroy(TimerId id);
        bool Reset(TimerId id);
        bool SetPaused(TimerId id, bool paused);
        bool SetLooping(TimerId id, bool looping);
        bool GetInfo(TimerId id, TimerInfo& outInfo) const;

        void Update(float deltaSeconds);
        std::size_t Count() const { return timers.size(); }

    private:
        struct Timer {
            float duration = 0.0f;
            float elapsed = 0.0f;
            float progress = 0.0f;
            bool looping = false;
            bool running = true;
            bool finished = false;
            std::uint64_t cycles = 0;
        };

        std::unordered_map<TimerId, Timer> timers;
        TimerId nextId = 1;
    };
}
