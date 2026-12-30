#include "platform/process.h"

#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

// Arguments must not contain quotes.
static std::wstring commandLine(const std::filesystem::path &program,
                                const std::vector<std::string> &arguments) {
    std::wstring line = L"\"" + program.wstring() + L"\"";
    for (const std::string &argument : arguments)
        line += L" \"" + std::filesystem::u8path(argument).wstring() + L"\"";
    return line;
}

static bool start(const std::filesystem::path &program, const std::vector<std::string> &arguments,
                  const std::filesystem::path &folder, PROCESS_INFORMATION &process) {
    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);
    std::wstring line = commandLine(program, arguments);
    if (!CreateProcessW(program.c_str(), line.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW,
                        nullptr, folder.empty() ? nullptr : folder.c_str(), &startup, &process))
        return false;
    CloseHandle(process.hThread);
    return true;
}

static int runIn(const std::filesystem::path &folder, const std::filesystem::path &program,
                 const std::vector<std::string> &arguments) {
    PROCESS_INFORMATION process = {};
    if (!start(program, arguments, folder, process)) return -1;
    WaitForSingleObject(process.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(process.hProcess, &code);
    CloseHandle(process.hProcess);
    return (int)code;
}

std::filesystem::path executablePath() {
    wchar_t path[4096];
    DWORD length = GetModuleFileNameW(nullptr, path, 4096);
    if (length == 0 || length == 4096) return {};
    return std::wstring(path, length);
}

int runProgram(const std::filesystem::path &program, const std::vector<std::string> &arguments) {
    return runIn({}, program, arguments);
}

void switchToProgram(const std::filesystem::path &program, const std::string &argument) {
    PROCESS_INFORMATION process = {};
    if (start(program, {argument}, {}, process)) ExitProcess(0);
}

bool downloadFile(const std::string &url, const std::filesystem::path &file) {
    wchar_t system[MAX_PATH];
    UINT length = GetSystemDirectoryW(system, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return false;
    // Run in the file's folder, as curl may not understand a path with special characters.
    return runIn(file.parent_path(), std::filesystem::path(system) / L"curl.exe",
                 {"--fail", "--silent", "--location", "--proto", "=https",
                  "--connect-timeout", "15", "--max-time", "600",
                  "--output", file.filename().u8string(), url}) == 0;
}
