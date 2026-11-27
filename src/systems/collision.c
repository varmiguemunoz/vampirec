#include "systems/collision.h"

#include "entities/xp_gem.h"

#include <math.h>

void CollisionUpdate(Game* g, float dt)
{
    if (g->iFrameTimer > 0.0f)
        g->iFrameTimer -= dt;

    float playerRadius = 20.0f;
    float enemyRadius = 12.0f;

    for (int index = 0; index < MAX_ENEMIES; index++)
    {
        if (!g->enemies[index].active)
            continue;

        float px = g->player.pos.x + 20.0f;
        float py = g->player.pos.y + 20.0f;

        float dx = px - g->enemies[index].pos.x;
        float dy = py - g->enemies[index].pos.y;
        float dist = sqrtf(dx * dx + dy * dy);

        if (dist < playerRadius + enemyRadius && g->iFrameTimer <= 0.0f)
        {
            g->player.hp -= 10;
            g->iFrameTimer = 1.0f;
        }
    }
}

void EnemySeparation(Enemy enemies[])
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!enemies[i].active)
            continue;
        for (int j = i + 1; j < MAX_ENEMIES; j++)
        {
            if (!enemies[j].active)
                continue;
            float dx = enemies[j].pos.x - enemies[i].pos.x;
            float dy = enemies[j].pos.y - enemies[i].pos.y;
            float dist = sqrtf(dx * dx + dy * dy);
            float minDist = 24.0f;
            if (dist < minDist && dist > 0.0f)
            {
                float overlap = (minDist - dist) * 0.5f;
                float nx = dx / dist;
                float ny = dy / dist;
                enemies[i].pos.x -= nx * overlap;
                enemies[i].pos.y -= ny * overlap;
                enemies[j].pos.x += nx * overlap;
                enemies[j].pos.y += ny * overlap;
            }
        }
    }
}

void ProjectileEnemyCollision(Game* g)
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        if (!g->projectiles[i].active)
            continue;
        for (int j = 0; j < MAX_ENEMIES; j++)
        {
            if (!g->enemies[j].active)
                continue;
            float dx = g->projectiles[i].pos.x - g->enemies[j].pos.x;
            float dy = g->projectiles[i].pos.y - g->enemies[j].pos.y;
            float dist = sqrtf(dx * dx + dy * dy);

            if (dist < 12.0f + 6.0f)
            {
                g->enemies[j].hp -= g->projectiles[i].damage;
                g->projectiles[i].active = false;
                if (g->enemies[j].hp <= 0)
                {
                    g->enemies[j].active = false;
                    g->kills++;
                    for (int k = 0; k < MAX_XP_GEMS; k++)
                    {
                        if (!g->xpGems[k].active)
                        {
                            XpGemInit(&g->xpGems[k], g->enemies[j].pos, 10);
                            break;
                        }
                    }
                }
                break;
            }
        }
    }
}
