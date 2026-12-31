#ifdef __linux__

#include "platform/cursor/source.h"

#include <unistd.h>

// The extension from gnome_extension.cpp sends a line whenever the cursor moves.
void followGnome() {
    int connection = connectTo(runtimeFile("deskmates-cursor.sock"));
    if (connection < 0) return;
    std::string data;
    while (!isStopping() && receive(connection, data)) {
        for (size_t end; (end = data.find('\n')) != std::string::npos; data.erase(0, end + 1))
            reportCursor(data.substr(0, end));
    }
    close(connection);
}

#endif
