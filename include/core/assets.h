#ifndef VAMPIREC_ASSETS_H
#define VAMPIREC_ASSETS_H

#include "entities/enemy_types.h"
#include "entities/xp_gem.h"
#include "gameplay/upgrades.h"
#include "raylib.h"

typedef struct
{
  Texture2D hero;
  Texture2D enemies[NUM_ENEMY_TYPES];
  Texture2D knife;
  Texture2D gems[XP_GEM_TIERS];
  Texture2D hitSpark;
  Texture2D grass;
  Texture2D upgradeIcons[UPG_COUNT];
  Font font;
} Assets;

bool AssetsLoad(Assets* a);
void AssetsUnload(Assets* a);

#endif
