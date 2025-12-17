cmake_minimum_required(VERSION 3.16)
project(PianoEditor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")

# Find required packages
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(nlohmann_json 3.2.0 QUIET)

if(NOT nlohmann_json_FOUND)
    message(STATUS "nlohmann_json not found, will use header-only version")
endif()

# Source files
set(SOURCES
    src/main.cpp
    src/piano_editor.cpp
    src/note.cpp
    src/track.cpp
    src/audio_engine.cpp
    src/ui_renderer.cpp
    src/file_handler.cpp
    src/effects.cpp
    src/sequencer.cpp
)

# Include directories
include_directories(
    include
    ${SDL2_INCLUDE_DIRS}
)

# Create executable
add_executable(piano-editor ${SOURCES})

# Link libraries
target_link_libraries(piano-editor
    PRIVATE
    ${SDL2_LIBRARIES}
    ${SDL2_IMAGE_LIBRARIES}
    m
)

# Optional: Link nlohmann_json if found
if(nlohmann_json_FOUND)
    target_link_libraries(piano-editor PRIVATE nlohmann_json::nlohmann_json)
endif()

# Installation
install(TARGETS piano-editor DESTINATION bin)
