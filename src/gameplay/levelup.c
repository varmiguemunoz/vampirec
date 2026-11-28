#include "gameplay/levelup.h"
#include "core/game.h"
#include "gameplay/upgrades.h"
#include "raylib.h"

static const Upgrade UPGRADE_POOL[UPG_COUNT] = {
    { UPG_DAMAGE,       "Damage +",       "+10 damage" },
    { UPG_FIRE_RATE,    "Fire Rate +",    "Faster shooting" },
    { UPG_MOVE_SPEED,   "Move Speed +",   "+30 speed" },
    { UPG_MAX_HP,       "Max HP +",      "+20 HP (heal)" },
    { UPG_PROJ_SPEED,   "Proj Speed +",  "Faster projectiles" },
};

void LevelUpTrigger(LevelUpState *lu, Game *g){
    lu->selected = 0;
    lu->count=0;

    bool used[UPG_COUNT] = {false};
    while(lu->count < MAX_UPGRADE_CHOICES) {
        int idx = GetRandomValue(0, UPG_COUNT -1);
        if(used[idx]) continue;
        lu->choices[lu->count] = UPGRADE_POOL[idx];
        lu->count++;
    }
    g->state = STATE_LEVELUP;
}

void LevelUpUpdate(LevelUpState *lu, Game *g){
    if(IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)){
        lu->selected = (lu->selected - 1 + lu->count) % lu->count;
    }
    if(IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)){
        lu->selected = (lu->selected + 1) % lu->count;
    }
    if(IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)){
            ApplyUpgrade(lu->choices[lu->selected].type, g);

            g->player.level++;
            g->player.xp -= g->player.xpToNext;
            g->player.xpToNext = 10 + g->player.level * 5;
            g->state = STATE_PLAYING;
    }
}

void LevelUpDraw(const LevelUpState *lu) {
    int cx = 400, cy = 250;
    DrawText("LEVEL UP! Choose an upgrade:", cx - 150, cy - 80, 20, BLACK);
    for (int i = 0; i < lu->count; i++){
        Color c = (i == lu->selected) ? RED : DARKGRAY;
        DrawText(lu->choices[i].name, cx -100, cy - 30 + i*40, 20, c);
        DrawText(lu->choices[i].desc, cx -100, cy - 10 + i*40, 14, GRAY);
    }
    DrawText("W/S to navigate, enter to confirm", cx -150, cy - 120, 16, GRAY);
}
