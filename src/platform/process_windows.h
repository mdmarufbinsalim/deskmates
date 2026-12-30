#pragma once

#include "platform/process.h"

// Like runProgram, but starts in the given folder. That avoids passing on paths
// with special characters, which some programs don't understand.
int runIn(const std::filesystem::path &folder, const std::filesystem::path &program,
          const std::vector<std::string> &arguments);

// A program that comes with Windows.
std::filesystem::path systemProgram(const wchar_t *name);
