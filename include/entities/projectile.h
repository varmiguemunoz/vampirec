#ifndef VAMPIREC_PROJECTILE_H
#define VAMPIREC_PROJECTILE_H

#include "raylib.h"

#define MAX_PROJECTILES 200
#define PROJECTILE_RADIUS 8.0f

typedef struct
{
  Vector2 pos;
  Vector2 vel;
  float lifetime;
  float animTime;
  int damage;
  bool active;
} Projectile;

void ProjectileInit(Projectile* p, Vector2 pos, Vector2 vel, int damage, float lifetime);
void ProjectileUpdate(Projectile* p, float dt);
void ProjectileDraw(const Projectile* p, Texture2D sheet);

#endif
