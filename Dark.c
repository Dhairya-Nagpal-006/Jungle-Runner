#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PLAYER_SIZE 64
#define OBSTACLE_WIDTH 128
#define OBSTACLE_HEIGHT 64
#define OBSTACLE_SPEED 5
#define MAX_OBSTACLES 10

typedef struct {
    int x, y;
    bool active;
} Obstacle;

typedef struct {
    int x, y;
} Player;

Player player;
Obstacle obstacles[MAX_OBSTACLES];
int score = 0;
bool paused = false;
bool gameOver = false;
char playerName[50];

TTF_Font* font;
Mix_Music* bgMusic;
Mix_Chunk* gameOverSound;

void initPlayer() {
    player.x = SCREEN_WIDTH / 2 - PLAYER_SIZE / 2;
    player.y = SCREEN_HEIGHT - PLAYER_SIZE - 10;
}

void spawnObstacle() {
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (!obstacles[i].active) {
            obstacles[i].x = rand() % (SCREEN_WIDTH - OBSTACLE_WIDTH);
            obstacles[i].y = -OBSTACLE_HEIGHT;
            obstacles[i].active = true;
            break;
        }
    }
}

void updateObstacles() {
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (obstacles[i].active) {
            obstacles[i].y += OBSTACLE_SPEED;
            if (obstacles[i].y > SCREEN_HEIGHT) {
                obstacles[i].active = false;
                score++;
            }
        }
    }
}

bool checkCollision(Player p, int x, int y, int w, int h) {
    return p.x < x + w && p.x + PLAYER_SIZE > x &&
           p.y < y + h && p.y + PLAYER_SIZE > y;
}

void renderText(SDL_Renderer* renderer, const char* text, int x, int y) {
    SDL_Color white = {255, 255, 255};
    SDL_Surface* surface = TTF_RenderText_Solid(font, text, white);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dst = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &dst);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

int main(int argc, char* argv[]) {
    printf("Enter your name: ");
    scanf("%49s", playerName);

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    TTF_Init();
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

    SDL_Window* window = SDL_CreateWindow("Jungle Run", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    font = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 24);

    bgMusic = Mix_LoadMUS("8-bit-music-on-medium-245247.mp3");
    gameOverSound = Mix_LoadWAV("game-over-retro-video-game-1-422479.mp3");
    Mix_PlayMusic(bgMusic, -1);

    srand(time(NULL));
    initPlayer();

    bool running = true;
    SDL_Event event;
    Uint32 lastSpawn = SDL_GetTicks();

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN) {
                if (!gameOver && !paused) {
                    if (event.key.keysym.sym == SDLK_LEFT && player.x > 0) player.x -= 20;
                    if (event.key.keysym.sym == SDLK_RIGHT && player.x < SCREEN_WIDTH - PLAYER_SIZE) player.x += 20;
                }
                if (event.key.keysym.sym == SDLK_p) paused = !paused;
                if (gameOver && event.key.keysym.sym == SDLK_r) {
                    score = 0;
                    gameOver = false;
                    Mix_PlayMusic(bgMusic, -1);
                    initPlayer();
                    for (int i = 0; i < MAX_OBSTACLES; i++) obstacles[i].active = false;
                }
                if (gameOver && event.key.keysym.sym == SDLK_q) running = false;
            }
        }

        if (!paused && !gameOver) {
            if (SDL_GetTicks() - lastSpawn > 1000) {
                spawnObstacle();
                lastSpawn = SDL_GetTicks();
            }

            updateObstacles();

            for (int i = 0; i < MAX_OBSTACLES; i++) {
                if (obstacles[i].active && checkCollision(player, obstacles[i].x, obstacles[i].y, OBSTACLE_WIDTH, OBSTACLE_HEIGHT)) {
                    gameOver = true;
                    Mix_HaltMusic();
                    Mix_PlayChannel(-1, gameOverSound, 0);
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // jungle green
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // red player
        SDL_Rect playerRect = {player.x, player.y, PLAYER_SIZE, PLAYER_SIZE};
        SDL_RenderFillRect(renderer, &playerRect);

        SDL_SetRenderDrawColor(renderer, 139, 69, 19, 255); // brown obstacle
        for (int i = 0; i < MAX_OBSTACLES; i++) {
            if (obstacles[i].active) {
                SDL_Rect obsRect = {obstacles[i].x, obstacles[i].y, OBSTACLE_WIDTH, OBSTACLE_HEIGHT};
                SDL_RenderFillRect(renderer, &obsRect);
            }
        }

        char scoreText[64];
        sprintf(scoreText, "%s | Score: %d", playerName, score);
        renderText(renderer, scoreText, 10, 10);

        if (paused) renderText(renderer, "Paused - Press P to Resume", SCREEN_WIDTH / 2 - 150, SCREEN_HEIGHT / 2);
        if (gameOver) {
            renderText(renderer, "Game Over!", SCREEN_WIDTH / 2 - 80, SCREEN_HEIGHT / 2 - 40);
            renderText(renderer, "Press R to Restart or Q to Quit", SCREEN_WIDTH / 2 - 180, SCREEN_HEIGHT / 2);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    Mix_FreeMusic(bgMusic);
    Mix_FreeChunk(gameOverSound);
    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    Mix_CloseAudio();
    TTF_Quit();
    SDL_Quit();
    return 0;
}