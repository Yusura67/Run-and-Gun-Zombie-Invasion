cmake_minimum_required(VERSION 3.16)
project(MyGame LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ENet library (vendored under src/enet)
set(ENET_SOURCES
    src/enet/callbacks.c
    src/enet/compress.c
    src/enet/host.c
    src/enet/list.c
    src/enet/packet.c
    src/enet/peer.c
    src/enet/protocol.c
)

if(WIN32)
    list(APPEND ENET_SOURCES src/enet/win32.c)
else()
    list(APPEND ENET_SOURCES src/enet/unix.c)
endif()

add_library(enet STATIC ${ENET_SOURCES})
target_include_directories(enet PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
if(WIN32)
    target_link_libraries(enet PUBLIC ws2_32 winmm)
endif()

# Game executable
set(GAME_SOURCES
    src/main.cpp
    src/AssetManager.cpp
    src/Boss.cpp
    src/Enemy.cpp
    src/FlyingDemon.cpp
    src/Game.cpp
    src/NetworkManager.cpp
    src/Player.cpp
    src/Props.cpp
    src/UIManager.cpp
)

add_executable(mygame ${GAME_SOURCES})
target_include_directories(mygame PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(mygame PRIVATE
    enet
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/libraylib.a
)

if(WIN32)
    target_link_libraries(mygame PRIVATE opengl32 gdi32 winmm ws2_32)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(mygame PRIVATE -Wall)
endif()
