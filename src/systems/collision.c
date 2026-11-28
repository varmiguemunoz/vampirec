#include "systems/collision.h"

#include "entities/enemy_types.h"
#include "entities/xp_gem.h"
#include "raymath.h"
#include "systems/effects.h"

#include <math.h>

static const SpriteAnim ANIM_HIT_SPARK = {0, 4, 12.0f};

void CollisionUpdate(Game* g)
{
  Player* p = &g->player;
  if (p->iFrames > 0.0f)
    return;

  for (int i = 0; i < MAX_ENEMIES; i++)
  {
    const Enemy* e = &g->enemies[i];
    if (!e->active)
      continue;
    float minDist = PLAYER_RADIUS + e->radius;
    if (Vector2DistanceSqr(p->pos, e->pos) < minDist * minDist)
    {
      p->hp -= ENEMY_TYPES[e->type].damage;
      p->iFrames = PLAYER_IFRAMES;
      return;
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
      float minDist = enemies[i].radius + enemies[j].radius;
      float distSq = dx * dx + dy * dy;
      // Squared check first: skips the sqrt for the vast majority of pairs.
      if (distSq >= minDist * minDist || distSq == 0.0f)
        continue;

      float dist = sqrtf(distSq);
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

static void KillEnemy(Game* g, Enemy* e)
{
  const EnemyType* t = &ENEMY_TYPES[e->type];
  e->active = false;
  g->kills++;
  EffectSpawn(g->effects, g->assets.enemies[e->type], t->cell, t->death, e->pos, t->scale,
              e->facingLeft);

  for (int k = 0; k < MAX_XP_GEMS; k++)
  {
    if (!g->xpGems[k].active)
    {
      XpGemInit(&g->xpGems[k], e->pos, t->xp);
      return;
    }
  }
}

void ProjectileEnemyCollision(Game* g)
{
  for (int i = 0; i < MAX_PROJECTILES; i++)
  {
    Projectile* p = &g->projectiles[i];
    if (!p->active)
      continue;
    for (int j = 0; j < MAX_ENEMIES; j++)
    {
      Enemy* e = &g->enemies[j];
      if (!e->active)
        continue;
      float minDist = PROJECTILE_RADIUS + e->radius;
      if (Vector2DistanceSqr(p->pos, e->pos) >= minDist * minDist)
        continue;

      e->hp -= p->damage;
      p->active = false;
      EffectSpawn(g->effects, g->assets.hitSpark, 16, ANIM_HIT_SPARK, p->pos, 2.0f, false);
      if (e->hp <= 0)
        KillEnemy(g, e);
      else
        e->hitTimer = ENEMY_HIT_TIME;
      break;
    }
  }
}
