#ifndef VAMPIREC_GAME_H
#define VAMPIREC_GAME_H

#include "raylib.h"
#include "entities/player.h"

typedef enum {
 STATE_TITLE,
 STATE_PLAYING,
 STATE_PAUSED,
 STATE_LEVELUP,
 STATE_GAME_OVER,
} GameState;

typedef struct {
    GameState state;
    Player player;
    int screenWidth;
    int screenHeight;
} Game;

void GameInit(Game *g, int w, int h);
void GameUpdate(Game *g, float dt);
void GameDraw(const Game *g);
void GameClose(Game *g);

#endif
