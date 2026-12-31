#include "setup/setup.h"
#include "platform/desktop.h"
#include "platform/process.h"
#include "update/releases.h"

#include <fstream>

namespace fs = std::filesystem;

const std::string CHARACTER_KEY = "character=";
const std::string CHOSEN_KEY = "chosen=";
const std::string FOLLOWS_KEY = "follows=";
const std::string TRACKING_KEY = "tracking=";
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
    std::ofstream stream(file);
    stream << CHARACTER_KEY << setup.character << '\n';
    for (const std::string &id : setup.chosen) stream << CHOSEN_KEY << id << '\n';
    stream << FOLLOWS_KEY << setup.follows << '\n';
    stream << TRACKING_KEY << setup.trackingAdded << '\n';
    stream << PROGRAM_KEY << setup.menuProgram.u8string() << '\n';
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
        else if (line.rfind(CHOSEN_KEY, 0) == 0)
            setup.chosen.push_back(line.substr(CHOSEN_KEY.size()));
        else if (line.rfind(FOLLOWS_KEY, 0) == 0)
            setup.follows = line.substr(FOLLOWS_KEY.size()) == "1";
        else if (line.rfind(TRACKING_KEY, 0) == 0)
            setup.trackingAdded = line.substr(TRACKING_KEY.size()) == "1";
        else if (line.rfind(PROGRAM_KEY, 0) == 0)
            setup.menuProgram = fs::u8path(line.substr(PROGRAM_KEY.size()));
    }
    return setup;
}

void rememberCharacter(Setup &setup, const std::string &id, const std::vector<std::string> &chosen) {
    if (setup.program.empty() || (setup.character == id && setup.chosen == chosen)) return;
    setup.character = id;
    setup.chosen = chosen;
    saveSetup(setup);
}

void rememberFollowing(Setup &setup, bool follows) {
    if (setup.program.empty()) return;
    setup.follows = follows;
    saveSetup(setup);
}

void addShortcuts(Setup &setup) {
    if (setup.program.empty()) return;
    if (setup.program == setup.menuProgram && menuIconIsCurrent()) return;
    if (!addToAppMenu(setup.program)) return;
    if (startsAtLogin()) setStartAtLogin(setup.program, true);
    setup.menuProgram = setup.program;
    saveSetup(setup);
}

void addTracking(Setup &setup) {
    if (setup.program.empty() || !prepareTracking(!setup.trackingAdded) || setup.trackingAdded) return;
    setup.trackingAdded = true;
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
