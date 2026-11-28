#include "ui/gameover.h"

#include "core/game.h"
#include "raylib.h"
#include "ui/ui.h"

void GameOverUpdate(Game* g)
{
  if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_R))
  {
    GameReset(g);
    g->state = STATE_PLAYING;
  }
  if (IsKeyPressed(KEY_ESCAPE))
    g->state = STATE_TITLE;
}

void GameOverDraw(const Game* g)
{
  Font f = g->assets.font;
  float cx = g->screenWidth / 2.0f;

  UiDimScreen(g->screenWidth, g->screenHeight, 170);
  UiTextCentered(f, "GAME OVER", cx, 60, UI_FONT_LARGE, UI_RED);
  UiTextCentered(f, TextFormat("Time  %s", UiFormatTime(g->gameTime)), cx, 160, UI_FONT_MEDIUM,
                 UI_TEXT);
  UiTextCentered(f, TextFormat("Level %d", g->player.level), cx, 205, UI_FONT_MEDIUM, UI_TEXT);
  UiTextCentered(f, TextFormat("Kills %d", g->kills), cx, 250, UI_FONT_MEDIUM, UI_TEXT);
  UiTextCentered(f, "ENTER restart   ESC title", cx, 345, UI_FONT_SMALL, UI_MUTED);
}
