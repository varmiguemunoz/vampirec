#include "entities/xp_gem.h"

#include <math.h>

void XpGemInit(XpGem* g, Vector2 pos, int value)
{
    g->pos = pos;
    g->value = value;
    g->active = true;
}

void XpGemUpdate(XpGem* g, Vector2 playerPos, float dt, float magnetRange)
{
    if (!g->active)
        return;

    float dx = playerPos.x - g->pos.x;
    float dy = playerPos.y - g->pos.y;
    float dist = sqrtf(dx * dx + dy * dy);
    if (dist < magnetRange && dist > 0.0f)
    {
        float speed = 300.0f;
        g->pos.x += (dx / dist) * speed * dt;
        g->pos.y += (dy / dist) * speed * dt;
    }
}

void XpGemDraw(const XpGem* g)
{
    if (!g->active)
        return;
    DrawCircle((int)g->pos.x, (int)g->pos.y, 6, GOLD);
}
