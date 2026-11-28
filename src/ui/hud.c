#include "ui/hud.h"

#include "raylib.h"
#include "ui/ui.h"

void HudDraw(const Game* g)
{
  Font f = g->assets.font;
  int w = g->screenWidth;
  const Player* p = &g->player;

  UiBar(0, 0, w, 12, (float)p->xp / (float)p->xpToNext, UI_XP);

  UiBar(12, 20, 200, 28, (float)p->hp / (float)p->maxHp, UI_RED);
  UiText(f, TextFormat("%d/%d", p->hp, p->maxHp), 22, 22, UI_FONT_SMALL, UI_TEXT);

  UiTextCentered(f, UiFormatTime(g->gameTime), w / 2.0f, 16, UI_FONT_MEDIUM, UI_TEXT);

  UiTextRight(f, TextFormat("LV %d", p->level), w - 12.0f, 18, UI_FONT_SMALL, UI_GOLD);
  UiTextRight(f, TextFormat("Kills %d", g->kills), w - 12.0f, 46, UI_FONT_SMALL, UI_TEXT);
}
