#pragma once

#include <algorithm>
#include <cmath>
#include <string>

// One for each kind of desktop. They report the cursor until isStopping() or until
// they lose the desktop, and are then started again.
void followGnome();
void followKde();
void followHyprland();
void followWlroots();  // Sway, COSMIC and others

// The area that all monitors cover together.
struct Desktop {
    float left = INFINITY, top = INFINITY, right = -INFINITY, bottom = -INFINITY;

    void addMonitor(float x, float y, float width, float height) {
        left = std::min(left, x);
        top = std::min(top, y);
        right = std::max(right, x + width);
        bottom = std::max(bottom, y + height);
    }
};

bool isStopping();
void reportCursor(float x, float y, const Desktop &desktop);
// Reads "x y width height", for a desktop that starts at 0, 0.
void reportCursor(const std::string &line);

const int CURSOR_INTERVAL = 16;  // milliseconds between two looks at the cursor
const int WAIT_TIME = 200;  // milliseconds, how long stopping can take

void rest(int milliseconds);
std::string environment(const char *name);  // empty when it isn't set
std::string runtimeFile(const std::string &name);  // private to this user

// Unix sockets. -1 when there is nobody to connect to.
int connectTo(const std::string &path);
bool sendAll(int connection, const void *data, size_t size);
// Adds what arrives within WAIT_TIME. False when the other side has gone.
bool receive(int connection, std::string &data);
