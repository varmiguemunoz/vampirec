#ifndef VAMPIREC_LEVELUP_H
#define VAMPIREC_LEVELUP_H

#include "gameplay/upgrades.h"

typedef struct Game Game;

#define MAX_UPGRADE_CHOICES 3

typedef struct {
    Upgrade choices[MAX_UPGRADE_CHOICES];
    int selected;
    int count;
} LevelUpState;

void LevelUpTrigger(LevelUpState *lu, Game *g);
void LevelUpUpdate(LevelUpState *lu, Game *g);
void LevelUpDraw(const LevelUpState *lu);

#endif
