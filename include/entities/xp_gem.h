#ifndef VAMPIREC_XP_GEM_H
#define VAMPIREC_XP_GEM_H

#include "raylib.h"

#define MAX_XP_GEMS 500
#define XP_GEM_TIERS 3

typedef struct
{
  Vector2 pos;
  int value;
  bool active;
} XpGem;

void XpGemInit(XpGem* g, Vector2 pos, int value);
void XpGemUpdate(XpGem* g, Vector2 playerPos, float dt, float magnetRange);
int XpGemTier(int value);
void XpGemDraw(const XpGem* g, Texture2D sheet, float time);

#endif
