#ifdef _WIN32

#include "platform/platform.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern "C" void *GetWindowHandle(void);  // raylib.h clashes with windows.h

static HWND window;

bool platformInit() {
    window = (HWND)GetWindowHandle();
    if (!window) return false;

    LONG_PTR style = GetWindowLongPtr(window, GWL_EXSTYLE);
    style &= ~(LONG_PTR)WS_EX_APPWINDOW;
    style |= WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED;
    SetWindowLongPtr(window, GWL_EXSTYLE, style);
    SetLayeredWindowAttributes(window, 0, 255, LWA_ALPHA);
    SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    return true;
}

bool platformCursor(int &x, int &y) {
    static POINT cursor;  // kept for when Windows doesn't say, as on the lock screen
    GetCursorPos(&cursor);
    x = cursor.x;
    y = cursor.y;
    return true;
}

void platformTrackCursor(bool) {}
const char *platformTrackingLimit() { return nullptr; }

// Windows has no click shape, so toggle click-through as the cursor comes and goes.
void platformSetClickArea(int x, int y, int radius) {
    POINT cursor;
    if (!GetCursorPos(&cursor) || !ScreenToClient(window, &cursor)) return;
    long dx = cursor.x - x, dy = cursor.y - y;
    bool inside = dx * dx + dy * dy <= (long)radius * radius;

    LONG_PTR style = GetWindowLongPtr(window, GWL_EXSTYLE);
    LONG_PTR wanted = inside ? style & ~(LONG_PTR)WS_EX_TRANSPARENT
                             : style | WS_EX_TRANSPARENT;
    if (wanted != style) SetWindowLongPtr(window, GWL_EXSTYLE, wanted);
}

#endif
