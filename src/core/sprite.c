#include "core/sprite.h"

#include <math.h>

Rectangle SpriteFrame(int cell, SpriteAnim anim, float time, bool loop, bool flipX)
{
  int frame = (int)(time * anim.fps);
  if (loop)
    frame %= anim.frames;
  else if (frame >= anim.frames)
    frame = anim.frames - 1;

  float size = (float)cell;
  return (Rectangle){frame * size, anim.row * size, flipX ? -size : size, size};
}

bool SpriteAnimDone(SpriteAnim anim, float time)
{
  return time * anim.fps >= (float)anim.frames;
}

void SpriteDraw(Texture2D sheet, Rectangle src, Vector2 center, float scale, float rotation,
                Color tint)
{
  float w = fabsf(src.width) * scale;
  float h = fabsf(src.height) * scale;
  // Rounding keeps sprites on the pixel grid so they stay crisp.
  Rectangle dest = {roundf(center.x), roundf(center.y), w, h};
  DrawTexturePro(sheet, src, dest, (Vector2){w / 2.0f, h / 2.0f}, rotation, tint);
}
