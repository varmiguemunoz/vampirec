#include "systems/collision.h"
#include <math.h>

void CollisionUpdate(Game *g, float dt) {
    if(g->iFrameTimer > 0.0f) g->iFrameTimer -= dt;

    float playerRadius = 20.0f;
    float enemyRadius = 12.0f;

    for (int index = 0; index < MAX_ENEMIES; index++) {
        if (g->enemies[index].active) continue;

        float px = g->player.pos.x + 20.0f;
        float py = g->player.pos.y + 20.0f;

        float dx = px - g->enemies[index].pos.x;
        float dy = py - g->enemies[index].pos.y;
        float dist = sqrtf(dx*dx + dy*dy);

        if(dist < playerRadius + enemyRadius && g->iFrameTimer <= 0.0f) {
            g->player.hp -= 10;
            g->iFrameTimer = 1.0f;
        }
    }
}
