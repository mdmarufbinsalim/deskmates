#pragma once

#include <atomic>
#include <filesystem>
#include <memory>
#include <string>

enum class UpdateState { None, Available, Downloading, Ready, Failed };

struct Update {
    std::atomic<UpdateState> state{UpdateState::None};
    std::string version;  // set before the state leaves None
    std::filesystem::path program;
};

// Shared with background threads, which may outlive the app's main loop.
using Updater = std::shared_ptr<Update>;

// Looks for a newer release in the background. Development builds never update.
Updater startUpdater();

// Downloads the release in the background, ending in Ready or Failed.
void downloadUpdate(const Updater &updater);

// Swaps the program for the downloaded one. Call when Ready.
bool installUpdate(Update &update);

// Text for the menu's update button, empty when there is nothing to offer.
std::string updateLabel(const Update &update);
