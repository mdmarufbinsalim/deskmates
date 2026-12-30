#include "icon.h"
#include "platform/desktop.h"

#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>

namespace fs = std::filesystem;

const char *ENTRY_NAME = "deskmates.desktop";

// Empty when neither the variable nor the home folder is known.
static fs::path userFolder(const char *variable, const char *fallback) {
    const char *folder = std::getenv(variable);
    if (folder && fs::path(folder).is_absolute()) return folder;
    const char *home = std::getenv("HOME");
    return home && fs::path(home).is_absolute() ? fs::path(home) / fallback : fs::path();
}

static fs::path dataFile(const fs::path &name) {
    fs::path folder = userFolder("XDG_DATA_HOME", ".local/share");
    return folder.empty() ? folder : folder / name;
}

static fs::path configFile(const fs::path &name) {
    fs::path folder = userFolder("XDG_CONFIG_HOME", ".config");
    return folder.empty() ? folder : folder / name;
}

static fs::path menuEntry() { return dataFile(fs::path("applications") / ENTRY_NAME); }
static fs::path loginEntry() { return configFile(fs::path("autostart") / ENTRY_NAME); }
static fs::path iconFile() { return dataFile("icons/hicolor/256x256/apps/deskmates.png"); }

static bool writeFile(const fs::path &file, const void *data, size_t size) {
    if (file.empty()) return false;
    std::error_code error;
    fs::create_directories(file.parent_path(), error);
    std::ofstream stream(file, std::ios::binary);
    stream.write((const char *)data, (std::streamsize)size);
    stream.close();
    return !stream.fail();
}

static std::string escape(const std::string &text, const std::string &special) {
    std::string escaped;
    for (char letter : text) {
        if (special.find(letter) != std::string::npos) escaped += '\\';
        escaped += letter;
    }
    return escaped;
}

// Exec values are quoted first, then escaped again like every other value.
static std::string execValue(const fs::path &program) {
    std::string quoted;
    for (char letter : escape(program.string(), "\"`$\\"))
        quoted += letter == '%' ? "%%" : std::string(1, letter);
    return escape("\"" + quoted + "\"", "\\");
}

static bool writeEntry(const fs::path &file, const fs::path &program) {
    std::string entry =
        "[Desktop Entry]\n"
        "Type=Application\n"
        "Name=deskmates\n"
        "Comment=Voxel pets that live on your desktop\n"
        "Exec=" + execValue(program) + "\n"
        "Icon=" + escape(iconFile().string(), "\\") + "\n"
        "Terminal=false\n"
        "Categories=Game;Amusement;\n";
    return writeFile(file, entry.data(), entry.size());
}

fs::path settingsFolder() { return configFile("deskmates"); }

bool addToAppMenu(const fs::path &program) {
    return writeFile(iconFile(), ICON_PNG, sizeof(ICON_PNG)) && writeEntry(menuEntry(), program);
}

bool menuIconIsCurrent() {
    std::ifstream stream(iconFile(), std::ios::binary);
    if (!stream) return true;  // removed on purpose
    std::string icon((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());
    return icon == std::string((const char *)ICON_PNG, sizeof(ICON_PNG));
}

bool startsAtLogin() {
    std::ifstream stream(loginEntry());
    if (!stream) return false;
    std::string entry((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());
    // Desktop settings switch an entry off by adding one of these.
    return entry.find("Hidden=true") == std::string::npos &&
           entry.find("X-GNOME-Autostart-enabled=false") == std::string::npos;
}

bool setStartAtLogin(const fs::path &program, bool enabled) {
    if (enabled) return writeEntry(loginEntry(), program);
    std::error_code error;
    fs::remove(loginEntry(), error);
    return !error;
}

void removeShortcuts() {
    std::error_code ignored;
    for (const fs::path &file : {menuEntry(), loginEntry(), iconFile()}) fs::remove(file, ignored);
}

void deleteProgram(const fs::path &program, const fs::path &folder) {
    std::error_code ignored;
    fs::remove(program, ignored);
    if (!folder.empty()) fs::remove_all(folder, ignored);
}
