#ifndef VAMPIRE_PLAYER_H
#define VAMPIRE_PLAYER_H

#include "raylib.h"

#define PLAYER_RADIUS 20.0f
#define PLAYER_IFRAMES 1.0f

typedef struct
{
  Vector2 pos; // center
  float speed;
  int hp;
  int maxHp;
  int xp;
  int xpToNext;
  int level;
  float iFrames;
  float animTime;
  bool moving;
  bool facingLeft;
} Player;

void PlayerInit(Player* p, float x, float y);
void PlayerUpdate(Player* p, float dt, int worldW, int worldH);
void PlayerDraw(const Player* p, Texture2D sheet);

#endif
