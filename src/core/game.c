#include "core/game.h"

#include "systems/collision.h"
#include "systems/spawn.h"
#include "systems/xp.h"

// Entities
#include "entities/player.h"
#include "entities/projectile.h"
#include "entities/weapon.h"
#include "entities/xp_gem.h"

void GameInit(Game* g, int w, int h)
{
    g->screenWidth = w;
    g->screenHeight = h;
    g->state = STATE_PLAYING;

    PlayerInit(&g->player, w / 2.0f, h / 2.0f);
    g->player.level = 1;
    g->player.xp = 0;
    g->player.xpToNext = 10;
    g->levelup.selected = 0;

    g->camera.target = (Vector2){g->player.pos.x + 20, g->player.pos.y + 20};
    g->camera.offset = (Vector2){w / 2.0f, h / 2.0f};
    g->camera.zoom = 1.0f;
    g->camera.rotation = 0.0f;

    // ENEMY INIT
    for (int index = 0; index < MAX_ENEMIES; index++)
        g->enemies[index].active = false;
    g->spawnTimer = 0.0f;
    g->spawnInterval = 1.0f;
    g->iFrameTimer = 0.0f;
    g->kills = 0;

    // PROJECTILES AND GEMS INIT
    for (int i = 0; i < MAX_PROJECTILES; i++)
        g->projectiles[i].active = false;
    for (int i = 0; i < MAX_XP_GEMS; i++)
        g->xpGems[i].active = false;
    WeaponInit(&g->weapon);
}

void GameUpdate(Game* g, float dt)
{
    if (g->state == STATE_LEVELUP) {
        LevelUpUpdate(&g->levelup, g);
        return;
    }
    if (g->state != STATE_PLAYING)
        return;

    PlayerUpdate(&g->player, dt, g->screenWidth, g->screenHeight);
    SpawnUpdate(g->enemies, g->player.pos, dt, &g->spawnTimer, &g->spawnInterval);

    for (int i = 0; i < MAX_ENEMIES; i++)
        if (g->enemies[i].active)
            EnemyUpdate(&g->enemies[i], (Vector2){g->player.pos.x + 20, g->player.pos.y + 20}, dt);

    WeaponUpdate(&g->weapon, g->projectiles, g->player.pos, g->enemies, dt);

    for (int i = 0; i < MAX_PROJECTILES; i++)
        if (g->projectiles[i].active)
            ProjectileUpdate(&g->projectiles[i], dt);

    ProjectileEnemyCollision(g);
    XpGemsUpdate(g, dt);

    if(g->player.xp >= g->player.xpToNext) {
        LevelUpTrigger(&g->levelup, g);
    }

    EnemySeparation(g->enemies);
    CollisionUpdate(g, dt);

    // CAMERA: 2D Camera integration here
    float halfW = g->screenWidth / 2.0f;
    float halfH = g->screenHeight / 2.0f;

    g->camera.target.x = g->player.pos.x + 20.0f;
    g->camera.target.y = g->player.pos.y + 20.0f;

    if (g->camera.target.x < halfW)
    {
        g->camera.target.x = halfW;
    }
    if (g->camera.target.x > WORLD_WIDTH - halfW)
    {
        g->camera.target.x = WORLD_WIDTH - halfW;
    }
    if (g->camera.target.y < halfH)
    {
        g->camera.target.y = halfH;
    }
    if (g->camera.target.y > WORLD_HEIGHT - halfH)
    {
        g->camera.target.y = WORLD_HEIGHT - halfH;
    }
}

void GameDraw(const Game* g)
{
    ClearBackground(RAYWHITE);
    BeginMode2D(g->camera);
    DrawRectangleLines(0, 0, WORLD_WIDTH, WORLD_HEIGHT, DARKGRAY);
    for (int i = 0; i < MAX_ENEMIES; i++)
        if (g->enemies[i].active)
            EnemyDraw(&g->enemies[i]); // Draw Enemies
    PlayerDraw(&g->player);            // Movement the player with camera

    // INIT GEMS AND PROJECTILE
    for (int i = 0; i < MAX_XP_GEMS; i++)
        if (g->xpGems[i].active)
            XpGemDraw(&g->xpGems[i]);

    for (int i = 0; i < MAX_PROJECTILES; i++)
        if (g->projectiles[i].active)
            ProjectileDraw(&g->projectiles[i]);
    EndMode2D();
    if(g->state == STATE_LEVELUP) {
        LevelUpDraw(&g->levelup);
    }
    DrawText(TextFormat("HP: %d Kills: %d", g->player.hp, g->kills), 10, 10, 20, BLACK);
}

void GameClose(Game* g) {}
