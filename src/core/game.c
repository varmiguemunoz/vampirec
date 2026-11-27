#include "core/game.h"
#include "entities/player.h"

void GameInit(Game *g, int w, int h) {
    g->screenWidth = w;
    g->screenHeight = h;
    g->state = STATE_PLAYING;

    PlayerInit(&g->player, w / 2.0f, h / 2.0f);
}

void GameUpdate(Game *g, float dt) {
    if(g->state == STATE_PLAYING) {
        PlayerUpdate(&g->player, dt, g->screenWidth, g->screenHeight);
    }
}

void GameDraw(const Game *g) {
    ClearBackground(WHITE);
    PlayerDraw(&g->player);
}

void GameClose(Game *g) {
    CloseWindow();
}
