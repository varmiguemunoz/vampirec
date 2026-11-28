#include "systems/xp.h"

#include "core/game.h"
#include "entities/xp_gem.h"
#include "raymath.h"

#define XP_MAGNET_RANGE 150.0f

void XpGemsUpdate(Game* g, float dt)
{
  for (int i = 0; i < MAX_XP_GEMS; i++)
  {
    XpGem* gem = &g->xpGems[i];
    if (!gem->active)
      continue;
    XpGemUpdate(gem, g->player.pos, dt, XP_MAGNET_RANGE);
    if (Vector2Distance(g->player.pos, gem->pos) < PLAYER_RADIUS)
    {
      g->player.xp += gem->value;
      gem->active = false;
    }
  }
}
