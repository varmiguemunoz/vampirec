#include "core/game.h"
#include "entities/player.h"

void GameInit(Game *g, int w, int h) {
    g->screenWidth = w;
    g->screenHeight = h;
    g->state = STATE_PLAYING;

    PlayerInit(&g->player, w / 2.0f, h / 2.0f);

    g->camera.target = (Vector2) {g -> player.pos.x + 20, g->player.pos.y + 20};
    g->camera.offset = (Vector2) {w / 2.0f, h / 2.0f};
    g->camera.zoom = 1.0f;
    g->camera.rotation = 0.0f;
}

void GameUpdate(Game *g, float dt) {
    if(g->state == STATE_PLAYING) {
        PlayerUpdate(&g->player, dt, g->screenWidth, g->screenHeight);

        float halfW = g->screenWidth / 2.0f;
        float halfH = g->screenHeight / 2.0f;

        g->camera.target.x = g->player.pos.x + 20.0f;
        g->camera.target.y = g->player.pos.y + 20.0f;

        if(g->camera.target.x< halfW){
            g->camera.target.x = halfW;
        }
        if(g->camera.target.x > WORLD_WIDTH - halfW) {
            g->camera.target.x = WORLD_WIDTH - halfW;
        }
        if(g->camera.target.y < halfH){
            g->camera.target.y = halfH;
        }
        if(g->camera.target.y > WORLD_HEIGHT - halfH) {
            g->camera.target.y = WORLD_HEIGHT - halfH;
        }
    }
}

void GameDraw(const Game *g) {
    ClearBackground(RAYWHITE);
    BeginMode2D(g->camera);
        DrawRectangleLines(0, 0, WORLD_WIDTH, WORLD_HEIGHT, DARKGRAY);
        PlayerDraw(&g->player); //Finaly! screen movement with the player camera!
        DrawText(TextFormat("pos: %.0f, %.0f", g->player.pos.x, g->player.pos.y), 40, 10, 20, BLACK);
    EndMode2D();
}

void GameClose(Game *g) {}
