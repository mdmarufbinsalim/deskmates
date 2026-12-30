#pragma once

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>

enum class UpdateState { None, Available, Downloading, Ready, Failed };

struct Update {
    std::atomic<UpdateState> state{UpdateState::None};
    std::string version;  // set before the state leaves None
    std::filesystem::path program;

    std::mutex mutex;  // for the members below
    std::condition_variable wake;
    bool checkWanted = false;
    std::chrono::steady_clock::time_point lastCheck;
};

// Shared with background threads, which may outlive the app's main loop.
using Updater = std::shared_ptr<Update>;

// Looks for a newer release in the background. Development builds never update.
Updater startUpdater();

// Looks again now, unless that was done moments ago.
void checkForUpdate(Update &update);

// Downloads the release in the background, ending in Ready or Failed.
void downloadUpdate(const Updater &updater);

// Swaps the program for the downloaded one. Call when Ready.
bool installUpdate(Update &update);

// Text for the menu's update button, empty when there is nothing to offer.
std::string updateLabel(const Update &update);
