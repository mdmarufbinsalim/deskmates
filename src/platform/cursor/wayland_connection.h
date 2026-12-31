#pragma once

#include <cstdint>
#include <initializer_list>
#include <string>
#include <vector>

// The bare Wayland protocol, where both sides send numbered messages to objects.
class WaylandConnection {
public:
    struct Event {
        uint32_t object, number;
        std::vector<uint32_t> values;

        int value(size_t index) const { return index < values.size() ? (int)values[index] : 0; }
        std::string text(size_t index) const;
    };

    ~WaylandConnection();
    bool open();  // to the desktop this program runs on
    uint32_t newObject() { return ++lastObject; }
    void request(uint32_t object, uint32_t number, const std::vector<uint32_t> &values);
    // Makes an object for something the desktop offers, by its number in the registry.
    uint32_t bind(uint32_t name, const std::string &interface, uint32_t version);
    // Adds what arrives within WAIT_TIME. False when the connection is gone.
    bool receive(std::vector<Event> &events);

private:
    int connection = -1;
    uint32_t lastObject = 0;
    std::string data;
};

// These two always exist.
const uint32_t WAYLAND_DISPLAY = 1, WAYLAND_REGISTRY = 2;
