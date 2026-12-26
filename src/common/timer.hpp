// Wall-clock timing with std::chrono::steady_clock, which never jumps when the
// system clock is adjusted.
#pragma once

#include <chrono>

namespace common {

class Timer {
public:
    void start() { begin_ = Clock::now(); }
    // Seconds since the last start().
    double seconds() const {
        return std::chrono::duration<double>(Clock::now() - begin_).count();
    }

private:
    using Clock = std::chrono::steady_clock;
    Clock::time_point begin_ = Clock::now();
};

}  // namespace common
