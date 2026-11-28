#ifndef VAMPIREC_GAME_H
#define VAMPIREC_GAME_H

#include "raylib.h"
#include "world/world.h"

// Entities
#include "entities/enemy.h"
#include "entities/player.h"
#include "entities/projectile.h"
#include "entities/weapon.h"
#include "entities/xp_gem.h"
#include "gameplay/levelup.h"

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
    Camera2D camera;
    Player player;
    int screenWidth;
    int screenHeight;

    Enemy enemies[MAX_ENEMIES];
    float spawnTimer;
    float spawnInterval;
    float iFrameTimer;
    int kills;

    Projectile projectiles[MAX_PROJECTILES];
    XpGem xpGems[MAX_XP_GEMS];
    Weapon weapon;

    LevelUpState levelup;
};

void GameInit(Game* g, int w, int h);
void GameUpdate(Game* g, float dt);
void GameDraw(const Game* g);
void GameClose(Game* g);

#endif
