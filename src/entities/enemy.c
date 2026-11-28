#include "entities/enemy.h"

#include <math.h>

void EnemyInit(Enemy* e, Vector2 pos, float speed, int hp, float radius)
{
  e->pos = pos;
  e->speed = speed;
  e->hp = hp;
  e->maxhp = hp;
  e->radius = radius;
  e->active = true;
}

void EnemyUpdate(Enemy* e, Vector2 playerPos, float dt)
{
  if (!e->active)
    return;
  // Redirect enemies to the player position
  float dx = playerPos.x - e->pos.x;
  float dy = playerPos.y - e->pos.y;

  float dist = sqrt(dx * dx + dy * dy);
  if (dist > 0)
  {
    e->pos.x += (dx / dist) * e->speed * dt;
    e->pos.y += (dy / dist) * e->speed * dt;
  }
}

void EnemyDraw(const Enemy* e)
{
  if (!e->active)
    return;
  DrawCircle((int)e->pos.x, (int)e->pos.y, e->radius, BROWN);
}
