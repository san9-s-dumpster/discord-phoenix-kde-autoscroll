#pragma once
#include <algorithm>
#include <cmath>
#include <string_view>
namespace Phoenix {
inline bool matches(std::string_view id) {
    return id == "com.discord.libdiscord" || id == "discord-phoenix" || id == "discord_phoenix";
}
// Latch vertical motion until release, even if the pointer returns to the origin.
struct Gesture {
    bool held = false, dragged = false;
    void press() {
        held = true;
        dragged = false;
    }
    void move(double dy, double dead) {
        if (held && std::abs(dy) > dead)
            dragged = true;
    }
    bool stopOnRelease(double dy, double dead) {
        move(dy, dead);
        bool stop = held && dragged;
        held = dragged = false;
        return stop;
    }
};
struct Motion {
    double dead = 10, gain = 1, cap = 3200;
    double velocity(double dy) const {
        if (std::abs(dy) <= dead)
            return 0;
        return std::copysign(std::min(cap, gain * 0.08 * (dy * dy - dead * dead)), dy);
    }
    double step(double dy, double seconds) const { return velocity(dy) * std::clamp(seconds, 0., 0.035); }
};
} // namespace Phoenix
