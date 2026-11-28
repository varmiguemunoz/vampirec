#ifndef VAMPIREC_GAME_H
#define VAMPIREC_GAME_H

#include "core/assets.h"
#include "raylib.h"
#include "world/world.h"

// Entities
#include "entities/enemy.h"
#include "entities/enemy_types.h"
#include "entities/player.h"
#include "entities/projectile.h"
#include "entities/weapon.h"
#include "entities/xp_gem.h"
#include "gameplay/levelup.h"
#include "systems/effects.h"
#include "systems/wave.h"

typedef enum
{
  STATE_TITLE,
  STATE_PLAYING,
  STATE_PAUSED,
  STATE_LEVELUP,
  STATE_GAME_OVER
} GameState;

struct Game
{
  GameState state;
  bool quit;
  Camera2D camera;
  Player player;
  int screenWidth;
  int screenHeight;
  Assets assets;

  Enemy enemies[MAX_ENEMIES];
  float spawnTimer;
  float spawnInterval;
  int kills;

  Projectile projectiles[MAX_PROJECTILES];
  XpGem xpGems[MAX_XP_GEMS];
  Effect effects[MAX_EFFECTS];
  Weapon weapon;

  LevelUpState levelup;
  float gameTime;
  float bossTimer;
};

bool GameInit(Game* g, int w, int h);
void GameReset(Game* g);
void GameUpdate(Game* g, float dt);
void GameDraw(const Game* g);
void GameClose(Game* g);

#endif
