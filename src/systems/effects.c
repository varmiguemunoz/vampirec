#include "systems/effects.h"

void EffectSpawn(Effect effects[], Texture2D sheet, int cell, SpriteAnim anim, Vector2 pos,
                 float scale, bool flipX)
{
  for (int i = 0; i < MAX_EFFECTS; i++)
  {
    if (effects[i].active)
      continue;
    effects[i] = (Effect){sheet, cell, anim, pos, scale, 0.0f, flipX, true};
    return;
  }
}

void EffectsUpdate(Effect effects[], float dt)
{
  for (int i = 0; i < MAX_EFFECTS; i++)
  {
    if (!effects[i].active)
      continue;
    effects[i].time += dt;
    if (SpriteAnimDone(effects[i].anim, effects[i].time))
      effects[i].active = false;
  }
}

void EffectsDraw(const Effect effects[])
{
  for (int i = 0; i < MAX_EFFECTS; i++)
  {
    const Effect* fx = &effects[i];
    if (!fx->active)
      continue;
    Rectangle src = SpriteFrame(fx->cell, fx->anim, fx->time, false, fx->flipX);
    SpriteDraw(fx->sheet, src, fx->pos, fx->scale, 0.0f, WHITE);
  }
}
