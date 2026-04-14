cmake_minimum_required(VERSION 3.20)
project(FilmSimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Raylib (installed via homebrew)
find_package(raylib QUIET)
if(NOT raylib_FOUND)
    # Fallback: find via pkg-config
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(RAYLIB REQUIRED raylib)
    include_directories(${RAYLIB_INCLUDE_DIRS})
    link_directories(${RAYLIB_LIBRARY_DIRS})
endif()

# Source files
set(SOURCES
    src/main.cpp
    src/scene.cpp
    src/film_camera.cpp
    src/lighting.cpp
    src/actors.cpp
    src/hud.cpp
    src/recorder.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

if(raylib_FOUND)
    target_link_libraries(${PROJECT_NAME} raylib)
else()
    target_link_libraries(${PROJECT_NAME} ${RAYLIB_LIBRARIES})
endif()

# macOS frameworks
if(APPLE)
    target_link_libraries(${PROJECT_NAME}
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
    )
endif()
