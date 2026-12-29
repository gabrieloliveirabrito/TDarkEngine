#include <Timing/TimerManager.h>
#include <algorithm>
#include <cmath>

namespace TDarkEngine::Timing {
    TimerId TimerManager::Create(float durationSeconds, bool looping) {
        Timer timer;
        timer.duration = std::max(0.0f, durationSeconds);
        timer.looping = looping && timer.duration > 0.0f;
        const TimerId id = nextId++;
        timers.emplace(id, timer);
        return id;
    }

    bool TimerManager::Destroy(TimerId id) {
        return timers.erase(id) > 0;
    }

    bool TimerManager::Reset(TimerId id) {
        const auto it = timers.find(id);
        if (it == timers.end()) return false;
        Timer& timer = it->second;
        timer.elapsed = 0.0f;
        timer.progress = 0.0f;
        timer.cycles = 0;
        timer.finished = false;
        timer.running = true;
        return true;
    }

    bool TimerManager::SetPaused(TimerId id, bool paused) {
        const auto it = timers.find(id);
        if (it == timers.end()) return false;
        Timer& timer = it->second;
        if (!paused && timer.finished) return true;
        timer.running = !paused;
        return true;
    }

    bool TimerManager::SetLooping(TimerId id, bool looping) {
        const auto it = timers.find(id);
        if (it == timers.end()) return false;
        Timer& timer = it->second;
        timer.looping = looping && timer.duration > 0.0f;
        return true;
    }

    bool TimerManager::GetInfo(TimerId id, TimerInfo& outInfo) const {
        const auto it = timers.find(id);
        if (it == timers.end()) return false;
        const Timer& timer = it->second;
        outInfo.elapsed = timer.elapsed;
        outInfo.duration = timer.duration;
        outInfo.progress = timer.progress;
        outInfo.running = timer.running;
        outInfo.finished = timer.finished;
        outInfo.cycles = timer.cycles;
        return true;
    }

    void TimerManager::Update(float deltaSeconds) {
        if (deltaSeconds <= 0.0f) return;

        for (auto& entry : timers) {
            Timer& timer = entry.second;
            if (!timer.running) continue;

            timer.elapsed += deltaSeconds;
            if (timer.duration <= 0.0f) continue;

            if (timer.elapsed >= timer.duration) {
                if (timer.looping) {
                    const std::uint64_t completed = static_cast<std::uint64_t>(
                        std::floor(timer.elapsed / timer.duration));
                    timer.cycles += completed;
                    timer.elapsed = std::fmod(timer.elapsed, timer.duration);
                } else {
                    timer.elapsed = timer.duration;
                    timer.finished = true;
                    timer.running = false;
                }
            }
            timer.progress = std::clamp(timer.elapsed / timer.duration, 0.0f, 1.0f);
        }
    }
}
