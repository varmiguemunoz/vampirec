#ifndef VAMPIREC_SPAWN_H
#define VAMPIREC_SPAWN_H

#include "entities/enemy.h"

void SpawnUpdate(Enemy enemies[], Vector2 playerPos,
    float dt, float *timer, float *interval);

#endif
