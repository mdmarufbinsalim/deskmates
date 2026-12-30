#pragma once

#include "version.h"

#include <string>

const std::string RELEASES = "https://github.com/mdmarufbinsalim/deskmates/releases";

inline bool isRelease() { return std::string(DESKMATES_VERSION) != "dev"; }

// A file from this build's own release, or from the latest for development builds.
inline std::string releaseFile(const std::string &name) {
    return RELEASES + (isRelease() ? "/download/v" DESKMATES_VERSION "/" : "/latest/download/") + name;
}
