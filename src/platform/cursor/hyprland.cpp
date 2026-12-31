#ifdef __linux__

#include "platform/cursor/source.h"

#include <unistd.h>

#include <cstdio>
#include <sstream>

const int MONITOR_CHECK = 300;  // looks at the cursor between two looks at the monitors

// Hyprland answers one question for each connection.
static std::string ask(const std::string &question) {
    std::string answer;
    int connection = connectTo(
        runtimeFile("hypr/" + environment("HYPRLAND_INSTANCE_SIGNATURE") + "/.socket.sock"));
    if (connection < 0) return answer;
    if (sendAll(connection, question.data(), question.size()))
        while (!isStopping() && receive(connection, answer)) {}
    close(connection);
    return answer;
}

// The answer has these lines for each monitor, in this order:
//     1920x1080@60.00000 at 0x0
//     scale: 1.00
//     transform: 0
static Desktop findMonitors() {
    Desktop desktop;
    std::istringstream answer(ask("monitors"));
    float width = 0, height = 0, x = 0, y = 0, scale = 1;
    int transform;
    for (std::string line; std::getline(answer, line);) {
        sscanf(line.c_str(), " %fx%f@%*f at %fx%f", &width, &height, &x, &y);
        sscanf(line.c_str(), " scale: %f", &scale);
        if (sscanf(line.c_str(), " transform: %d", &transform) != 1 || scale <= 0) continue;
        bool onItsSide = transform % 2;
        if (onItsSide) std::swap(width, height);
        desktop.addMonitor(x, y, width / scale, height / scale);
    }
    return desktop;
}

void followHyprland() {
    Desktop desktop;
    for (int count = 0; !isStopping(); count++) {
        if (count % MONITOR_CHECK == 0) desktop = findMonitors();
        float x, y;
        if (sscanf(ask("cursorpos").c_str(), "%f, %f", &x, &y) != 2) return;
        reportCursor(x, y, desktop);
        rest(CURSOR_INTERVAL);
    }
}

#endif
