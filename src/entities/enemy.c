#include "entities/enemy.h"

#include "core/sprite.h"
#include "entities/enemy_types.h"

#include <math.h>

void EnemyInit(Enemy* e, Vector2 pos, int type)
{
  const EnemyType* t = &ENEMY_TYPES[type];
  *e = (Enemy){
      .pos = pos,
      .speed = t->speed,
      .hp = t->hp,
      .maxhp = t->hp,
      .radius = t->radius,
      .type = type,
      // Random offset so a crowd does not animate in lockstep.
      .animTime = (float)GetRandomValue(0, 100) / 100.0f,
      .active = true,
  };
}

void EnemyUpdate(Enemy* e, Vector2 playerPos, float dt)
{
  if (!e->active)
    return;
  e->animTime += dt;
  if (e->hitTimer > 0.0f)
    e->hitTimer -= dt;

  float dx = playerPos.x - e->pos.x;
  float dy = playerPos.y - e->pos.y;
  float dist = sqrtf(dx * dx + dy * dy);
  if (dist > 0.0f)
  {
    e->pos.x += (dx / dist) * e->speed * dt;
    e->pos.y += (dy / dist) * e->speed * dt;
  }
  e->facingLeft = dx < 0.0f;
}

void EnemyDraw(const Enemy* e, Texture2D sheet)
{
  if (!e->active)
    return;
  const EnemyType* t = &ENEMY_TYPES[e->type];
  Rectangle src =
      e->hitTimer > 0.0f
          ? SpriteFrame(t->cell, t->hit, ENEMY_HIT_TIME - e->hitTimer, false, e->facingLeft)
          : SpriteFrame(t->cell, t->move, e->animTime, true, e->facingLeft);
  SpriteDraw(sheet, src, e->pos, t->scale, 0.0f, WHITE);
}
