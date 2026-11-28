#ifndef VAMPIRE_PLAYER_H
#define VAMPIRE_PLAYER_H

#include "raylib.h"

typedef struct
{
    Vector2 pos;
    float speed;
    int hp;
    int maxHp;
    int xp;
    int xpToNext;
    int level;
} Player;

void PlayerInit(Player* p, float x, float y);
void PlayerUpdate(Player* p, float dt, int worldW, int worldH);
void PlayerDraw(const Player* p);

#endif
