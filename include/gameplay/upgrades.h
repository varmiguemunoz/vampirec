#ifndef VAMPIREC_UPGRADES_H
#define VAMPIREC_UPGRADES_H

typedef enum {
    UPG_DAMAGE,
    UPG_FIRE_RATE,
    UPG_MOVE_SPEED,
    UPG_MAX_HP,
    UPG_PROJ_SPEED,
    UPG_COUNT
} UpgradeType;

typedef struct {
    UpgradeType type;
    const char *name;
    const char *desc;
} Upgrade;

void ApplyUpgrade(UpgradeType type, void *game);

#endif
