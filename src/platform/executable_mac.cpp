#include "platform/process.h"

#include <mach-o/dyld.h>

std::filesystem::path executablePath() {
    char path[4096];
    uint32_t size = sizeof(path);
    if (_NSGetExecutablePath(path, &size) != 0) return {};
    std::error_code error;
    return std::filesystem::canonical(path, error);
}
