# Jungle Run

A C / SDL2 arcade obstacle-dodger game with optional `SDL2_mixer` audio support, pause/restart controls, player-name score tracking, and a Windows MSYS2 runner (`run.bat`).

## Features

- **Arcade Dodger Gameplay:** Move across an `800x600` window dodging falling obstacles while incrementing your score as obstacles clear the screen.
- **Controls & State Management:** Pause/resume (`P`), restart on game over (`R`), and quit (`Q`).
- **Audio Integration:** Uses `SDL2_mixer` to loop background music and play a retro game-over sound effect when audio files are present.
- **Bootstrap Runner (`run.bat`):** Checks for required audio assets, compiles `Dark.c` into `jungle_run.exe` via MSYS2 UCRT64 `gcc` if missing, and launches the game.

## Project Structure

```text
Jungle Run/
├── Dark.c                                # Main C / SDL2 game source
├── run.bat                               # Windows build & launch script
├── 8-bit-music-on-medium-245247.mp3      # Background music track
├── game-over-retro-video-game-1-422479.mp3 # Game-over sound effect
└── README.md                             # Project documentation
```
![alt text](image.png)
![alt text](image-1.png)
![alt text](image-2.png)