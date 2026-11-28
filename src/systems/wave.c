#include "systems/wave.h"

#include "entities/enemy.h"
#include "entities/enemy_types.h"

#include <math.h>

void WaveUpdate(Game* g, float dt)
{
  // 1. gametime
  g->gameTime += dt;

  // 2. mode: spawnInterval
  g->spawnInterval = 1.0f - (g->gameTime / 10.0f) * 0.05f;
  if (g->spawnInterval < 0.2f)
    g->spawnInterval = 0.2f;

  // 4. boss 60s
  g->bossTimer += dt;
  if (g->bossTimer >= 60.0f)
  {
    g->bossTimer = 0.0f;
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
      if (g->enemies[i].active)
        continue;
      float angle = (float)GetRandomValue(0, 360) * (3.14159265f / 180.0f);
      float radius = 600.0f;
      Vector2 pos = {g->player.pos.x + 20.0f + cosf(angle) * radius,
                     g->player.pos.y + 20.0f + sinf(angle) * radius};
      EnemyInit(&g->enemies[i], pos, 30.0f, 200, 30.0f);
      break;
    }
  }

  // 3. spawn normal
  g->spawnTimer += dt;
  if (g->spawnTimer >= g->spawnInterval)
  {
    g->spawnTimer = 0.0f;

    // choose type per weight
    float totalWeight = 0;
    for (int i = 0; i < NUM_ENEMY_TYPES; i++)
      totalWeight += ENEMY_TYPES[i].weight;

    float roll = (float)GetRandomValue(0, (int)(totalWeight * 100)) / 100.0f;
    float acc = 0;
    int chosen = 0;
    for (int i = 0; i < NUM_ENEMY_TYPES; i++)
    {
      acc += ENEMY_TYPES[i].weight;
      if (roll < acc)
      {
        chosen = i;
        break;
      }
    }

    // spawner in circles
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
      if (g->enemies[i].active)
        continue;
      float angle = (float)GetRandomValue(0, 360) * (3.14159265f / 180.0f);
      float radius = 500.0f;
      Vector2 pos = {g->player.pos.x + 20.0f + cosf(angle) * radius,
                     g->player.pos.y + 20.0f + sinf(angle) * radius};
      EnemyInit(&g->enemies[i], pos,
                ENEMY_TYPES[chosen].speed,
                ENEMY_TYPES[chosen].hp,
                ENEMY_TYPES[chosen].radius);
      break;
    }
  }
}
