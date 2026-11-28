#ifndef VAMPIREC_ENEMY_H
#define VAMPIREC_ENEMY_H

#include "raylib.h"

#define MAX_ENEMIES 500
#define ENEMY_HIT_TIME 0.15f

typedef struct
{
  Vector2 pos;
  float speed;
  int hp;
  int maxhp;
  float radius;
  int type;
  float animTime;
  float hitTimer;
  bool facingLeft;
  bool active;
} Enemy;

void EnemyInit(Enemy* e, Vector2 pos, int type);
void EnemyUpdate(Enemy* e, Vector2 playerPos, float dt);
void EnemyDraw(const Enemy* e, Texture2D sheet);

#endif
