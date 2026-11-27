#ifndef VAMPIREC_COLLISION_H
#define VAMPIREC_COLLISION_H

#include "core/game.h"
#include "entities/enemy.h"

void CollisionUpdate(Game* g, float dt);
void EnemySeparation(Enemy enemies[]);
void ProjectileEnemyCollision(Game* g);

#endif
