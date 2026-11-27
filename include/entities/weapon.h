#ifndef VAMPIREC_WEAPON_H
#define VAMPIREC_WEAPON_H

#include "entities/enemy.h"
#include "entities/projectile.h"
#include "raylib.h"

typedef struct
{
    float cooldown;
    float timer;
    int damage;
    float projectileSpeed;
    float projectileLifetime;
} Weapon;

void WeaponInit(Weapon* w);
void WeaponUpdate(Weapon* w, Projectile projectiles[], Vector2 playerPos, Enemy enemies[],
                  float dt);

#endif
