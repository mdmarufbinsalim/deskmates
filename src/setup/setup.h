#pragma once

#include <filesystem>
#include <string>
#include <vector>

// What deskmates keeps on the computer. Development builds keep nothing.
struct Setup {
    std::filesystem::path program;  // empty when there is nothing to set up
    std::filesystem::path menuProgram;  // the one the app menu entry was made for
    std::string character;  // the last one used, empty at first
    std::vector<std::string> chosen;  // the last variant used of each type
    bool follows = false;  // runs after the mouse
    bool trackingAdded = false;  // so that it stays away once the user removed it
};

Setup loadSetup();
void rememberCharacter(Setup &setup, const std::string &id, const std::vector<std::string> &chosen);
void rememberFollowing(Setup &setup, bool follows);

// Adds the program to the app menu, unless that was done before. Does it again
// when the program has moved, but not when the user removed the entry.
void addShortcuts(Setup &setup);
// The same for what following the mouse needs.
void addTracking(Setup &setup);

// Removes everything, including the program. Quit right after.
void uninstall(const Setup &setup);
