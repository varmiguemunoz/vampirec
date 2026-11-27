#include "systems/xp.h"
#include "core/game.h"
#include "entities/xp_gem.h"

#include <math.h>

void XpGemsUpdate(Game* g, float dt)
{
    Vector2 playerCenter = {g->player.pos.x + 20.0f, g->player.pos.y + 20.0f};;

    for (int i = 0; i < MAX_XP_GEMS; i++)
    {
        if (!g->xpGems[i].active)
            continue;
        float dx = playerCenter.x - g->xpGems[i].pos.x;
        float dy = playerCenter.y - g->xpGems[i].pos.y;
        float dist = sqrtf(dx * dx + dy * dy);

        if (dist < 150.0f && dist > 0.0f)
        {
            float speed = 300.0f;
            g->xpGems[i].pos.x += (dx / dist) * speed * dt;
            g->xpGems[i].pos.y += (dy / dist) * speed * dt;
        }
    }

    for (int i = 0; i < MAX_XP_GEMS; i++)
    {
        if (!g->xpGems[i].active)
            continue;
        float dx = playerCenter.x - g->xpGems[i].pos.x;
        float dy = playerCenter.y - g->xpGems[i].pos.y;
        float dist = sqrtf(dx * dx + dy * dy);

        if (dist < 20.0f)
        {
            g->player.xp += g->xpGems[i].value;
            g->xpGems[i].active = false;
        }
    }
}
