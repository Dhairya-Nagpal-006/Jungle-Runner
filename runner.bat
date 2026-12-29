@echo off
setlocal
cd /d "%~dp0"

echo.
echo ============================
echo        JUNGLE RUN
echo ============================
echo.

if not exist "8-bit-music-on-medium-245247.mp3" (
    echo [WARN] Missing 8-bit-music-on-medium-245247.mp3
)
if not exist "game-over-retro-video-game-1-422479.mp3" (
    echo [WARN] Missing game-over-retro-video-game-1-422479.mp3
)

if not exist "jungle_run.exe" (
    echo [INFO] Compiling Dark.c...
    gcc Dark.c -o jungle_run.exe -I"C:\msys64\ucrt64\include\SDL2" -L"C:\msys64\ucrt64\lib" -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf -lSDL2_mixer
    if errorlevel 1 (
        echo.
        echo [ERROR] Build failed! Make sure MSYS2 UCRT64 gcc and SDL2/SDL2_ttf/SDL2_mixer are installed.
        pause
        exit /b 1
    )
    echo [INFO] Build successful!
)

echo [INFO] Launching Jungle Run...
jungle_run.exe
pause