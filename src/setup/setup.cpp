#include "setup/setup.h"
#include "platform/desktop.h"
#include "platform/process.h"
#include "update/releases.h"

#include <fstream>

namespace fs = std::filesystem;

const std::string CHARACTER_KEY = "character=";
const std::string PROGRAM_KEY = "program=";

static fs::path settingsFile() {
    fs::path folder = settingsFolder();
    return folder.empty() ? folder : folder / "settings.txt";
}

static void saveSetup(const Setup &setup) {
    fs::path file = settingsFile();
    if (file.empty()) return;
    std::error_code ignored;
    fs::create_directories(file.parent_path(), ignored);
    std::ofstream(file) << CHARACTER_KEY << setup.character << '\n'
                        << PROGRAM_KEY << setup.menuProgram.u8string() << '\n';
}

Setup loadSetup() {
    Setup setup;
    if (!isRelease()) return setup;
    setup.program = executablePath();

    std::ifstream stream(settingsFile());
    std::string line;
    while (std::getline(stream, line)) {
        if (line.rfind(CHARACTER_KEY, 0) == 0)
            setup.character = line.substr(CHARACTER_KEY.size());
        else if (line.rfind(PROGRAM_KEY, 0) == 0)
            setup.menuProgram = fs::u8path(line.substr(PROGRAM_KEY.size()));
    }
    return setup;
}

void rememberCharacter(Setup &setup, const std::string &name) {
    if (setup.program.empty() || setup.character == name) return;
    setup.character = name;
    saveSetup(setup);
}

void addShortcuts(Setup &setup) {
    if (setup.program.empty() || setup.program == setup.menuProgram) return;
    if (!addToAppMenu(setup.program)) return;
    if (startsAtLogin()) setStartAtLogin(setup.program, true);
    setup.menuProgram = setup.program;
    saveSetup(setup);
}

void uninstall(const Setup &setup) {
    if (setup.program.empty()) return;
    removeShortcuts();
    // The updater may have left these.
    for (const char *suffix : {".old", ".new", ".latest"}) {
        fs::path leftover = setup.program;
        leftover += suffix;
        std::error_code ignored;
        fs::remove(leftover, ignored);
    }
    deleteProgram(setup.program, settingsFolder());
}
