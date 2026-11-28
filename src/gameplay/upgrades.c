#include "gameplay/upgrades.h"
#include "core/game.h"
#include "entities/player.h"
#include "entities/weapon.h"

void ApplyUpgrade(UpgradeType type, void *gPtr){
    Game *g = (Game *)gPtr;
    switch (type) {
        case UPG_DAMAGE:
            g->weapon.damage += 10;
            break;
        case UPG_FIRE_RATE:
            g->weapon.cooldown -= 0.01f;
            if(g->weapon.cooldown < 0.05f) g->weapon.cooldown = 0.05f;
            break;
        case UPG_MOVE_SPEED:
            g->player.speed += 30.0f;
            break;
        case UPG_MAX_HP:
            g->player.maxHp += 20;
            g->player.hp = g->player.maxHp;
            break;
        case UPG_PROJ_SPEED:
            g->weapon.projectileSpeed += 50.0f;
            break;
        default:
            break;
    }
}
