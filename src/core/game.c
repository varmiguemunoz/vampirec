#include "core/game.h"

#include "systems/collision.h"
#include "systems/effects.h"
#include "systems/wave.h"
#include "systems/xp.h"

// Entities
#include "entities/player.h"
#include "entities/projectile.h"
#include "entities/weapon.h"
#include "entities/xp_gem.h"

// UI
#include "ui/gameover.h"
#include "ui/hud.h"
#include "ui/title.h"
#include "ui/ui.h"

#include <math.h>

#define TILE_CELL 16
#define TILE_SCALE 3
#define TILE_SIZE (TILE_CELL * TILE_SCALE)

void GameReset(Game* g)
{
  PlayerInit(&g->player, WORLD_WIDTH / 2.0f, WORLD_HEIGHT / 2.0f);

  for (int i = 0; i < MAX_ENEMIES; i++)
    g->enemies[i].active = false;
  for (int i = 0; i < MAX_PROJECTILES; i++)
    g->projectiles[i].active = false;
  for (int i = 0; i < MAX_XP_GEMS; i++)
    g->xpGems[i].active = false;
  for (int i = 0; i < MAX_EFFECTS; i++)
    g->effects[i].active = false;

  g->spawnTimer = 0.0f;
  g->spawnInterval = 1.0f;
  g->kills = 0;
  g->gameTime = 0.0f;
  g->bossTimer = 0.0f;

  WeaponInit(&g->weapon);

  g->camera.target = g->player.pos;
  g->camera.offset = (Vector2){g->screenWidth / 2.0f, g->screenHeight / 2.0f};
  g->camera.zoom = 1.0f;
  g->camera.rotation = 0.0f;

  g->levelup.selected = 0;
  g->levelup.count = 0;

  g->state = STATE_PLAYING;
}

bool GameInit(Game* g, int w, int h)
{
  g->screenWidth = w;
  g->screenHeight = h;
  g->quit = false;
  if (!AssetsLoad(&g->assets))
    return false;
  GameReset(g);
  g->state = STATE_TITLE;
  return true;
}

static void FollowPlayer(Game* g)
{
  float halfW = g->screenWidth / 2.0f;
  float halfH = g->screenHeight / 2.0f;

  g->camera.target = g->player.pos;
  if (g->camera.target.x < halfW)
    g->camera.target.x = halfW;
  if (g->camera.target.x > WORLD_WIDTH - halfW)
    g->camera.target.x = WORLD_WIDTH - halfW;
  if (g->camera.target.y < halfH)
    g->camera.target.y = halfH;
  if (g->camera.target.y > WORLD_HEIGHT - halfH)
    g->camera.target.y = WORLD_HEIGHT - halfH;

  // Whole-pixel camera keeps pixel art from shimmering.
  g->camera.target.x = roundf(g->camera.target.x);
  g->camera.target.y = roundf(g->camera.target.y);
}

void GameUpdate(Game* g, float dt)
{
  switch (g->state)
  {
    case STATE_TITLE:
      TitleUpdate(g);
      return;
    case STATE_GAME_OVER:
      g->player.animTime += dt;
      EffectsUpdate(g->effects, dt);
      GameOverUpdate(g);
      return;
    case STATE_PAUSED:
      if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE))
        g->state = STATE_PLAYING;
      return;
    case STATE_LEVELUP:
      LevelUpUpdate(&g->levelup, g);
      return;
    case STATE_PLAYING:
      break;
  }

  if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE))
  {
    g->state = STATE_PAUSED;
    return;
  }

  PlayerUpdate(&g->player, dt, WORLD_WIDTH, WORLD_HEIGHT);
  WaveUpdate(g, dt);

  for (int i = 0; i < MAX_ENEMIES; i++)
    if (g->enemies[i].active)
      EnemyUpdate(&g->enemies[i], g->player.pos, dt);

  WeaponUpdate(&g->weapon, g->projectiles, g->player.pos, g->enemies, dt);

  for (int i = 0; i < MAX_PROJECTILES; i++)
    if (g->projectiles[i].active)
      ProjectileUpdate(&g->projectiles[i], dt);

  ProjectileEnemyCollision(g);
  EffectsUpdate(g->effects, dt);
  XpGemsUpdate(g, dt);

  if (g->player.xp >= g->player.xpToNext)
    LevelUpTrigger(&g->levelup, g);

  EnemySeparation(g->enemies);
  CollisionUpdate(g);

  if (g->player.hp <= 0)
  {
    g->player.hp = 0;
    g->player.animTime = 0.0f;
    g->state = STATE_GAME_OVER;
  }

  FollowPlayer(g);
}

