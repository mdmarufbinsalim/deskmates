#include "platform/desktop.h"

// Not supported here.
std::filesystem::path settingsFolder() { return {}; }
bool addToAppMenu(const std::filesystem::path &) { return false; }
bool menuIconIsCurrent() { return true; }
bool prepareTracking(bool) { return false; }
bool startsAtLogin() { return false; }
bool setStartAtLogin(const std::filesystem::path &, bool) { return false; }
void removeShortcuts() {}
void deleteProgram(const std::filesystem::path &, const std::filesystem::path &) {}
