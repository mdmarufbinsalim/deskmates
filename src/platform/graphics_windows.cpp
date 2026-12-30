#include "platform/graphics.h"
#include "platform/process_windows.h"
#include "update/releases.h"

#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace fs = std::filesystem;

// Set when the app restarts itself to use the software renderer.
const wchar_t *SOFTWARE_VARIABLE = L"DESKMATES_SOFTWARE_RENDERER";
const char *RENDERER_ARCHIVE = "software-renderer-windows-x86_64.zip";

static bool createsContext(HMODULE library, HDC device) {
    auto createContext = (HGLRC(WINAPI *)(HDC))GetProcAddress(library, "wglCreateContext");
    auto deleteContext = (BOOL(WINAPI *)(HGLRC))GetProcAddress(library, "wglDeleteContext");
    auto makeCurrent = (BOOL(WINAPI *)(HDC, HGLRC))GetProcAddress(library, "wglMakeCurrent");
    auto findFunction = (PROC(WINAPI *)(LPCSTR))GetProcAddress(library, "wglGetProcAddress");
    if (!createContext || !deleteContext || !makeCurrent || !findFunction) return false;

    PIXELFORMATDESCRIPTOR format = {};
    format.nSize = sizeof(format);
    format.nVersion = 1;
    format.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    format.cColorBits = 32;
    if (!SetPixelFormat(device, ChoosePixelFormat(device, &format), &format)) return false;

    // Newer contexts can only be asked for through an older one.
    HGLRC basic = createContext(device);
    if (!basic) return false;
    HGLRC modern = nullptr;
    if (makeCurrent(device, basic)) {
        auto createModern = (HGLRC(WINAPI *)(HDC, HGLRC, const int *))findFunction("wglCreateContextAttribsARB");
        const int version33[] = {0x2091, 3, 0x2092, 3, 0x9126, 1, 0};  // major, minor, core profile
        if (createModern) modern = createModern(device, nullptr, version33);
        makeCurrent(nullptr, nullptr);
    }
    if (modern) deleteContext(modern);
    deleteContext(basic);
    return modern != nullptr;
}

static bool supportsOpenGL33() {
    HMODULE library = LoadLibraryW(L"opengl32.dll");
    HWND window = CreateWindowExW(0, L"STATIC", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                                  nullptr, nullptr);
    if (!library || !window) return false;
    HDC device = GetDC(window);
    bool supported = createsContext(library, device);
    ReleaseDC(window, device);
    DestroyWindow(window);
    return supported;
}

static fs::path rendererFolder() {
    const wchar_t *data = _wgetenv(L"LOCALAPPDATA");
    return data ? fs::path(data) / "deskmates" / "software-renderer" : fs::path();
}

static bool isInstalled(const fs::path &folder) {
    std::error_code ignored;
    return fs::exists(folder / "opengl32.dll", ignored) &&
           fs::exists(folder / "libgallium_wgl.dll", ignored);
}

static bool installRenderer(const fs::path &folder) {
    if (folder.empty()) return false;
    if (isInstalled(folder)) return true;

    // Unpacked next to its final place, so that an interrupted download is never used.
    fs::path unfinished = folder;
    unfinished += ".part";
    std::error_code error;
    fs::remove_all(unfinished, error);
    fs::create_directories(unfinished, error);
    bool complete = downloadFile(releaseFile(RENDERER_ARCHIVE), unfinished / RENDERER_ARCHIVE) &&
                    runIn(unfinished, systemProgram(L"tar.exe"), {"-xf", RENDERER_ARCHIVE}) == 0 &&
                    isInstalled(unfinished);
    if (complete) {
        fs::remove(unfinished / RENDERER_ARCHIVE, error);
        fs::remove_all(folder, error);
        fs::rename(unfinished, folder, error);
        complete = !error;
    }
    fs::remove_all(unfinished, error);
    return complete;
}

// raylib looks for opengl32.dll by name and gets the one that is already loaded.
static bool loadRenderer(const fs::path &folder) {
    SetEnvironmentVariableW(L"GALLIUM_DRIVER", L"llvmpipe");
    return LoadLibraryExW((folder / "opengl32.dll").c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
}

static int showMessage(const wchar_t *text, UINT style) {
    return MessageBoxW(nullptr, text, L"deskmates", style | MB_SETFOREGROUND);
}

bool prepareGraphics(const std::string &argument) {
    fs::path folder = rendererFolder();
    bool useSoftware = GetEnvironmentVariableW(SOFTWARE_VARIABLE, nullptr, 0) > 0;
    if (!useSoftware) {
        if (supportsOpenGL33()) return true;
        if (!isInstalled(folder) &&
            showMessage(L"This computer has no graphics driver with OpenGL 3.3, which deskmates "
                        L"needs.\n\nDownload a software renderer (23 MB) to run without it?",
                        MB_YESNO | MB_ICONQUESTION) != IDYES)
            return false;
    }
    if (!installRenderer(folder)) {
        showMessage(L"The software renderer could not be downloaded. Check your internet "
                    L"connection and start deskmates again.", MB_ICONERROR);
        return false;
    }
    if (!useSoftware) {
        // Windows' own OpenGL is loaded by now, so start afresh.
        SetEnvironmentVariableW(SOFTWARE_VARIABLE, L"1");
        switchToProgram(executablePath(), argument);
        return false;
    }
    if (loadRenderer(folder)) return true;
    showMessage(L"The software renderer could not be started.", MB_ICONERROR);
    return false;
}
