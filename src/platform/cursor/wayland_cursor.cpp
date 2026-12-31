#ifdef __linux__

#include "platform/cursor/wayland_cursor.h"
#include "platform/cursor/source.h"

#include <atomic>
#include <mutex>
#include <thread>

const int RETRY_TIME = 1000, RETRY_STEP = 50;  // milliseconds

static std::thread thread;
static std::atomic<bool> stopping, known;
static std::mutex mutex;
static CursorPosition latest;

using Source = void (*)();

static Source sourceForDesktop() {
    std::string desktop = environment("XDG_CURRENT_DESKTOP");
    if (!environment("HYPRLAND_INSTANCE_SIGNATURE").empty()) return followHyprland;
    if (desktop.find("GNOME") != std::string::npos) return followGnome;
    if (desktop.find("KDE") != std::string::npos) return followKde;
    return followWlroots;
}

// A source returns when it loses the desktop, such as when the screen is locked.
static void run() {
    Source follow = sourceForDesktop();
    while (!stopping) {
        follow();
        known = false;
        for (int waited = 0; waited < RETRY_TIME && !stopping; waited += RETRY_STEP) rest(RETRY_STEP);
    }
}

void startWaylandCursor() {
    if (thread.joinable() || environment("WAYLAND_DISPLAY").empty()) return;
    stopping = false;
    thread = std::thread(run);
}

void stopWaylandCursor() {
    if (!thread.joinable()) return;
    stopping = true;
    thread.join();
    known = false;
}

bool readWaylandCursor(CursorPosition &position) {
    if (!known) return false;
    std::lock_guard<std::mutex> lock(mutex);
    position = latest;
    return true;
}

bool isStopping() { return stopping; }

void reportCursor(float x, float y, const Desktop &desktop) {
    float width = desktop.right - desktop.left, height = desktop.bottom - desktop.top;
    if (!(width > 0 && height > 0)) return;
    std::lock_guard<std::mutex> lock(mutex);
    latest = {(x - desktop.left) / width, (y - desktop.top) / height};
    known = true;
}

#endif
