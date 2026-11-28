#ifndef VAMPIREC_ENEMY_TYPES_H
#define VAMPIREC_ENEMY_TYPES_H

#include "core/sprite.h"

typedef enum
{
  ENEMY_BAT,
  ENEMY_SKELETON,
  ENEMY_ZOMBIE,
  ENEMY_GHOST,
  ENEMY_GOBLIN,
  ENEMY_GOLEM,
  ENEMY_BOSS,
  NUM_ENEMY_TYPES
} EnemyKind;

typedef struct
{
  const char* sprite;
  int cell;
  float scale;
  SpriteAnim move;
  SpriteAnim hit;
  SpriteAnim death;
  float speed;
  int hp;
  float radius;
  int damage;
  int xp;
  float weight; // 0 = never picked by the normal spawner
  float unlockTime;
} EnemyType;

extern const EnemyType ENEMY_TYPES[NUM_ENEMY_TYPES];

#endif
