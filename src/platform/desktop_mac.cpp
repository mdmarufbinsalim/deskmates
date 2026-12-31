#include "icon.h"
#include "platform/desktop.h"
#include "platform/process.h"

#include <CoreServices/CoreServices.h>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>

namespace fs = std::filesystem;

const std::string IDENTIFIER = "io.github.mdmarufbinsalim.deskmates";
const std::string PLIST_START =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" "
    "\"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">\n"
    "<plist version=\"1.0\">\n<dict>\n";
const std::string PLIST_END = "</dict>\n</plist>\n";

static fs::path libraryFile(const fs::path &name) {
    const char *home = std::getenv("HOME");
    return home && fs::path(home).is_absolute() ? fs::path(home) / "Library" / name : fs::path();
}

static fs::path loginEntry() { return libraryFile(fs::path("LaunchAgents") / (IDENTIFIER + ".plist")); }

// The app around a program in deskmates.app/Contents/MacOS. Empty if it isn't in one.
static fs::path appAround(const fs::path &program) {
    fs::path folder = program.parent_path(), contents = folder.parent_path(), app = contents.parent_path();
    bool isApp = folder.filename() == "MacOS" && contents.filename() == "Contents" && app.extension() == ".app";
    return isApp ? app : fs::path();
}

static fs::path iconFile(const fs::path &app) { return app / "Contents/Resources/deskmates.icns"; }

static bool writeFile(const fs::path &file, const std::string &data) {
    if (file.empty()) return false;
    std::error_code error;
    fs::create_directories(file.parent_path(), error);
    std::ofstream stream(file, std::ios::binary);
    stream << data;
    stream.close();
    return !stream.fail();
}

static std::string bigEndian(size_t number) {
    std::string bytes;
    for (int shift = 24; shift >= 0; shift -= 8) bytes += (char)(number >> shift & 255);
    return bytes;
}

// An icon file is a list of pictures, here only the one of 256 pixels.
static std::string iconData() {
    std::string picture((const char *)ICON_PNG, sizeof(ICON_PNG));
    std::string entry = "ic08" + bigEndian(picture.size() + 8) + picture;
    return "icns" + bigEndian(entry.size() + 8) + entry;
}

static std::string escape(const std::string &text) {
    std::string escaped;
    for (char letter : text)
        escaped += letter == '&' ? "&amp;" : letter == '<' ? "&lt;" : letter == '>' ? "&gt;" : std::string(1, letter);
    return escaped;
}

static std::string entry(const std::string &key, const std::string &value) {
    return "<key>" + key + "</key><string>" + escape(value) + "</string>\n";
}

fs::path settingsFolder() { return libraryFile("Application Support/deskmates"); }

// Turns the folders around the program into an app.
bool addToAppMenu(const fs::path &program) {
    fs::path app = appAround(program);
    if (app.empty()) return false;
    std::string info = PLIST_START + entry("CFBundleName", "deskmates") + entry("CFBundleIdentifier", IDENTIFIER) +
                       entry("CFBundleExecutable", program.filename().string()) +
                       entry("CFBundleIconFile", "deskmates") + entry("CFBundlePackageType", "APPL") +
                       entry("LSMinimumSystemVersion", "11.0") +
                       "<key>LSUIElement</key><true/>\n<key>NSHighResolutionCapable</key><true/>\n" + PLIST_END;
    if (!writeFile(iconFile(app), iconData()) || !writeFile(app / "Contents/Info.plist", info)) return false;

    // Finder looks at the app again once it has changed.
    std::error_code ignored;
    fs::last_write_time(app, fs::file_time_type::clock::now(), ignored);
    std::string path = app.string();
    CFURLRef url = CFURLCreateFromFileSystemRepresentation(nullptr, (const UInt8 *)path.data(), (CFIndex)path.size(), true);
    if (url) {
        LSRegisterURL(url, true);
        CFRelease(url);
    }
    return true;
}

bool menuIconIsCurrent() {
    std::ifstream stream(iconFile(appAround(executablePath())), std::ios::binary);
    if (!stream) return true;
    return std::string(std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()) == iconData();
}

bool prepareTracking(bool) { return false; }

bool startsAtLogin() {
    std::error_code ignored;
    return fs::exists(loginEntry(), ignored);
}

bool setStartAtLogin(const fs::path &program, bool enabled) {
    if (enabled)
        return writeFile(loginEntry(), PLIST_START + entry("Label", IDENTIFIER) +
                                           "<key>ProgramArguments</key><array><string>" + escape(program.string()) +
                                           "</string></array>\n<key>RunAtLoad</key><true/>\n" +
                                           entry("ProcessType", "Interactive") +
                                           entry("LimitLoadToSessionType", "Aqua") + PLIST_END);
    std::error_code error;
    fs::remove(loginEntry(), error);
    return !error;
}

void removeShortcuts() {
    std::error_code ignored;
    fs::remove(loginEntry(), ignored);
}

void deleteProgram(const fs::path &program, const fs::path &folder) {
    std::error_code ignored;
    fs::path app = appAround(program);
    if (app.filename() == "deskmates.app") fs::remove_all(app, ignored);
    else fs::remove(program, ignored);
    if (!folder.empty()) fs::remove_all(folder, ignored);
}
