#ifndef VAMPIREC_ENEMY_H
#define VAMPIREC_ENEMY_H

#include "raylib.h"

#define MAX_ENEMIES 500

typedef struct
{
  Vector2 pos;
  float speed;
  int hp;
  int maxhp;
  bool active;
  float radius;
} Enemy;

void EnemyInit(Enemy* e, Vector2 pos, float speed, int hp, float radius);
void EnemyUpdate(Enemy* e, Vector2 playerPos, float dt);
void EnemyDraw(const Enemy* e);

#endif
