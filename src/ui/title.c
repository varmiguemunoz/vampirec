#include "ui/title.h"

#include "core/game.h"
#include "raylib.h"

void TitleUpdate(Game* g)
{
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
    {
        GameReset(g);
        g->state = STATE_PLAYING;
    }
}

void TitleDraw(void)
{
    DrawText("VampireC", 230, 120, 60, RED);
    DrawText("Survive the night", 250, 190, 24, DARKGRAY);
    DrawText("Press ENTER to start", 240, 260, 22, BLACK);
    DrawText("WASD / Arrows to move", 230, 310, 18, GRAY);
    DrawText("P to pause", 300, 335, 18, GRAY);
}
