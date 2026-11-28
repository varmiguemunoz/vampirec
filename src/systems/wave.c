#include "systems/wave.h"

#include "entities/enemy.h"
#include "entities/enemy_types.h"

#include <math.h>

#define SPAWN_DISTANCE 500.0f
#define BOSS_SPAWN_DISTANCE 600.0f
#define BOSS_INTERVAL 60.0f

static bool IsSpawnable(const EnemyType* t, float gameTime)
{
  return t->weight > 0.0f && t->unlockTime <= gameTime;
}

static int PickEnemyType(float gameTime)
{
  float totalWeight = 0.0f;
  for (int i = 0; i < NUM_ENEMY_TYPES; i++)
    if (IsSpawnable(&ENEMY_TYPES[i], gameTime))
      totalWeight += ENEMY_TYPES[i].weight;

  float roll = (float)GetRandomValue(0, 10000) / 10000.0f * totalWeight;
  float acc = 0.0f;
  int last = 0;
  for (int i = 0; i < NUM_ENEMY_TYPES; i++)
  {
    if (!IsSpawnable(&ENEMY_TYPES[i], gameTime))
      continue;
    acc += ENEMY_TYPES[i].weight;
    last = i;
    if (roll < acc)
      return i;
  }
  // roll == totalWeight lands here.
  return last;
}

static void SpawnEnemy(Game* g, int type, float distance)
{
  for (int i = 0; i < MAX_ENEMIES; i++)
  {
    if (g->enemies[i].active)
      continue;
    float angle = (float)GetRandomValue(0, 359) * DEG2RAD;
    Vector2 pos = {g->player.pos.x + cosf(angle) * distance,
                   g->player.pos.y + sinf(angle) * distance};
    EnemyInit(&g->enemies[i], pos, type);
    return;
  }
}

void WaveUpdate(Game* g, float dt)
{
  g->gameTime += dt;

  g->spawnInterval = 1.0f - (g->gameTime / 10.0f) * 0.05f;
  if (g->spawnInterval < 0.2f)
    g->spawnInterval = 0.2f;

  g->bossTimer += dt;
  if (g->bossTimer >= BOSS_INTERVAL)
  {
    g->bossTimer = 0.0f;
    SpawnEnemy(g, ENEMY_BOSS, BOSS_SPAWN_DISTANCE);
  }

  g->spawnTimer += dt;
  if (g->spawnTimer >= g->spawnInterval)
  {
    g->spawnTimer = 0.0f;
    SpawnEnemy(g, PickEnemyType(g->gameTime), SPAWN_DISTANCE);
  }
}
