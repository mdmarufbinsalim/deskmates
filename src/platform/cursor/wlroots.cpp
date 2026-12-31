#ifdef __linux__

#include "platform/cursor/source.h"
#include "platform/cursor/wayland_connection.h"

#include <map>

// ext-image-copy-capture-v1 is for recording the screen, but also tells where the cursor
// is. No picture is ever asked for.

// Numbers of the requests and events, from the definitions of the protocols.
const uint32_t DISPLAY_ERROR = 0;
const uint32_t REGISTRY_ADDED = 0, REGISTRY_REMOVED = 1;
const uint32_t SEAT_GET_POINTER = 0, SEAT_CAPABILITIES = 0;
const uint32_t OUTPUT_GEOMETRY = 0, OUTPUT_MODE = 1;
const uint32_t LAYOUT_GET_OUTPUT = 1, LAYOUT_POSITION = 0, LAYOUT_SIZE = 1;
const uint32_t SOURCES_CREATE = 0, CAPTURE_CREATE_CURSOR = 1, CURSOR_POSITION = 2;
const int CAPABILITY_POINTER = 1, MODE_IS_CURRENT = 1;

struct Monitor {
    uint32_t output, layout, cursor;  // objects
    int x, y, width, height;
    int pixelWidth, pixelHeight;
    bool onItsSide;
};

struct Session {
    WaylandConnection wayland;
    uint32_t seat = 0, layouts = 0, sources = 0, capture = 0;  // objects
    std::map<uint32_t, Monitor> monitors;  // by their number in the registry
    bool hasMouse = false;
    bool outdated = false;  // has to start over
};

static void addOffer(Session &session, uint32_t name, const std::string &interface) {
    WaylandConnection &wayland = session.wayland;
    if (interface == "wl_seat" && !session.seat) session.seat = wayland.bind(name, interface, 1);
    if (interface == "wl_output") session.monitors[name].output = wayland.bind(name, interface, 1);
    if (interface == "zxdg_output_manager_v1") session.layouts = wayland.bind(name, interface, 1);
    if (interface == "ext_output_image_capture_source_manager_v1")
        session.sources = wayland.bind(name, interface, 1);
    if (interface == "ext_image_copy_capture_manager_v1") session.capture = wayland.bind(name, interface, 1);
}

// The position is in pixels of that monitor.
static void report(const Session &session, const Monitor &monitor, int x, int y) {
    int pixelWidth = monitor.onItsSide ? monitor.pixelHeight : monitor.pixelWidth;
    if (pixelWidth <= 0 || monitor.width <= 0) return;
    float scale = (float)pixelWidth / monitor.width;
    Desktop desktop;
    for (const auto &[name, each] : session.monitors)
        desktop.addMonitor((float)each.x, (float)each.y, (float)each.width, (float)each.height);
    reportCursor(monitor.x + x / scale, monitor.y + y / scale, desktop);
}

static void handleMonitor(const Session &session, Monitor &monitor, const WaylandConnection::Event &event) {
    int first = event.value(0), second = event.value(1);
    if (event.object == monitor.output) {
        // The last value is the rotation, in quarter turns.
        if (event.number == OUTPUT_GEOMETRY && !event.values.empty()) monitor.onItsSide = event.values.back() % 2;
        if (event.number == OUTPUT_MODE && (first & MODE_IS_CURRENT)) {
            monitor.pixelWidth = second;
            monitor.pixelHeight = event.value(2);
        }
    } else if (event.object == monitor.layout) {
        if (event.number == LAYOUT_POSITION) monitor.x = first, monitor.y = second;
        if (event.number == LAYOUT_SIZE) monitor.width = first, monitor.height = second;
    } else if (event.object == monitor.cursor && event.number == CURSOR_POSITION) {
        report(session, monitor, first, second);
    }
}

static void handle(Session &session, const WaylandConnection::Event &event) {
    if (event.object == WAYLAND_DISPLAY) {
        if (event.number == DISPLAY_ERROR) session.outdated = true;
    } else if (event.object == WAYLAND_REGISTRY) {
        uint32_t name = (uint32_t)event.value(0);
        if (event.number == REGISTRY_ADDED) addOffer(session, name, event.text(1));
        if (event.number == REGISTRY_REMOVED && session.monitors.count(name)) session.outdated = true;
    } else if (event.object == session.seat) {
        if (event.number == SEAT_CAPABILITIES) session.hasMouse = event.value(0) & CAPABILITY_POINTER;
    } else {
        for (auto &[name, monitor] : session.monitors) handleMonitor(session, monitor, event);
    }
}

static bool update(Session &session, bool *quiet = nullptr) {
    std::vector<WaylandConnection::Event> events;
    bool connected = session.wayland.receive(events);
    for (const WaylandConnection::Event &event : events) handle(session, event);
    if (quiet) *quiet = events.empty();
    return connected && !session.outdated && !isStopping();
}

static void watchCursor(Session &session) {
    WaylandConnection &wayland = session.wayland;
    uint32_t pointer = wayland.newObject();
    wayland.request(session.seat, SEAT_GET_POINTER, {pointer});
    for (auto &[name, monitor] : session.monitors) {
        monitor.layout = wayland.newObject();
        wayland.request(session.layouts, LAYOUT_GET_OUTPUT, {monitor.layout, monitor.output});
        uint32_t source = wayland.newObject();
        wayland.request(session.sources, SOURCES_CREATE, {source, monitor.output});
        monitor.cursor = wayland.newObject();
        wayland.request(session.capture, CAPTURE_CREATE_CURSOR, {monitor.cursor, source, pointer});
    }
}

void followWlroots() {
    Session session;
    if (!session.wayland.open()) return;
    // Everything on offer comes at once, so a quiet moment means that was all.
    for (bool quiet = false; !quiet;)
        if (!update(session, &quiet)) return;
    if (!session.seat || !session.layouts || !session.sources || !session.capture) return;
    while (!session.hasMouse)
        if (!update(session)) return;

    watchCursor(session);
    size_t monitors = session.monitors.size();
    while (update(session) && session.monitors.size() == monitors) {}
}

#endif
