cmake_minimum_required(VERSION 3.16)
project(deskmates C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Lets the Windows build run without the Visual C++ redistributable.
set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

include(cmake/raylib.cmake)
include(cmake/embed.cmake)

# Set for releases. Only those can update themselves.
set(DESKMATES_VERSION dev CACHE STRING "Version, such as 1.2.3")
set(DESKMATES_ASSET "" CACHE STRING "Name of this build's file in the release")
configure_file(cmake/version.h.in ${CMAKE_BINARY_DIR}/generated/version.h @ONLY)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(FILTER SOURCES EXCLUDE REGEX "/src/platform/")
add_executable(deskmates ${SOURCES})
target_include_directories(deskmates PRIVATE src ${CMAKE_BINARY_DIR}/generated)
find_package(Threads REQUIRED)
target_link_libraries(deskmates PRIVATE raylib Threads::Threads)

if(WIN32)
    target_sources(deskmates PRIVATE
        src/platform/windows.cpp src/platform/process_windows.cpp src/platform/graphics_windows.cpp
        src/platform/desktop_windows.cpp src/platform/windows.rc)
    target_include_directories(deskmates PRIVATE assets)  # the icon in windows.rc
    target_link_libraries(deskmates PRIVATE ole32 shell32 uuid)
    set_target_properties(deskmates PROPERTIES WIN32_EXECUTABLE ON)
    if(MSVC)
        target_link_options(deskmates PRIVATE /ENTRY:mainCRTStartup)
    endif()
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(X11 REQUIRED)
    target_sources(deskmates PRIVATE
        src/platform/x11.cpp src/platform/process_posix.cpp src/platform/graphics_generic.cpp
        src/platform/desktop_linux.cpp src/platform/executable_linux.cpp)
    target_link_libraries(deskmates PRIVATE X11::X11 X11::Xext ${CMAKE_DL_LIBS})
    file(GLOB CURSOR_SOURCES CONFIGURE_DEPENDS src/platform/cursor/*.cpp)
    target_sources(deskmates PRIVATE ${CURSOR_SOURCES})
    # Fewer requirements for the system it runs on.
    target_link_options(deskmates PRIVATE -static-libstdc++ -static-libgcc)
elseif(APPLE)
    target_sources(deskmates PRIVATE
        src/platform/mac.mm src/platform/process_posix.cpp src/platform/graphics_generic.cpp
        src/platform/desktop_mac.cpp src/platform/executable_mac.cpp)
    set_source_files_properties(src/platform/mac.mm PROPERTIES COMPILE_OPTIONS -fobjc-arc)
    target_link_libraries(deskmates PRIVATE "-framework Cocoa" "-framework CoreServices")
else()
    target_sources(deskmates PRIVATE
        src/platform/generic.cpp src/platform/process_posix.cpp src/platform/graphics_generic.cpp
        src/platform/desktop_generic.cpp src/platform/executable_linux.cpp)
endif()

set(CHARACTER fox CACHE STRING "Character started by the run target")
add_custom_target(run COMMAND deskmates ${CHARACTER} USES_TERMINAL)
