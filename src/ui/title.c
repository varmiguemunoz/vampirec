#include "ui/title.h"

#include "core/game.h"
#include "core/sprite.h"
#include "raylib.h"
#include "ui/ui.h"

static const SpriteAnim ANIM_HERO_IDLE = {0, 4, 6.0f};
static const SpriteAnim ANIM_ENEMY_MOVE = {0, 4, 8.0f};

void TitleUpdate(Game* g)
{
  if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
  {
    GameReset(g);
    g->state = STATE_PLAYING;
  }
  if (IsKeyPressed(KEY_ESCAPE))
    g->quit = true;
}

void TitleDraw(const Game* g)
{
  Font f = g->assets.font;
  float cx = g->screenWidth / 2.0f;
  float t = (float)GetTime();

  UiTextCentered(f, "VAMPIREC", cx, 40, UI_FONT_LARGE, UI_RED);
  UiTextCentered(f, "Survive the night", cx, 118, UI_FONT_SMALL, UI_MUTED);

  Rectangle bat = SpriteFrame(16, ANIM_ENEMY_MOVE, t, true, false);
  Rectangle hero = SpriteFrame(16, ANIM_HERO_IDLE, t, true, false);
  Rectangle skeleton = SpriteFrame(16, ANIM_ENEMY_MOVE, t + 0.3f, true, true);
  SpriteDraw(g->assets.enemies[ENEMY_BAT], bat, (Vector2){cx - 130, 225}, 4.0f, 0.0f, WHITE);
  SpriteDraw(g->assets.hero, hero, (Vector2){cx, 215}, 6.0f, 0.0f, WHITE);
  SpriteDraw(g->assets.enemies[ENEMY_SKELETON], skeleton, (Vector2){cx + 130, 225}, 4.0f, 0.0f,
             WHITE);

  if ((int)(t * 2.0f) % 2 == 0)
    UiTextCentered(f, "Press ENTER to start", cx, 290, UI_FONT_MEDIUM, UI_TEXT);
  UiTextCentered(f, "WASD move   P pause   ESC quit", cx, 370, UI_FONT_SMALL, UI_MUTED);
}
