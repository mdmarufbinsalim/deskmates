#pragma once

#include "setup/setup.h"

// Runs until the user quits. `character` is an index into CHARACTERS.
// Returns the exit code.
int runApp(int character, Setup setup);
