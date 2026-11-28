#ifndef VAMPIREC_EFFECTS_H
#define VAMPIREC_EFFECTS_H

#include "core/sprite.h"
#include "raylib.h"

#define MAX_EFFECTS 256

// One-shot sprite animation that removes itself when it ends (hit sparks, death anims).
typedef struct
{
  Texture2D sheet;
  int cell;
  SpriteAnim anim;
  Vector2 pos;
  float scale;
  float time;
  bool flipX;
  bool active;
} Effect;

void EffectSpawn(Effect effects[], Texture2D sheet, int cell, SpriteAnim anim, Vector2 pos,
                 float scale, bool flipX);
void EffectsUpdate(Effect effects[], float dt);
void EffectsDraw(const Effect effects[]);

#endif
