@echo off
setlocal enabledelayedexpansion

echo === Building MyGame ===

if not exist "build\obj\enet" mkdir "build\obj\enet"
if not exist "build\obj\game" mkdir "build\obj\game"

set "INCLUDES=-Iinclude -Isrc"
set "CFLAGS=-std=c11 -O2 %INCLUDES%"
set "CXXFLAGS=-std=c++17 -O2 -Wall %INCLUDES%"
set "LDFLAGS=-Llib -lraylib -lopengl32 -lgdi32 -lwinmm -lws2_32 -static-libgcc -static-libstdc++"

echo [1/3] Compiling ENet...
set "OBJS="
for %%f in (
    src\enet\callbacks.c
    src\enet\compress.c
    src\enet\host.c
    src\enet\list.c
    src\enet\packet.c
    src\enet\peer.c
    src\enet\protocol.c
    src\enet\win32.c
) do (
    set "base=%%~nf"
    gcc %CFLAGS% -c "%%f" -o "build\obj\enet\!base!.o" || goto :error
    set "OBJS=!OBJS! build\obj\enet\!base!.o"
)

echo [2/3] Compiling Game...
for %%f in (src\*.cpp) do (
    set "base=%%~nf"
    g++ %CXXFLAGS% -c "%%f" -o "build\obj\game\!base!.o" || goto :error
    set "OBJS=!OBJS! build\obj\game\!base!.o"
)

echo [3/3] Linking build\mygame.exe...
g++ !OBJS! -o "build\mygame.exe" %LDFLAGS% || goto :error

echo === Build succeeded: build\mygame.exe ===
echo Run from project root so assets\ can be found: build\mygame.exe
exit /b 0

:error
echo === Build failed ===
exit /b 1
