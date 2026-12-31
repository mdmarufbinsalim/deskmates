#ifdef __linux__

#include "platform/cursor/dbus.h"
#include "platform/cursor/source.h"

#include <unistd.h>

#include <fstream>

const std::string SCRIPT_NAME = "deskmates-cursor";
const std::string INTERFACE = "io.github.mdmarufbinsalim.deskmates", METHOD = "moved";

// Runs inside KWin, the part of Plasma that knows where the cursor is.
static std::string script(const std::string &receiver) {
    return "let before = '';\n"
           "const timer = new QTimer();\n"
           "timer.interval = " + std::to_string(CURSOR_INTERVAL) + ";\n"
           "timer.timeout.connect(() => {\n"
           "    const at = workspace.cursorPos, size = workspace.virtualScreenSize;\n"
           "    const now = [at.x, at.y, size.width, size.height].map(Math.round).join(' ');\n"
           "    if (now === before) return;\n"
           "    before = now;\n"
           "    callDBus('" + receiver + "', '/', '" + INTERFACE + "', '" + METHOD + "', now);\n"
           "});\n"
           "timer.start();\n";
}

static bool askKWin(DBus &bus, const std::string &method, const std::vector<std::string> &arguments = {}) {
    return bus.call({"org.kde.KWin", "/Scripting", "org.kde.kwin.Scripting", method}, arguments);
}

void followKde() {
    DBus bus;
    if (!bus.connect()) return;
    std::string file = runtimeFile("deskmates-cursor.js");
    std::ofstream(file) << script(bus.ownName());

    askKWin(bus, "unloadScript", {SCRIPT_NAME});  // may be left from a crash
    if (askKWin(bus, "loadScript", {file, SCRIPT_NAME}) && askKWin(bus, "start")) {
        std::string line;
        while (!isStopping() && bus.receive(INTERFACE, METHOD, WAIT_TIME, line))
            if (!line.empty()) reportCursor(line);
        askKWin(bus, "unloadScript", {SCRIPT_NAME});
    }
    unlink(file.c_str());
}

#endif
