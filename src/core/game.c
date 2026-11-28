#include "core/game.h"

#include "systems/collision.h"
#include "systems/xp.h"
#include "systems/wave.h"
#include "systems/wave.h"

// Entities
#include "entities/player.h"
#include "entities/projectile.h"
#include "entities/weapon.h"
#include "entities/xp_gem.h"

// UI
#include "ui/hud.h"
#include "ui/title.h"
#include "ui/gameover.h"

void GameReset(Game* g)
{
    PlayerInit(&g->player, g->screenWidth / 2.0f, g->screenHeight / 2.0f);
    g->player.level = 1;
    g->player.xp = 0;
    g->player.xpToNext = 10;

    for (int i = 0; i < MAX_ENEMIES; i++)
        g->enemies[i].active = false;
    for (int i = 0; i < MAX_PROJECTILES; i++)
        g->projectiles[i].active = false;
    for (int i = 0; i < MAX_XP_GEMS; i++)
        g->xpGems[i].active = false;

    g->spawnTimer = 0.0f;
    g->spawnInterval = 1.0f;
    g->iFrameTimer = 0.0f;
    g->kills = 0;
    g->gameTime = 0.0f;
    g->bossTimer = 0.0f;

    WeaponInit(&g->weapon);

    g->camera.target = (Vector2){ g->player.pos.x + 20.0f, g->player.pos.y + 20.0f };
    g->camera.offset = (Vector2){ g->screenWidth / 2.0f, g->screenHeight / 2.0f };
    g->camera.zoom = 1.0f;
    g->camera.rotation = 0.0f;

    g->levelup.selected = 0;
    g->levelup.count = 0;

    g->state = STATE_PLAYING;
}

void GameInit(Game* g, int w, int h)
{
    g->screenWidth = w;
    g->screenHeight = h;
    GameReset(g);
    g->state = STATE_TITLE;
}

void GameUpdate(Game* g, float dt)
{
    switch (g->state)
    {
        case STATE_TITLE:
            TitleUpdate(g);
            return;
        case STATE_GAME_OVER:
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

    if (IsKeyPressed(KEY_P))
    {
        g->state = STATE_PAUSED;
        return;
    }

    PlayerUpdate(&g->player, dt, g->screenWidth, g->screenHeight);
    WaveUpdate(g, dt);

    for (int i = 0; i < MAX_ENEMIES; i++)
        if (g->enemies[i].active)
            EnemyUpdate(&g->enemies[i], (Vector2){ g->player.pos.x + 20.0f, g->player.pos.y + 20.0f }, dt);

    WeaponUpdate(&g->weapon, g->projectiles, g->player.pos, g->enemies, dt);

    for (int i = 0; i < MAX_PROJECTILES; i++)
        if (g->projectiles[i].active)
            ProjectileUpdate(&g->projectiles[i], dt);

    ProjectileEnemyCollision(g);
    XpGemsUpdate(g, dt);

    if (g->player.xp >= g->player.xpToNext)
        LevelUpTrigger(&g->levelup, g);

    EnemySeparation(g->enemies);
    CollisionUpdate(g, dt);

    if (g->player.hp <= 0)
    {
        g->player.hp = 0;
        g->state = STATE_GAME_OVER;
    }

    // CAMERA
    float halfW = g->screenWidth / 2.0f;
    float halfH = g->screenHeight / 2.0f;

    g->camera.target.x = g->player.pos.x + 20.0f;
    g->camera.target.y = g->player.pos.y + 20.0f;

    if (g->camera.target.x < halfW)
        g->camera.target.x = halfW;
    if (g->camera.target.x > WORLD_WIDTH - halfW)
        g->camera.target.x = WORLD_WIDTH - halfW;
    if (g->camera.target.y < halfH)
        g->camera.target.y = halfH;
    if (g->camera.target.y > WORLD_HEIGHT - halfH)
        g->camera.target.y = WORLD_HEIGHT - halfH;
}

void GameDraw(const Game* g)
{
    ClearBackground(RAYWHITE);

    if (g->state == STATE_TITLE)
    {
        TitleDraw();
        return;
    }

    BeginMode2D(g->camera);
    DrawRectangleLines(0, 0, WORLD_WIDTH, WORLD_HEIGHT, DARKGRAY);
    for (int i = 0; i < MAX_ENEMIES; i++)
        if (g->enemies[i].active)
            EnemyDraw(&g->enemies[i]);
    PlayerDraw(&g->player);

    for (int i = 0; i < MAX_XP_GEMS; i++)
        if (g->xpGems[i].active)
            XpGemDraw(&g->xpGems[i]);

    for (int i = 0; i < MAX_PROJECTILES; i++)
        if (g->projectiles[i].active)
            ProjectileDraw(&g->projectiles[i]);
    EndMode2D();

    HudDraw(g);

    if (g->state == STATE_PAUSED)
    {
        DrawRectangle(0, 0, 800, 450, (Color){ 0, 0, 0, 150 });
        DrawText("PAUSED", 320, 190, 40, WHITE);
        DrawText("P or ESC to resume", 250, 240, 20, LIGHTGRAY);
    }
    if (g->state == STATE_LEVELUP)
        LevelUpDraw(&g->levelup);
    if (g->state == STATE_GAME_OVER)
        GameOverDraw(g);
}

void GameClose(Game* g) {}
