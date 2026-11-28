#include "ui/gameover.h"

#include "core/game.h"
#include "raylib.h"

void GameOverUpdate(Game* g)
{
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_R))
    {
        GameReset(g);
        g->state = STATE_PLAYING;
    }
    if (IsKeyPressed(KEY_ESCAPE))
    {
        g->state = STATE_TITLE;
    }
}

void GameOverDraw(const Game* g)
{
    DrawRectangle(0, 0, 800, 450, (Color){ 0, 0, 0, 160 });
    DrawText("GAME OVER", 250, 110, 50, RED);
    DrawText(TextFormat("Kills: %d", g->kills), 300, 190, 24, WHITE);
    DrawText(TextFormat("Level: %d", g->player.level), 300, 220, 24, WHITE);
    DrawText(TextFormat("Time: %.0f s", g->gameTime), 300, 250, 24, WHITE);
    DrawText("ENTER / R to restart", 250, 310, 20, LIGHTGRAY);
    DrawText("ESC for title", 300, 340, 20, LIGHTGRAY);
}
