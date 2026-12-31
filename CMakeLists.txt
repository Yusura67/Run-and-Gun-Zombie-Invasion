cmake_minimum_required(VERSION 3.16)
project(MyGame LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ENet library (vendored under external/enet)
set(ENET_SOURCES
    external/enet/src/callbacks.c
    external/enet/src/compress.c
    external/enet/src/host.c
    external/enet/src/list.c
    external/enet/src/packet.c
    external/enet/src/peer.c
    external/enet/src/protocol.c
)

if(WIN32)
    list(APPEND ENET_SOURCES external/enet/src/win32.c)
else()
    list(APPEND ENET_SOURCES external/enet/src/unix.c)
endif()

add_library(enet STATIC ${ENET_SOURCES})
target_include_directories(enet PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/external/enet/include)
if(WIN32)
    target_link_libraries(enet PUBLIC ws2_32 winmm)
endif()

# Game executable
set(GAME_SOURCES
    src/main.cpp
    src/core/AssetManager.cpp
    src/core/Game.cpp
    src/entities/Boss.cpp
    src/entities/Enemy.cpp
    src/entities/FlyingDemon.cpp
    src/entities/Player.cpp
    src/entities/Props.cpp
    src/gameplay/BossSystem.cpp
    src/gameplay/CombatSystems.cpp
    src/gameplay/CutsceneSystem.cpp
    src/gameplay/WorldRenderer.cpp
    src/network/NetworkManager.cpp
    src/network/NetworkSync.cpp
    src/states/CreditsState.cpp
    src/states/LobbyState.cpp
    src/states/MenuState.cpp
    src/states/PlayingState.cpp
    src/states/SplashState.cpp
    src/states/StoryState.cpp
    src/states/SurvivalState.cpp
    src/states/VictoryState.cpp
    src/ui/UIManager.cpp
)

add_executable(mygame ${GAME_SOURCES})
target_include_directories(mygame PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/external/raylib/include
    ${CMAKE_CURRENT_SOURCE_DIR}/external/enet/include
)

target_link_libraries(mygame PRIVATE
    enet
    ${CMAKE_CURRENT_SOURCE_DIR}/external/raylib/lib/libraylib.a
)

if(WIN32)
    target_link_libraries(mygame PRIVATE opengl32 gdi32 winmm ws2_32)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(mygame PRIVATE -Wall)
endif()
