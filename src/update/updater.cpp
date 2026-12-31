#include "update/updater.h"
#include "platform/process.h"
#include "update/releases.h"
#include "version.h"

#include <fstream>
#include <sstream>
#include <thread>
#include <vector>

namespace fs = std::filesystem;

const auto CHECK_INTERVAL = std::chrono::hours(6);
const auto SHORTEST_INTERVAL = std::chrono::minutes(1);

static fs::path sibling(fs::path program, const char *suffix) {
    program += suffix;
    return program;
}

// Empty unless the text looks like 1.2.3.
static std::vector<int> parseVersion(const std::string &text) {
    std::vector<int> numbers;
    std::istringstream stream(text);
    std::string part;
    while (std::getline(stream, part, '.')) {
        bool valid = !part.empty() && part.size() < 9 &&
                     part.find_first_not_of("0123456789") == std::string::npos;
        if (!valid) return {};
        numbers.push_back(std::stoi(part));
    }
    return numbers.size() == 3 ? numbers : std::vector<int>();
}

static std::string latestVersion(const fs::path &program) {
    fs::path file = sibling(program, ".latest");
    std::string version;
    if (downloadFile(RELEASES + "/latest/download/" DESKMATES_ASSET ".version", file)) std::ifstream(file) >> version;
    std::error_code ignored;
    fs::remove(file, ignored);
    return version;
}

static void checkUntilFound(Updater updater) {
    while (true) {
        {
            std::lock_guard<std::mutex> lock(updater->mutex);
            updater->lastCheck = std::chrono::steady_clock::now();
        }
        std::string latest = latestVersion(updater->program);
        if (parseVersion(latest) > parseVersion(DESKMATES_VERSION)) {
            updater->version = latest;
            updater->state = UpdateState::Available;
            return;
        }
        std::unique_lock<std::mutex> lock(updater->mutex);
        updater->wake.wait_for(lock, CHECK_INTERVAL, [&] { return updater->checkWanted; });
        updater->checkWanted = false;
    }
}

void checkForUpdate(Update &update) {
    std::lock_guard<std::mutex> lock(update.mutex);
    if (std::chrono::steady_clock::now() - update.lastCheck < SHORTEST_INTERVAL) return;
    update.checkWanted = true;
    update.wake.notify_one();
}

Updater startUpdater() {
    Updater updater = std::make_shared<Update>();
    if (parseVersion(DESKMATES_VERSION).empty()) return updater;
    updater->program = executablePath();
    if (updater->program.empty()) return updater;

    // Left behind by the previous update, as Windows can't delete a running program.
    std::error_code ignored;
    fs::remove(sibling(updater->program, ".old"), ignored);
    std::thread(checkUntilFound, updater).detach();
    return updater;
}

static bool fetchProgram(const Update &update) {
    fs::path fresh = sibling(update.program, ".new");
    std::error_code error;
    if (downloadFile(RELEASES + "/download/v" + update.version + "/" DESKMATES_ASSET, fresh)) {
        fs::permissions(fresh, fs::status(update.program, error).permissions(), error);
        // Proves that the download is complete and works on this computer.
        if (runProgram(fresh, {"--check-version", update.version}) == 0) return true;
    }
    fs::remove(fresh, error);
    return false;
}

void downloadUpdate(const Updater &updater) {
    UpdateState state = updater->state;
    if (state != UpdateState::Available && state != UpdateState::Failed) return;
    updater->state = UpdateState::Downloading;
    std::thread([updater] {
        updater->state = fetchProgram(*updater) ? UpdateState::Ready : UpdateState::Failed;
    }).detach();
}

bool installUpdate(Update &update) {
    fs::path old = sibling(update.program, ".old");
    std::error_code error, ignored;
    fs::rename(update.program, old, error);
    if (!error) {
        fs::rename(sibling(update.program, ".new"), update.program, error);
        if (error) fs::rename(old, update.program, ignored);
    }
    if (error) update.state = UpdateState::Failed;
    return !error;
}

std::string updateLabel(const Update &update) {
    switch (update.state) {
        case UpdateState::None: return "";
        case UpdateState::Available: return "Update to " + update.version;
        case UpdateState::Downloading:
        case UpdateState::Ready: return "Updating...";
        case UpdateState::Failed: return "Update failed, retry";
    }
    return "";
}
