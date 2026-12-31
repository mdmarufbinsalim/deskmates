#include "platform/desktop.h"
#include "platform/process_windows.h"

#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <initguid.h>
#include <knownfolders.h>
#include <objbase.h>
#include <shlobj.h>

namespace fs = std::filesystem;

static fs::path knownFolder(const KNOWNFOLDERID &id) {
    wchar_t *text = nullptr;
    fs::path folder;
    if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &text))) folder = text;
    CoTaskMemFree(text);
    return folder;
}

static fs::path shortcutIn(const KNOWNFOLDERID &id) {
    fs::path folder = knownFolder(id);
    return folder.empty() ? folder : folder / "deskmates.lnk";
}

static fs::path menuShortcut() { return shortcutIn(FOLDERID_Programs); }
static fs::path loginShortcut() { return shortcutIn(FOLDERID_Startup); }

static bool saveShortcut(IShellLinkW *link, const fs::path &file, const fs::path &program) {
    IPersistFile *storage = nullptr;
    if (FAILED(link->SetPath(program.c_str())) ||
        FAILED(link->SetWorkingDirectory(program.parent_path().c_str())) ||
        FAILED(link->SetDescription(L"Voxel pets that live on your desktop")) ||
        FAILED(link->QueryInterface(IID_IPersistFile, (void **)&storage)))
        return false;
    bool saved = SUCCEEDED(storage->Save(file.c_str(), TRUE));
    storage->Release();
    return saved;
}

static bool createShortcut(const fs::path &file, const fs::path &program) {
    if (file.empty()) return false;
    std::error_code ignored;
    fs::create_directories(file.parent_path(), ignored);

    HRESULT started = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    IShellLinkW *link = nullptr;
    bool saved = false;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW,
                                   (void **)&link))) {
        saved = saveShortcut(link, file, program);
        link->Release();
    }
    if (SUCCEEDED(started)) CoUninitialize();
    return saved;
}

fs::path settingsFolder() {
    fs::path folder = knownFolder(FOLDERID_LocalAppData);
    return folder.empty() ? folder : folder / "deskmates";
}

bool addToAppMenu(const fs::path &program) { return createShortcut(menuShortcut(), program); }

bool menuIconIsCurrent() { return true; }  // it is part of the program

bool prepareTracking(bool) { return false; }

bool startsAtLogin() {
    std::error_code ignored;
    return fs::exists(loginShortcut(), ignored);
}

bool setStartAtLogin(const fs::path &program, bool enabled) {
    if (enabled) return createShortcut(loginShortcut(), program);
    std::error_code error;
    fs::remove(loginShortcut(), error);
    return !error;
}

void removeShortcuts() {
    std::error_code ignored;
    for (const fs::path &file : {menuShortcut(), loginShortcut()}) fs::remove(file, ignored);
}

// Windows can't delete a running program, so a hidden command prompt keeps
// trying for about 30 seconds. Variables keep special characters in the paths
// from being read as commands.
void deleteProgram(const fs::path &program, const fs::path &folder) {
    SetEnvironmentVariableW(L"DESKMATES_PROGRAM", program.c_str());
    SetEnvironmentVariableW(L"DESKMATES_FOLDER", folder.empty() ? nullptr : folder.c_str());
    std::wstring line =
        L"cmd.exe /d /s /c \"for /l %i in (1,1,30) do @if exist \"%DESKMATES_PROGRAM%\" "
        L"(ping -n 2 127.0.0.1 >nul & del /f /q \"%DESKMATES_PROGRAM%\")";
    if (!folder.empty()) line += L" & rmdir /s /q \"%DESKMATES_FOLDER%\"";
    line += L"\"";

    // Starts elsewhere, because a folder in use can't be deleted.
    fs::path shell = systemProgram(L"cmd.exe");
    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process = {};
    if (!CreateProcessW(shell.c_str(), line.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW,
                        nullptr, shell.parent_path().c_str(), &startup, &process))
        return;
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
}
