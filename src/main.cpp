#include "app.h"
#include "characters/roster.h"
#include "platform/graphics.h"
#include "platform/process.h"
#include "raylib.h"
#include "setup/setup.h"
#include "update/releases.h"
#include "version.h"

#include <cstdio>
#include <string>

int main(int argc, char **argv) {
    std::string option = argc > 1 ? argv[1] : "";
    if (option == "--version") {
        puts(DESKMATES_VERSION);
        return 0;
    }
    // The updater runs this on a download before installing it.
    if (option == "--check-version")
        return argc > 2 && std::string(argv[2]) == DESKMATES_VERSION ? 0 : 1;

    Setup setup = loadSetup();
    int character = findCharacter(argc > 1 ? argv[1] : setup.character);
    if (character < 0 && argc <= 1) character = 0;
    if (character < 0) {
        TraceLog(LOG_ERROR, "Unknown character '%s'. Choose from: %s", argv[1],
                 characterNames().c_str());
        return 1;
    }
    // Development builds can run next to the installed one.
    if (!claimName(isRelease() ? "deskmates" : "deskmates-dev")) {
        TraceLog(LOG_INFO, "deskmates is already running");
        return 0;
    }
    if (!prepareGraphics(CHARACTERS[character].name)) return 1;
    return runApp(character, setup);
}
