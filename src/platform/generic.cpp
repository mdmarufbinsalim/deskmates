#include "platform/platform.h"
#include "raylib.h"

bool platformInit() {
    SetWindowState(FLAG_WINDOW_TOPMOST);
    return true;
}

// Not supported here: the whole window takes clicks.
void platformSetClickArea(int, int, int) {}
