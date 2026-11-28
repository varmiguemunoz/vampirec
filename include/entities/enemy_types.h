#ifndef VAMPIREC_ENEMY_TYPES_H
#define VAMPIREC_ENEMY_TYPES_H

#include "entities/enemy.h"

typedef struct
{
  float speed;
  int hp;
  float radius;
  float weight;
} EnemyType;

#define NUM_ENEMY_TYPES 3
extern const EnemyType ENEMY_TYPES[NUM_ENEMY_TYPES];

#endif
