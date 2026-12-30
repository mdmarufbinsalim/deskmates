#include "platform/platform.h"

#include <X11/Xlib.h>
#include <X11/extensions/shape.h>
#include <cmath>
#include <vector>

extern "C" {
struct GLFWwindow;
GLFWwindow *glfwGetCurrentContext(void);
Display *glfwGetX11Display(void);
Window glfwGetX11Window(GLFWwindow *window);
}

static Display *display;
static Window window;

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

void platformCursor(int &x, int &y) {
    Window root, child;
    int windowX, windowY;
    unsigned buttons;
    XQueryPointer(display, DefaultRootWindow(display), &root, &child, &x, &y, &windowX, &windowY,
                  &buttons);
}
