#include "icon.h"
#include "platform/desktop.h"
#include "platform/cursor/gnome_extension.h"

#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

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
static fs::path iconFolder() { return dataFile("icons/hicolor/256x256/apps"); }

// Desktops remember the picture that belongs to a file name, so every icon gets a
// name of its own.
static fs::path iconFile() {
    fs::path folder = iconFolder();
    if (folder.empty()) return folder;
    unsigned hash = 2166136261u;
    for (unsigned char byte : ICON_PNG) hash = (hash ^ byte) * 16777619u;
    return folder / ("deskmates-" + std::to_string(hash) + ".png");
}

static void removeIcons(const fs::path &except) {
    std::error_code error;
    std::vector<fs::path> icons;
    for (fs::directory_iterator file(iconFolder(), error), end; !error && file != end; file.increment(error)) {
        std::string name = file->path().filename().string();
        bool ours = name == "deskmates.png" || (name.rfind("deskmates-", 0) == 0 && file->path().extension() == ".png");
        if (ours && file->path() != except) icons.push_back(file->path());
    }
    for (const fs::path &icon : icons) fs::remove(icon, error);
}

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
    if (!writeFile(iconFile(), ICON_PNG, sizeof(ICON_PNG)) || !writeEntry(menuEntry(), program)) return false;
    removeIcons(iconFile());
    return true;
}

bool menuIconIsCurrent() {
    std::ifstream stream(menuEntry());
    if (!stream) return true;  // removed on purpose
    std::string entry((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());
    return entry.find(iconFile().filename().string()) != std::string::npos;
}

bool prepareTracking(bool add) {
    return isGnomeWayland() && (add || hasGnomeExtension()) && addGnomeExtension();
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
    for (const fs::path &file : {menuEntry(), loginEntry()}) fs::remove(file, ignored);
    removeIcons({});
    removeGnomeExtension();
}

void deleteProgram(const fs::path &program, const fs::path &folder) {
    std::error_code ignored;
    fs::remove(program, ignored);
    if (!folder.empty()) fs::remove_all(folder, ignored);
}
