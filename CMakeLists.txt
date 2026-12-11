cmake_minimum_required(VERSION 3.24)
project(chip8 VERSION 1.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# CI turns this on so any compiler warning in OUR code fails the build
# (not in GoogleTest, which we don't control).
option(CHIP8_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
function(chip8_warnings target)
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    if(CHIP8_WARNINGS_AS_ERRORS)
        set_target_properties(${target} PROPERTIES COMPILE_WARNING_AS_ERROR ON)
    endif()
endfunction()

# --- The emulator core: pure C++, no SDL. Used by the app, the web version and the tests. ---
add_library(chip8_core src/chip8.cpp)
target_include_directories(chip8_core PUBLIC src)
chip8_warnings(chip8_core)

# --- The app: core + SDL window, keyboard, drawing and sound. ---
add_executable(chip8 src/main.cpp)
target_link_libraries(chip8 PRIVATE chip8_core)
chip8_warnings(chip8)
target_compile_definitions(chip8 PRIVATE CHIP8_VERSION="${PROJECT_VERSION}")

if(EMSCRIPTEN)
    # Web version: Emscripten compiles C++ to WebAssembly and provides its own SDL2.
    target_compile_options(chip8 PRIVATE -sUSE_SDL=2)
    target_link_options(chip8 PRIVATE
        -sUSE_SDL=2
        -sEXPORTED_RUNTIME_METHODS=ccall,FS
        --preload-file ${CMAKE_SOURCE_DIR}/web/games@/games
        --shell-file ${CMAKE_SOURCE_DIR}/web/shell.html
    )
    # Produces index.html + index.js + index.wasm + index.data
    set_target_properties(chip8 PROPERTIES OUTPUT_NAME index SUFFIX ".html")
    # Rebuild the page when the HTML template changes.
    set_property(TARGET chip8 APPEND PROPERTY LINK_DEPENDS ${CMAKE_SOURCE_DIR}/web/shell.html)
else()
    find_package(SDL2 REQUIRED)
    target_link_libraries(chip8 PRIVATE SDL2::SDL2)
endif()

# --- Headless runner: runs a ROM with no window and prints the screen (for test ROMs). ---
if(NOT EMSCRIPTEN)
    add_executable(chip8_headless tools/headless.cpp)
    target_link_libraries(chip8_headless PRIVATE chip8_core)
    chip8_warnings(chip8_headless)
endif()

# --- Unit tests with GoogleTest (downloaded automatically the first time). ---
option(CHIP8_BUILD_TESTS "Build the unit tests" ON)
if(CHIP8_BUILD_TESTS AND NOT EMSCRIPTEN)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(chip8_tests tests/chip8_tests.cpp tests/quirks_tests.cpp tests/rom_tests.cpp)
    target_link_libraries(chip8_tests PRIVATE chip8_core GTest::gtest_main)
    chip8_warnings(chip8_tests)

    include(GoogleTest)
    gtest_discover_tests(chip8_tests)
endif()
