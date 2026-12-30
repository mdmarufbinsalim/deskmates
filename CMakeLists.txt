cmake_minimum_required(VERSION 3.16)
project(deskmates C CXX)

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

# Fonts are compiled in, so the program stays a single file.
set(FONTS_HEADER "#pragma once\n")
foreach(font inter icons)
    set(path ${CMAKE_SOURCE_DIR}/assets/${font}.ttf)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${path})
    file(READ ${path} bytes HEX)
    string(REGEX REPLACE "(..)" "0x\\1," bytes "${bytes}")
    string(TOUPPER ${font} name)
    string(APPEND FONTS_HEADER "static const unsigned char ${name}_TTF[] = {${bytes}};\n")
endforeach()
file(WRITE ${CMAKE_BINARY_DIR}/generated/fonts.h "${FONTS_HEADER}")

add_executable(deskmates
    src/main.cpp src/buddy.cpp src/menu.cpp
    src/model.cpp src/animals.cpp src/girl.cpp
    src/animation.cpp src/mud.cpp src/voxel.cpp)
target_include_directories(deskmates PRIVATE ${CMAKE_BINARY_DIR}/generated)
target_link_libraries(deskmates PRIVATE raylib)

if(WIN32)
    target_sources(deskmates PRIVATE src/platform_windows.cpp)
    set_target_properties(deskmates PROPERTIES WIN32_EXECUTABLE ON)
    if(MSVC)
        target_link_options(deskmates PRIVATE /ENTRY:mainCRTStartup)
    endif()
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(X11 REQUIRED)
    target_sources(deskmates PRIVATE src/platform_x11.cpp)
    target_link_libraries(deskmates PRIVATE X11::X11 X11::Xext)
else()
    target_sources(deskmates PRIVATE src/platform_generic.cpp)
endif()

add_custom_target(run COMMAND deskmates fox USES_TERMINAL)
foreach(character cat dog girl)
    add_custom_target(run-${character} COMMAND deskmates ${character} USES_TERMINAL)
endforeach()
