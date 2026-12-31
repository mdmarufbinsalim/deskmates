#include "platform/platform.h"
#include "platform/cursor/wayland_cursor.h"
#include "platform/cursor/gnome_extension.h"

#include <X11/Xlib.h>
#include <X11/extensions/shape.h>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <vector>

extern "C" {
struct GLFWwindow;
GLFWwindow *glfwGetCurrentContext(void);
Display *glfwGetX11Display(void);
Window glfwGetX11Window(GLFWwindow *window);
}

static Display *display;
static Window window;

const float SEEN_TIME = 5;  // seconds that a cursor at rest is taken to be still there

bool platformInit() {
    display = glfwGetX11Display();
    if (!display) return false;
    window = glfwGetX11Window(glfwGetCurrentContext());

    XSetWindowAttributes attributes = {};
    attributes.override_redirect = True;
    XChangeWindowAttributes(display, window, CWOverrideRedirect, &attributes);
    return true;
}

void platformSetClickArea(int x, int y, int radius) {
    static int lastX = -1, lastY = -1, lastRadius = -1;
    if (x == lastX && y == lastY && radius == lastRadius) return;
    lastX = x;
    lastY = y;
    lastRadius = radius;

    std::vector<XRectangle> rows;
    for (int dy = -radius; dy <= radius; dy++) {
        int half = (int)std::sqrt((double)(radius * radius - dy * dy));
        rows.push_back({(short)(x - half), (short)(y + dy),
                        (unsigned short)(2 * half + 1), 1});
    }
    XShapeCombineRectangles(display, window, ShapeInput, 0, 0, rows.data(),
                            (int)rows.size(), ShapeSet, Unsorted);
}

static bool isWayland() {
    const char *display = std::getenv("WAYLAND_DISPLAY");
    return display && *display;
}

bool platformCursor(int &x, int &y) {
    CursorPosition cursor;
    if (readWaylandCursor(cursor)) {
        // X11 programs can see the desktop at another scale.
        XWindowAttributes desktop;
        XGetWindowAttributes(display, DefaultRootWindow(display), &desktop);
        x = (int)(cursor.x * desktop.width);
        y = (int)(cursor.y * desktop.height);
        return true;
    }

    Window root, child;
    int windowX, windowY;
    unsigned buttons;
    XQueryPointer(display, DefaultRootWindow(display), &root, &child, &x, &y, &windowX, &windowY,
                  &buttons);
    if (!isWayland()) return true;

    // On Wayland this only changes over the windows of X11 programs.
    using Clock = std::chrono::steady_clock;
    static int lastX, lastY;
    static Clock::time_point moved;
    if (x != lastX || y != lastY) moved = Clock::now();
    lastX = x;
    lastY = y;
    return std::chrono::duration<float>(Clock::now() - moved).count() < SEEN_TIME;
}

void platformTrackCursor(bool track) {
    if (track) startWaylandCursor();
    else stopWaylandCursor();
}

const char *platformTrackingLimit() {
    CursorPosition cursor;
    if (!isWayland() || readWaylandCursor(cursor)) return nullptr;
    return isGnomeWayland() && hasGnomeExtension() ? "Follows after next login"
                                                   : "Follow mouse: limited";
}
