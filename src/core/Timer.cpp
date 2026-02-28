#include "core/Timer.h"

namespace tetris {
namespace core {

Timer::Timer(double tickIntervalMs) : m_intervalMs(tickIntervalMs) {
    reset();
}

void Timer::reset() {
    m_lastTime = std::chrono::steady_clock::now();
}

void Timer::setInterval(double ms) {
    m_intervalMs = ms;
}

bool Timer::tick() {
    auto now = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> elapsed = now - m_lastTime;
    
    if (elapsed.count() >= m_intervalMs) {
        m_lastTime = now;
        return true;
    }
    
    return false;
}

} // namespace core
} // namespace tetris
