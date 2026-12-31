#include "platform/platform.h"
#include "raylib.h"

bool platformInit() {
    SetWindowState(FLAG_WINDOW_TOPMOST);
    return true;
}

// Not supported here: the whole window takes clicks.
void platformSetClickArea(int, int, int) {}

bool platformCursor(int &x, int &y) {
    Vector2 window = GetWindowPosition(), mouse = GetMousePosition();
    x = (int)(window.x + mouse.x);
    y = (int)(window.y + mouse.y);
    return true;
}

void platformTrackCursor(bool) {}
const char *platformTrackingLimit() { return nullptr; }
