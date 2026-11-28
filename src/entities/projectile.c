#include "entities/projectile.h"

#include "core/sprite.h"

#include <math.h>

static const SpriteAnim ANIM_KNIFE = {0, 4, 10.0f};

void ProjectileInit(Projectile* p, Vector2 pos, Vector2 vel, int damage, float lifetime)
{
  p->pos = pos;
  p->vel = vel;
  p->damage = damage;
  p->lifetime = lifetime;
  p->animTime = 0.0f;
  p->active = true;
}

void ProjectileUpdate(Projectile* p, float dt)
{
  p->pos.x += p->vel.x * dt;
  p->pos.y += p->vel.y * dt;
  p->animTime += dt;
  p->lifetime -= dt;
  if (p->lifetime <= 0)
    p->active = false;
}

void ProjectileDraw(const Projectile* p, Texture2D sheet)
{
  if (!p->active)
    return;
  // The knife sprite points right; rotate it to face its velocity.
  float angle = atan2f(p->vel.y, p->vel.x) * RAD2DEG;
  Rectangle src = SpriteFrame(16, ANIM_KNIFE, p->animTime, true, false);
  SpriteDraw(sheet, src, p->pos, 2.0f, angle, WHITE);
}
