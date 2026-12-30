include(FetchContent)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)  # raylib 5.5 asks for less than CMake 4 accepts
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
