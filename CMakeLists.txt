cmake_minimum_required(VERSION 3.16)
project(pcpet C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

include(FetchContent)
set(RAYLIB_URL https://github.com/raysan5/raylib)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64")
    # Prebuilt, so no extra X11 development packages are needed.
    FetchContent_Declare(raylib URL ${RAYLIB_URL}/releases/download/5.5/raylib-5.5_linux_amd64.tar.gz)
    FetchContent_MakeAvailable(raylib)
    add_library(raylib STATIC IMPORTED)
    set_target_properties(raylib PROPERTIES
        IMPORTED_LOCATION ${raylib_SOURCE_DIR}/lib/libraylib.a
        INTERFACE_INCLUDE_DIRECTORIES ${raylib_SOURCE_DIR}/include
        INTERFACE_LINK_LIBRARIES "GL;m;pthread;dl")
else()
    FetchContent_Declare(raylib URL ${RAYLIB_URL}/archive/refs/tags/5.5.tar.gz)
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(pcpet src/main.cpp)
target_link_libraries(pcpet PRIVATE raylib)

if(WIN32)
    target_sources(pcpet PRIVATE src/platform_windows.cpp)
    set_target_properties(pcpet PROPERTIES WIN32_EXECUTABLE ON)
    if(MSVC)
        target_link_options(pcpet PRIVATE /ENTRY:mainCRTStartup)
    endif()
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(X11 REQUIRED)
    target_sources(pcpet PRIVATE src/platform_x11.cpp)
    target_link_libraries(pcpet PRIVATE X11::X11 X11::Xext)
else()
    target_sources(pcpet PRIVATE src/platform_generic.cpp)
endif()

add_custom_target(run COMMAND pcpet USES_TERMINAL)
