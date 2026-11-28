#include "entities/xp_gem.h"

#include "core/sprite.h"

#include <math.h>

static const SpriteAnim ANIM_GEM = {0, 4, 6.0f};

void XpGemInit(XpGem* g, Vector2 pos, int value)
{
  g->pos = pos;
  g->value = value;
  g->active = true;
}

void XpGemUpdate(XpGem* g, Vector2 playerPos, float dt, float magnetRange)
{
  if (!g->active)
    return;

  float dx = playerPos.x - g->pos.x;
  float dy = playerPos.y - g->pos.y;
  float dist = sqrtf(dx * dx + dy * dy);
  if (dist < magnetRange && dist > 0.0f)
  {
    float speed = 300.0f;
    g->pos.x += (dx / dist) * speed * dt;
    g->pos.y += (dy / dist) * speed * dt;
  }
}

int XpGemTier(int value)
{
  if (value < 20)
    return 0;
  if (value < 50)
    return 1;
  return 2;
}

void XpGemDraw(const XpGem* g, Texture2D sheet, float time)
{
  if (!g->active)
    return;
  // Position-based offset desyncs the sparkle between gems.
  Rectangle src = SpriteFrame(16, ANIM_GEM, time + g->pos.x * 0.013f, true, false);
  SpriteDraw(sheet, src, g->pos, 2.0f, 0.0f, WHITE);
}
