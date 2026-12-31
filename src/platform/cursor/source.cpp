#ifdef __linux__

#include "platform/cursor/source.h"

#include <poll.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>

void reportCursor(const std::string &line) {
    float x, y, width, height;
    if (sscanf(line.c_str(), "%f %f %f %f", &x, &y, &width, &height) != 4) return;
    reportCursor(x, y, {0, 0, width, height});
}

void rest(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

std::string environment(const char *name) {
    const char *value = std::getenv(name);
    return value ? value : "";
}

std::string runtimeFile(const std::string &name) {
    return environment("XDG_RUNTIME_DIR") + "/" + name;
}

int connectTo(const std::string &path) {
    sockaddr_un address = {};
    address.sun_family = AF_UNIX;
    if (path.size() >= sizeof(address.sun_path)) return -1;
    memcpy(address.sun_path, path.c_str(), path.size());

    int connection = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (connection < 0) return -1;
    if (connect(connection, (sockaddr *)&address, sizeof(address)) == 0) return connection;
    close(connection);
    return -1;
}

bool sendAll(int connection, const void *data, size_t size) {
    const char *next = (const char *)data;
    while (size > 0) {
        ssize_t sent = send(connection, next, size, MSG_NOSIGNAL);
        if (sent <= 0) return false;
        next += sent;
        size -= sent;
    }
    return true;
}

bool receive(int connection, std::string &data) {
    pollfd wait = {connection, POLLIN, 0};
    int ready = poll(&wait, 1, WAIT_TIME);
    if (ready <= 0) return ready == 0;
    char part[4096];
    ssize_t size = recv(connection, part, sizeof(part), 0);
    if (size <= 0) return false;
    data.append(part, size);
    return true;
}

#endif
