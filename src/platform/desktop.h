#pragma once

#include <filesystem>

// How the program is set up for the current user. None of it needs admin rights.

// Belongs to deskmates alone. Empty when it can't be found.
std::filesystem::path settingsFolder();

bool addToAppMenu(const std::filesystem::path &program);
// An update can bring a new icon. False if the app menu still has an older one.
bool menuIconIsCurrent();

// What the desktop needs for telling where the mouse is, if anything. Keeps what is there
// up to date, and only adds it when `add` is set. False when there is nothing to add.
bool prepareTracking(bool add);

bool startsAtLogin();
bool setStartAtLogin(const std::filesystem::path &program, bool enabled);

// Undoes the app menu entry, starting at login and prepareTracking.
void removeShortcuts();

// Deletes the program and the folder, at the latest once this process has ended.
void deleteProgram(const std::filesystem::path &program, const std::filesystem::path &folder);
