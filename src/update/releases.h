#pragma once

#include "version.h"

#include <string>

const std::string RELEASES = "https://github.com/mdmarufbinsalim/deskmates/releases";

// A file from this build's own release, or from the latest for development builds.
inline std::string releaseFile(const std::string &name) {
    std::string version = DESKMATES_VERSION;
    return RELEASES + (version == "dev" ? "/latest/download/" : "/download/v" + version + "/") + name;
}
