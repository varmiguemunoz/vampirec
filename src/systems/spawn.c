#include "systems/spawn.h"
#include <math.h>

void SpawnUpdate(Enemy enemies[], Vector2 playerPos, float dt, float *timer, float *interval) {
    *timer += dt;
    if (*timer < *interval) return;
    *timer = 0.0f;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if(enemies[i].active) continue;
        float angle = (float)GetRandomValue(0, 360) * (PI / 180.0f);
        float radius = 500.0f;

        Vector2 pos = {
            playerPos.x + cosf(angle) * radius,
            playerPos.y + sinf(angle) * radius
        };
        EnemyInit(&enemies[i], pos, 80.0f, 20);
        break;
    }
}
