#pragma once

#include <string>
#include <vector>

// The little of D-Bus that talking to KDE takes. libdbus is loaded when it is needed, so
// that deskmates also starts without it.
class DBus {
public:
    struct Method {
        std::string program, path, interface, name;
    };

    ~DBus();
    bool connect();
    std::string ownName() const;  // where others can call this program
    bool call(const Method &method, const std::vector<std::string> &arguments);
    // Waits for a call with one text. It is left empty when none came in time. False when
    // the connection is gone.
    bool receive(const std::string &interface, const std::string &method, int milliseconds,
                 std::string &text);

private:
    void *connection = nullptr;
};
