#include "entities/player.h"

#include "raymath.h"
#include "world/world.h"

void PlayerInit(Player* p, float x, float y)
{
    p->pos.x = x;
    p->pos.y = y;
    p->hp = 100;
    p->maxHp = 100;

    p->speed = 240.0f;
    p->xp = 0;
    p->xpToNext = 100;
}

void PlayerUpdate(Player* p, float dt, int worldW, int worldH)
{
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
    {
        p->pos.y -= p->speed * dt;
    }
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
    {
        p->pos.y += p->speed * dt;
    }
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
    {
        p->pos.x -= p->speed * dt;
    }
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
    {
        p->pos.x += p->speed * dt;
    }

    p->pos.x = Clamp(p->pos.x, 0, worldW - 40);
    p->pos.y = Clamp(p->pos.y, 0, worldH - 40);
}

void PlayerDraw(const Player* p)
{
    DrawRectangle(p->pos.x, p->pos.y, 40, 40, RED);
}
