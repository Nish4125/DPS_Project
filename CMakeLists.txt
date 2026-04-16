# CMakeLists.txt — Galacta Space Invaders
# Supports macOS (Apple Silicon + Intel) | OpenGL 3.3 | C++17

cmake_minimum_required(VERSION 3.20)
project(Galacta LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ── macOS Frameworks ───────────────────────────────────────────
if(APPLE)
    find_library(COCOA_LIBRARY    Cocoa     REQUIRED)
    find_library(IOKIT_LIBRARY    IOKit     REQUIRED)
    find_library(COREVIDEO_LIBRARY CoreVideo REQUIRED)
    find_library(OPENGL_LIBRARY   OpenGL    REQUIRED)
    set(MACOS_FRAMEWORKS
        ${COCOA_LIBRARY} ${IOKIT_LIBRARY}
        ${COREVIDEO_LIBRARY} ${OPENGL_LIBRARY}
    )
endif()

# ── GLFW (install via: brew install glfw) ─────────────────────
find_package(glfw3 3.3 CONFIG QUIET)
if(NOT glfw3_FOUND)
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(GLFW QUIET glfw3)
    endif()
endif()
if(NOT glfw3_FOUND AND NOT GLFW_FOUND)
    message(FATAL_ERROR "GLFW not found! Install with: brew install glfw")
endif()

# ── GLAD (bundled) ────────────────────────────────────────────
add_library(glad STATIC glad/glad.c)
target_include_directories(glad PUBLIC glad/include)

# ── Galacta executable ────────────────────────────────────────
add_executable(Galacta Galacta/main.cpp)

target_include_directories(Galacta PRIVATE
    glad/include      # glad.h, khrplatform.h
    glm               # glm/*.hpp
    Galacta           # shaders.h
)

target_link_libraries(Galacta PRIVATE
    glad
    glfw
    ${MACOS_FRAMEWORKS}
)

message(STATUS "Galacta — build configured (C++17, OpenGL 3.3)")
