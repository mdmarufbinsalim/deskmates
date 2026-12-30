#pragma once

#include <filesystem>
#include <string>
#include <vector>

// Empty when it can't be found.
std::filesystem::path executablePath();

// Returns false when another process of this user holds the name. Kept until this
// process ends or switches to another program.
bool claimName(const std::string &name);

// Waits for the program to finish. Returns its exit code, or -1 if it didn't start.
int runProgram(const std::filesystem::path &program, const std::vector<std::string> &arguments);

// Only returns if the program could not be started.
void switchToProgram(const std::filesystem::path &program, const std::string &argument);

// Replaces `file`. Uses curl, which comes with Windows, macOS and most Linux systems.
bool downloadFile(const std::string &url, const std::filesystem::path &file);
