#include "ui/hud.h"

#include "raylib.h"

void HudDraw(const Game* g)
{
    float hpRatio = (float)g->player.hp / (float)g->player.maxHp;
    if (hpRatio < 0.0f) hpRatio = 0.0f;
    if (hpRatio > 1.0f) hpRatio = 1.0f;

    DrawRectangle(10, 10, 200, 20, (Color){ 60, 60, 60, 255 });
    DrawRectangle(10, 10, (int)(200.0f * hpRatio), 20, RED);
    DrawText(TextFormat("HP %d/%d", g->player.hp, g->player.maxHp), 14, 12, 16, WHITE);

    float xpRatio = (float)g->player.xp / (float)g->player.xpToNext;
    if (xpRatio < 0.0f) xpRatio = 0.0f;
    if (xpRatio > 1.0f) xpRatio = 1.0f;

    DrawRectangle(10, 36, 200, 12, (Color){ 60, 60, 60, 255 });
    DrawRectangle(10, 36, (int)(200.0f * xpRatio), 12, GOLD);

    DrawText(TextFormat("Time: %.0f", g->gameTime), 620, 10, 20, BLACK);
    DrawText(TextFormat("Lv %d", g->player.level), 620, 34, 20, BLACK);
    DrawText(TextFormat("Kills: %d", g->kills), 620, 58, 20, BLACK);
}
