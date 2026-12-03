cmake_minimum_required(VERSION 3.28)
project(NeonArkanoid VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Link everything statically on Windows so the .exe runs without extra DLLs.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set(SFML_USE_STATIC_STD_LIBS ON CACHE BOOL "" FORCE)
endif()

set(SFML_COMPONENTS Graphics Window Audio System)
if(WIN32)
    list(APPEND SFML_COMPONENTS Main)
endif()

# Use an existing SFML 3 if there is one; otherwise CMake fetches and builds it automatically.
find_package(SFML 3 QUIET COMPONENTS ${SFML_COMPONENTS})
if(NOT SFML_FOUND)
    include(FetchContent)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL)
    FetchContent_MakeAvailable(SFML)
endif()

# Game rules without any window: shared by the game and the tests.
set(LOGIC_SOURCES
    src/game/Ball.cpp
    src/game/Brick.cpp
    src/game/Collision.cpp
    src/game/Level.cpp
    src/game/Paddle.cpp
    src/game/ScoreKeeper.cpp
    src/game/World.cpp
    src/audio/SoundSynth.cpp)

add_executable(NeonArkanoid
    src/main.cpp
    src/core/Game.cpp
    src/audio/AudioManager.cpp
    src/gfx/Background.cpp
    src/gfx/Effects.cpp
    src/gfx/Neon.cpp
    src/gfx/VectorFont.cpp
    src/states/EndState.cpp
    src/states/MenuState.cpp
    src/states/PauseState.cpp
    src/states/PlayState.cpp
    src/states/SettingsState.cpp
    src/ui/Button.cpp
    src/ui/Menu.cpp
    ${LOGIC_SOURCES})

target_include_directories(NeonArkanoid PRIVATE src)
target_link_libraries(NeonArkanoid PRIVATE SFML::Graphics SFML::Window SFML::Audio SFML::System)

if(WIN32)
    target_link_libraries(NeonArkanoid PRIVATE SFML::Main)
    set_target_properties(NeonArkanoid PROPERTIES WIN32_EXECUTABLE ON)
endif()

if(MSVC)
    target_compile_options(NeonArkanoid PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(NeonArkanoid PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Shared SFML found on the system: copy its DLLs next to the game.
if(WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(TARGET NeonArkanoid POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:NeonArkanoid> $<TARGET_FILE_DIR:NeonArkanoid>
        COMMAND_EXPAND_LISTS)
endif()

option(ARKANOID_BUILD_TESTS "Build the logic tests" OFF)
if(ARKANOID_BUILD_TESTS)
    enable_testing()
    add_executable(LogicTests tests/LogicTests.cpp ${LOGIC_SOURCES})
    target_include_directories(LogicTests PRIVATE src)
    target_link_libraries(LogicTests PRIVATE SFML::Graphics SFML::System)
    add_test(NAME LogicTests COMMAND LogicTests)
endif()

install(TARGETS NeonArkanoid RUNTIME DESTINATION .)
