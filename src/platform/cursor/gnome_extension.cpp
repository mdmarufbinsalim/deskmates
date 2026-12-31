#ifdef __linux__

#include "platform/cursor/gnome_extension.h"
#include "gnome_extension_js.h"
#include "platform/process.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

namespace fs = std::filesystem;

const std::string EXTENSION = "deskmates@mdmarufbinsalim.github.io";
const int FIRST_VERSION = 42, FIRST_WITH_MODULES = 45, LAST_VERSION = 60;

static std::string variable(const char *name) {
    const char *value = std::getenv(name);
    return value ? value : "";
}

bool isGnomeWayland() {
    return !variable("WAYLAND_DISPLAY").empty() &&
           variable("XDG_CURRENT_DESKTOP").find("GNOME") != std::string::npos;
}

static fs::path extensionFolder() {
    fs::path data = variable("XDG_DATA_HOME");
    if (!data.is_absolute()) {
        fs::path home = variable("HOME");
        if (!home.is_absolute()) return {};
        data = home / ".local/share";
    }
    return data / "gnome-shell/extensions" / EXTENSION;
}

static std::string outputOf(const char *command) {
    std::string output;
    FILE *pipe = popen(command, "r");
    if (!pipe) return output;
    char part[256];
    while (fgets(part, sizeof(part), pipe)) output += part;
    pclose(pipe);
    while (!output.empty() && output.back() == '\n') output.pop_back();
    return output;
}

static std::string read(const fs::path &file) {
    std::ifstream stream(file, std::ios::binary);
    return {std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()};
}

static bool update(const fs::path &file, const std::string &text) {
    if (read(file) == text) return true;
    std::ofstream stream(file, std::ios::binary);
    stream << text;
    stream.close();
    return !stream.fail();
}

static std::string metadata(int first, int last) {
    std::string versions;
    for (int version = first; version <= last; version++)
        versions += (version > first ? ", \"" : "\"") + std::to_string(version) + "\"";
    return "{\"uuid\": \"" + EXTENSION + "\", \"name\": \"deskmates\", "
           "\"description\": \"Lets deskmates follow the mouse\", "
           "\"shell-version\": [" + versions + "]}\n";
}

static std::string enabledExtensions() {
    return outputOf("gsettings get org.gnome.shell enabled-extensions 2>/dev/null");
}

static void setEnabledExtensions(const std::string &list) {
    runProgram("gsettings", {"set", "org.gnome.shell", "enabled-extensions", list});
}

static void enableExtension() {
    std::string list = enabledExtensions(), item = "'" + EXTENSION + "'";
    size_t start = list.find('['), end = list.rfind(']');
    if (start == std::string::npos || end == std::string::npos || list.find(item) != std::string::npos) return;
    bool empty = end == start + 1;
    setEnabledExtensions(list.substr(start, end - start) + (empty ? "" : ", ") + item + "]");
}

static void disableExtension() {
    std::string list = enabledExtensions(), item = "'" + EXTENSION + "'";
    size_t start = list.find(item);
    if (start == std::string::npos) return;
    size_t length = item.size();
    if (list.compare(start + length, 2, ", ") == 0) length += 2;
    else if (start >= 2 && list.compare(start - 2, 2, ", ") == 0) start -= 2, length += 2;
    list.erase(start, length);
    if (list == "[]") list = "@as []";
    setEnabledExtensions(list);
}

bool hasGnomeExtension() {
    std::error_code error;
    return fs::exists(extensionFolder() / "metadata.json", error);
}

bool addGnomeExtension() {
    fs::path folder = extensionFolder();
    int version = 0;
    if (folder.empty() || sscanf(outputOf("gnome-shell --version 2>/dev/null").c_str(), "GNOME Shell %d", &version) != 1 ||
        version < FIRST_VERSION)
        return false;

    std::string code((const char *)GNOME_EXTENSION_JS, sizeof(GNOME_EXTENSION_JS));
    bool modules = version >= FIRST_WITH_MODULES;
    code = modules ? "import Gio from 'gi://Gio';\nimport GLib from 'gi://GLib';\n\n" + code +
                         "\nexport default Cursor;\n"
                   : "const {Gio, GLib} = imports.gi;\n\n" + code +
                         "\nfunction init() {\n    return new Cursor();\n}\n";
    bool isNew = !hasGnomeExtension();
    std::error_code error;
    fs::create_directories(folder, error);
    if (!update(folder / "extension.js", code) ||
        !update(folder / "metadata.json", modules ? metadata(FIRST_WITH_MODULES, LAST_VERSION)
                                                  : metadata(FIRST_VERSION, FIRST_WITH_MODULES - 1)))
        return false;
    if (isNew) enableExtension();
    return true;
}

void removeGnomeExtension() {
    fs::path folder = extensionFolder();
    if (folder.empty() || !hasGnomeExtension()) return;
    disableExtension();
    std::error_code ignored;
    fs::remove_all(folder, ignored);
}

#endif
