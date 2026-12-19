#include "scroll.h"
#include <iostream>
int main() {
    using namespace Phoenix;
    Gesture g;
    g.press();
    if (g.stopOnRelease(0, 10))
        return 4; // click latches
    g.move(90, 10);
    if (g.held || g.dragged)
        return 5; // toggle mode
    g.press();
    g.move(10, 10);
    if (g.stopOnRelease(-3, 10))
        return 6; // jitter
    g.press();
    g.move(-11, 10);
    if (!g.stopOnRelease(-11, 10))
        return 7;
    g.press();
    g.move(23, 10);
    g.move(0, 10);
    if (!g.stopOnRelease(0, 10))
        return 8;
    g.press();
    if (!g.stopOnRelease(12, 10))
        return 9; // fast release
    g.press();
    g.move(17, 20);
    if (g.stopOnRelease(17, 20))
        return 10;
    g.press();
    g.move(-50, 10);
    g = {};
    if (g.stopOnRelease(50, 10))
        return 11;
    Motion m;
    if (!matches("com.discord.libdiscord") || !matches("discord-phoenix") || matches("discord") ||
        matches("brave") || matches("discord-phoenix-test") || matches(""))
        return 1;
    if (m.velocity(10) || m.velocity(-9) || m.velocity(50) != 192 || m.velocity(-100) != -792 ||
        m.velocity(500) != 3200 || m.step(500, 1) > 113 || m.step(20, -1) != 0)
        return 2;
    for (int i = 1; i <= 2000; ++i)
        if (m.velocity(i) < m.velocity(i - 1) || m.velocity(i) != -m.velocity(-i))
            return 3;
    std::cout << "Target matching, dead zone, direction, acceleration, cap and stall handling passed\n";
}
