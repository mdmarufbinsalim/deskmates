#include "app.h"
#include "characters/roster.h"
#include "raylib.h"

int main(int argc, char **argv) {
    int character = argc > 1 ? findCharacter(argv[1]) : 0;
    if (character < 0) {
        TraceLog(LOG_ERROR, "Unknown character '%s'. Choose from: %s", argv[1],
                 characterNames().c_str());
        return 1;
    }
    return runApp(character);
}
