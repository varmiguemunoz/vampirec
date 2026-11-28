#ifndef VAMPIREC_SPRITE_H
#define VAMPIREC_SPRITE_H

#include "raylib.h"

typedef struct
{
  int row;
  int frames;
  float fps;
} SpriteAnim;

Rectangle SpriteFrame(int cell, SpriteAnim anim, float time, bool loop, bool flipX);
bool SpriteAnimDone(SpriteAnim anim, float time);
void SpriteDraw(Texture2D sheet, Rectangle src, Vector2 center, float scale, float rotation,
                Color tint);

#endif
