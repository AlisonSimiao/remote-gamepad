cmake_minimum_required(VERSION 3.14)
project(GamepadServer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

# We use FetchContent to get ixwebsocket
include(FetchContent)
FetchContent_Declare(
  ixwebsocket
  GIT_REPOSITORY https://github.com/machinezone/IXWebSocket.git
  GIT_TAG        v11.4.4
)

# Disable ixwebsocket tests and examples
set(IXWEBSOCKET_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(IXWEBSOCKET_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(USE_TLS OFF CACHE BOOL "" FORCE) # Disable TLS to keep it simple, it's local LAN

FetchContent_MakeAvailable(ixwebsocket)

# Create executable
add_executable(gamepad_server
    src/main.cpp
    src/websocket.cpp
    src/gamepad.cpp
)

target_link_libraries(gamepad_server PRIVATE
    ${SDL2_LIBRARIES}
    ixwebsocket
)

target_include_directories(gamepad_server PRIVATE src)

if(SDL2_INCLUDE_DIRS)
    target_include_directories(gamepad_server PRIVATE ${SDL2_INCLUDE_DIRS})
endif()