// Deterministic per-tile hash so the ground looks random but never changes.
static unsigned TileHash(int x, int y)
{
  unsigned h = (unsigned)x * 73856093u ^ (unsigned)y * 19349663u;
  h ^= h >> 13;
  h *= 0x5bd1e995u;
  h ^= h >> 15;
  return h;
}

static void DrawGround(const Game* g)
{
  float left = g->camera.target.x - g->camera.offset.x;
  float top = g->camera.target.y - g->camera.offset.y;
  int x0 = (int)(left / TILE_SIZE);
  int y0 = (int)(top / TILE_SIZE);
  int x1 = (int)((left + g->screenWidth) / TILE_SIZE);
  int y1 = (int)((top + g->screenHeight) / TILE_SIZE);
  if (x0 < 0)
    x0 = 0;
  if (y0 < 0)
    y0 = 0;

  for (int ty = y0; ty <= y1; ty++)
  {
    for (int tx = x0; tx <= x1; tx++)
    {
      unsigned h = TileHash(tx, ty);
      int col = (int)(h % 4);
      int row = (h >> 8) % 20 == 0 ? 1 : 0; // ~5% decorated tiles
      Rectangle src = {(float)(col * TILE_CELL), (float)(row * TILE_CELL), TILE_CELL, TILE_CELL};
      Rectangle dest = {(float)(tx * TILE_SIZE), (float)(ty * TILE_SIZE), TILE_SIZE, TILE_SIZE};
      DrawTexturePro(g->assets.grass, src, dest, (Vector2){0}, 0.0f, WHITE);
    }
  }
}

void GameDraw(const Game* g)
{
  ClearBackground(UI_BG);

  if (g->state == STATE_TITLE)
  {
    TitleDraw(g);
    return;
  }

  BeginMode2D(g->camera);
  DrawGround(g);

  for (int i = 0; i < MAX_XP_GEMS; i++)
    if (g->xpGems[i].active)
      XpGemDraw(&g->xpGems[i], g->assets.gems[XpGemTier(g->xpGems[i].value)], g->gameTime);

  for (int i = 0; i < MAX_ENEMIES; i++)
    if (g->enemies[i].active)
      EnemyDraw(&g->enemies[i], g->assets.enemies[g->enemies[i].type]);

  EffectsDraw(g->effects);
  PlayerDraw(&g->player, g->assets.hero);

  for (int i = 0; i < MAX_PROJECTILES; i++)
    if (g->projectiles[i].active)
      ProjectileDraw(&g->projectiles[i], g->assets.knife);
  EndMode2D();

  HudDraw(g);

  if (g->state == STATE_PAUSED)
  {
    Font f = g->assets.font;
    float cx = g->screenWidth / 2.0f;
    UiDimScreen(g->screenWidth, g->screenHeight, 170);
    UiTextCentered(f, "PAUSED", cx, 150, UI_FONT_LARGE, UI_TEXT);
    UiTextCentered(f, "P or ESC to resume", cx, 250, UI_FONT_SMALL, UI_MUTED);
  }
  if (g->state == STATE_LEVELUP)
    LevelUpDraw(g);
  if (g->state == STATE_GAME_OVER)
    GameOverDraw(g);
}

void GameClose(Game* g)
{
  AssetsUnload(&g->assets);
}
