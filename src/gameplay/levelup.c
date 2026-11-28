#include "gameplay/levelup.h"

#include "core/game.h"
#include "gameplay/upgrades.h"
#include "raylib.h"
#include "ui/ui.h"

#define CARD_W 420
#define CARD_H 76
#define CARD_GAP 14
#define CARD_TOP 120
#define ICON_SCALE 3.0f

static const Upgrade UPGRADE_POOL[UPG_COUNT] = {
    {UPG_DAMAGE, "Damage +", "+10 damage"},
    {UPG_FIRE_RATE, "Fire Rate +", "Faster shooting"},
    {UPG_MOVE_SPEED, "Move Speed +", "+30 speed"},
    {UPG_MAX_HP, "Max HP +", "+20 HP (heal)"},
    {UPG_PROJ_SPEED, "Proj Speed +", "Faster projectiles"},
};

void LevelUpTrigger(LevelUpState* lu, Game* g)
{
  lu->selected = 0;
  lu->count = 0;

  bool used[UPG_COUNT] = {false};
  while (lu->count < MAX_UPGRADE_CHOICES)
  {
    int idx = GetRandomValue(0, UPG_COUNT - 1);
    if (used[idx])
      continue;
    used[idx] = true;
    lu->choices[lu->count] = UPGRADE_POOL[idx];
    lu->count++;
  }
  g->state = STATE_LEVELUP;
}

void LevelUpUpdate(LevelUpState* lu, Game* g)
{
  if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
    lu->selected = (lu->selected - 1 + lu->count) % lu->count;
  if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
    lu->selected = (lu->selected + 1) % lu->count;
  if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
  {
    ApplyUpgrade(lu->choices[lu->selected].type, g);

    g->player.level++;
    g->player.xp -= g->player.xpToNext;
    g->player.xpToNext = 10 + g->player.level * 5;
    g->state = STATE_PLAYING;
  }
}

void LevelUpDraw(const Game* g)
{
  const LevelUpState* lu = &g->levelup;
  Font f = g->assets.font;
  float cx = g->screenWidth / 2.0f;
  int x = (int)cx - CARD_W / 2;

  UiDimScreen(g->screenWidth, g->screenHeight, 170);
  UiTextCentered(f, "LEVEL UP", cx, 46, UI_FONT_MEDIUM, UI_GOLD);

  for (int i = 0; i < lu->count; i++)
  {
    bool active = i == lu->selected;
    int y = CARD_TOP + i * (CARD_H + CARD_GAP);
    DrawRectangle(x, y, CARD_W, CARD_H, active ? UI_PANEL_ACTIVE : UI_PANEL);
    if (active)
      DrawRectangleLinesEx((Rectangle){(float)x, (float)y, CARD_W, CARD_H}, 2.0f, UI_GOLD);

    Texture2D icon = g->assets.upgradeIcons[lu->choices[i].type];
    DrawTextureEx(icon, (Vector2){(float)x + 14, (float)y + 14}, 0.0f, ICON_SCALE, WHITE);
    UiText(f, lu->choices[i].name, x + 80, y + 8, UI_FONT_SMALL, active ? UI_GOLD : UI_TEXT);
    UiText(f, lu->choices[i].desc, x + 80, y + 38, UI_FONT_SMALL, UI_MUTED);
  }

  UiTextCentered(f, "W/S choose   ENTER confirm", cx, 404, UI_FONT_SMALL, UI_MUTED);
}
