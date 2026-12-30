#pragma once

#include <string>

// Makes sure there is an OpenGL to draw with. Returns false when the app can't
// run. May start the app again, passing it `argument`.
bool prepareGraphics(const std::string &argument);
