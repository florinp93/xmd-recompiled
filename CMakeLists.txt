cmake_minimum_required(VERSION 3.25)
project(xmd LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)

set(XMD_SOURCES
    src/main.cpp
    src/crash_log.cpp
    src/error_hooks.cpp
    src/event_queue_hooks.cpp
    src/frame_rate_hooks.cpp
    src/kernel_hooks.cpp
    src/lua_hooks.cpp
)

if(WIN32)
    add_executable(xmd WIN32 ${XMD_SOURCES})
else()
    add_executable(xmd ${XMD_SOURCES})
endif()

target_include_directories(xmd PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

if(TARGET rex::ui)
    target_link_libraries(xmd PRIVATE rex::ui)
endif()

rexglue_setup_target(xmd GPU_PLUGINS xenos)
