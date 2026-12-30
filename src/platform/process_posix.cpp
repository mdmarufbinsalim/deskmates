#include "platform/process.h"

#include <fcntl.h>
#include <spawn.h>
#include <sys/file.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <cstdlib>

extern char **environ;

std::filesystem::path executablePath() {
    std::error_code error;
    return std::filesystem::read_symlink("/proc/self/exe", error);
}

bool claimName(const std::string &name) {
    const char *runtime = std::getenv("XDG_RUNTIME_DIR");
    std::filesystem::path folder = runtime && *runtime ? runtime : "/tmp";
    std::filesystem::path file = folder / (name + "-" + std::to_string(getuid()) + ".lock");
    int lock = open(file.c_str(), O_CREAT | O_RDWR | O_CLOEXEC | O_NOFOLLOW, 0600);
    // Better to run twice than not at all.
    return lock < 0 || flock(lock, LOCK_EX | LOCK_NB) == 0 || errno != EWOULDBLOCK;
}

int runProgram(const std::filesystem::path &program, const std::vector<std::string> &arguments) {
    std::string name = program.string();
    std::vector<char *> argv = {name.data()};
    for (const std::string &argument : arguments) argv.push_back(const_cast<char *>(argument.c_str()));
    argv.push_back(nullptr);

    pid_t child;
    if (posix_spawnp(&child, name.c_str(), nullptr, nullptr, argv.data(), environ) != 0) return -1;
    int status;
    while (waitpid(child, &status, 0) < 0)
        if (errno != EINTR) return -1;
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

void switchToProgram(const std::filesystem::path &program, const std::string &argument) {
    execl(program.c_str(), program.c_str(), argument.c_str(), (char *)nullptr);
}

bool downloadFile(const std::string &url, const std::filesystem::path &file) {
    return runProgram("curl", {"--fail", "--silent", "--location", "--proto", "=https",
                               "--connect-timeout", "15", "--max-time", "600",
                               "--output", file.string(), url}) == 0;
}
