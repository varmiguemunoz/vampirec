#include "entities/player.h"

#include "core/sprite.h"
#include "raymath.h"

#define PLAYER_CELL 16
#define PLAYER_SCALE 3.0f
#define PLAYER_HIT_TIME 0.2f

static const SpriteAnim ANIM_IDLE = {0, 4, 6.0f};
static const SpriteAnim ANIM_WALK = {1, 4, 10.0f};
static const SpriteAnim ANIM_HIT = {2, 2, 12.0f};
static const SpriteAnim ANIM_DEATH = {3, 6, 12.0f};

void PlayerInit(Player* p, float x, float y)
{
  *p = (Player){0};
  p->pos = (Vector2){x, y};
  p->speed = 240.0f;
  p->hp = 100;
  p->maxHp = 100;
  p->level = 1;
  p->xpToNext = 10;
}

void PlayerUpdate(Player* p, float dt, int worldW, int worldH)
{
  p->animTime += dt;
  if (p->iFrames > 0.0f)
    p->iFrames -= dt;

  Vector2 dir = {0};
  if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
    dir.y -= 1.0f;
  if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
    dir.y += 1.0f;
  if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
    dir.x -= 1.0f;
  if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
    dir.x += 1.0f;

  bool moving = dir.x != 0.0f || dir.y != 0.0f;
  if (moving != p->moving)
    p->animTime = 0.0f;
  p->moving = moving;
  if (dir.x != 0.0f)
    p->facingLeft = dir.x < 0.0f;

  // Normalized so diagonal movement is not faster.
  p->pos = Vector2Add(p->pos, Vector2Scale(Vector2Normalize(dir), p->speed * dt));
  p->pos.x = Clamp(p->pos.x, PLAYER_RADIUS, worldW - PLAYER_RADIUS);
  p->pos.y = Clamp(p->pos.y, PLAYER_RADIUS, worldH - PLAYER_RADIUS);
}

void PlayerDraw(const Player* p, Texture2D sheet)
{
  float hitElapsed = PLAYER_IFRAMES - p->iFrames;
  Color tint = WHITE;
  Rectangle src;

  if (p->hp <= 0)
    src = SpriteFrame(PLAYER_CELL, ANIM_DEATH, p->animTime, false, p->facingLeft);
  else if (p->iFrames > 0.0f && hitElapsed < PLAYER_HIT_TIME)
    src = SpriteFrame(PLAYER_CELL, ANIM_HIT, hitElapsed, false, p->facingLeft);
  else
  {
    SpriteAnim anim = p->moving ? ANIM_WALK : ANIM_IDLE;
    src = SpriteFrame(PLAYER_CELL, anim, p->animTime, true, p->facingLeft);
    if (p->iFrames > 0.0f && (int)(p->iFrames * 12.0f) % 2 == 0)
      tint = Fade(WHITE, 0.35f);
  }

  SpriteDraw(sheet, src, p->pos, PLAYER_SCALE, 0.0f, tint);
}
