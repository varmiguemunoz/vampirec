#include "entities/projectile.h"

void ProjectileInit(Projectile* p, Vector2 pos, Vector2 vel, int damage, float lifetime)
{
    p->pos = pos;
    p->vel = vel;
    p->damage = damage;
    p->lifetime = lifetime;
    p->active = true;
}

void ProjectileUpdate(Projectile* p, float dt)
{
    // moving the shoot
    p->pos.x += p->vel.x * dt;
    p->pos.y += p->vel.y * dt;
    p->lifetime -= dt;
    if (p->lifetime <= 0)
        p->active = false;
}

void ProjectileDraw(const Projectile* p)
{
    if (!p->active)
        return;
    DrawCircle((int)p->pos.x, (int)p->pos.y, 12, BLUE);
}
