#include "core/assets.h"

#include <stddef.h>

// raylib sizes fonts by ascent+descent: 14px puts Departure Mono exactly on its pixel grid.
#define FONT_BASE_SIZE 14

static const char* GEM_PATHS[XP_GEM_TIERS] = {
    "assets/pickups/pickup_xp_blue.png",
    "assets/pickups/pickup_xp_green.png",
    "assets/pickups/pickup_xp_red.png",
};

static const char* UPGRADE_ICON_PATHS[UPG_COUNT] = {
    [UPG_DAMAGE] = "assets/weapons/icons/icon_might.png",
    [UPG_FIRE_RATE] = "assets/weapons/icons/icon_cooldown.png",
    [UPG_MOVE_SPEED] = "assets/weapons/icons/icon_move_speed.png",
    [UPG_MAX_HP] = "assets/weapons/icons/icon_max_hp.png",
    [UPG_PROJ_SPEED] = "assets/weapons/icons/icon_knife.png",
};

static bool LoadPixelTexture(Texture2D* tex, const char* path)
{
  *tex = LoadTexture(path);
  if (tex->id == 0)
    return false;
  SetTextureFilter(*tex, TEXTURE_FILTER_POINT);
  return true;
}

bool AssetsLoad(Assets* a)
{
  bool ok = LoadPixelTexture(&a->hero, "assets/heroes/hero_knight.png");
  ok = LoadPixelTexture(&a->knife, "assets/weapons/projectiles/proj_knife.png") && ok;
  ok = LoadPixelTexture(&a->hitSpark, "assets/effects/fx_hit_spark.png") && ok;
  ok = LoadPixelTexture(&a->grass, "assets/tiles/tiles_grass_16px.png") && ok;

  for (int i = 0; i < NUM_ENEMY_TYPES; i++)
    ok = LoadPixelTexture(&a->enemies[i], ENEMY_TYPES[i].sprite) && ok;
  for (int i = 0; i < XP_GEM_TIERS; i++)
    ok = LoadPixelTexture(&a->gems[i], GEM_PATHS[i]) && ok;
  for (int i = 0; i < UPG_COUNT; i++)
    ok = LoadPixelTexture(&a->upgradeIcons[i], UPGRADE_ICON_PATHS[i]) && ok;

  a->font = LoadFontEx("assets/fonts/DepartureMono-Regular.ttf", FONT_BASE_SIZE, NULL, 0);
  if (a->font.texture.id == 0)
    ok = false;
  else
    SetTextureFilter(a->font.texture, TEXTURE_FILTER_POINT);

  return ok;
}

void AssetsUnload(Assets* a)
{
  UnloadTexture(a->hero);
  UnloadTexture(a->knife);
  UnloadTexture(a->hitSpark);
  UnloadTexture(a->grass);
  for (int i = 0; i < NUM_ENEMY_TYPES; i++)
    UnloadTexture(a->enemies[i]);
  for (int i = 0; i < XP_GEM_TIERS; i++)
    UnloadTexture(a->gems[i]);
  for (int i = 0; i < UPG_COUNT; i++)
    UnloadTexture(a->upgradeIcons[i]);
  UnloadFont(a->font);
}
