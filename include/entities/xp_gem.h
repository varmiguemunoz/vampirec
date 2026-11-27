#ifndef VAMPIREC_XP_GEM_H
#define VAMPIREC_XP_GEM_H

#include "raylib.h"

#define MAX_XP_GEMS 500

typedef struct
{
    Vector2 pos;
    int value;
    bool active;
} XpGem;

void XpGemInit(XpGem* g, Vector2 pos, int value);
void XpGemUpdate(XpGem* g, Vector2 playerPos, float dt, float magnetRange);
void XpGemDraw(const XpGem* g);

#endif
