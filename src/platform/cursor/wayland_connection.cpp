#ifdef __linux__

#include "platform/cursor/wayland_connection.h"
#include "platform/cursor/source.h"

#include <unistd.h>

#include <cstring>

const uint32_t DISPLAY_GET_REGISTRY = 1, REGISTRY_BIND = 0;
const size_t HEADER_SIZE = 8, WORD = sizeof(uint32_t);

static void addText(std::vector<uint32_t> &values, const std::string &text) {
    size_t size = text.size() + 1;  // with the zero at the end
    values.push_back((uint32_t)size);
    size_t start = values.size();
    values.resize(start + (size + WORD - 1) / WORD);
    memcpy(&values[start], text.c_str(), size);
}

std::string WaylandConnection::Event::text(size_t index) const {
    if (index + 1 >= values.size()) return "";
    const char *start = (const char *)&values[index + 1];
    return {start, strnlen(start, (values.size() - index - 1) * WORD)};
}

WaylandConnection::~WaylandConnection() {
    if (connection >= 0) close(connection);
}

bool WaylandConnection::open() {
    std::string display = environment("WAYLAND_DISPLAY");
    connection = connectTo(display[0] == '/' ? display : runtimeFile(display));
    if (connection < 0) return false;
    lastObject = WAYLAND_REGISTRY;
    request(WAYLAND_DISPLAY, DISPLAY_GET_REGISTRY, {WAYLAND_REGISTRY});
    return true;
}

void WaylandConnection::request(uint32_t object, uint32_t number, const std::vector<uint32_t> &values) {
    uint32_t size = (uint32_t)(HEADER_SIZE + values.size() * WORD);
    std::vector<uint32_t> message = {object, size << 16 | number};
    message.insert(message.end(), values.begin(), values.end());
    sendAll(connection, message.data(), size);  // a failure shows when receiving
}

uint32_t WaylandConnection::bind(uint32_t name, const std::string &interface, uint32_t version) {
    std::vector<uint32_t> values = {name};
    addText(values, interface);
    values.push_back(version);
    values.push_back(newObject());
    request(WAYLAND_REGISTRY, REGISTRY_BIND, values);
    return lastObject;
}

bool WaylandConnection::receive(std::vector<Event> &events) {
    if (!::receive(connection, data)) return false;
    while (data.size() >= HEADER_SIZE) {
        uint32_t header[2];
        memcpy(header, data.data(), HEADER_SIZE);
        size_t size = header[1] >> 16;
        if (size < HEADER_SIZE) return false;
        if (data.size() < size) break;
        Event event = {header[0], header[1] & 0xffff, std::vector<uint32_t>((size - HEADER_SIZE) / WORD)};
        memcpy(event.values.data(), data.data() + HEADER_SIZE, event.values.size() * WORD);
        events.push_back(event);
        data.erase(0, size);
    }
    return true;
}

#endif
