#ifndef VAMPIREC_GAME_H
#define VAMPIREC_GAME_H

#include "raylib.h"
#include "entities/player.h"
#include "world/world.h"
#include "entities/enemy.h"

typedef enum {
 STATE_TITLE,
 STATE_PLAYING,
 STATE_PAUSED,
 STATE_LEVELUP,
 STATE_GAME_OVER
} GameState;

typedef struct {
    GameState state;
    Camera2D camera;
    Player player;
    int screenWidth;
    int screenHeight;

    Enemy enemies[MAX_ENEMIES];
    float spawnTimer;
    float spawnInterval;
    float iFrameTimer;
    int kills;
} Game;

void GameInit(Game *g, int w, int h);
void GameUpdate(Game *g, float dt);
void GameDraw(const Game *g);
void GameClose(Game *g);

#endif
