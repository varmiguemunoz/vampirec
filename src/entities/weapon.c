#include "entities/weapon.h"
#include "entities/enemy.h"
#include "entities/projectile.h"
#include <math.h>

void WeaponInit(Weapon *w){
    w->cooldown = 0.1f;
    w->timer = 0.0f;
    w->damage = 70;
    w->projectileSpeed = 400.0f;
    w->projectileLifetime = 2.0f;
}

void WeaponUpdate(Weapon *w, Projectile projectiles[], Vector2 playerPos, Enemy enemies[], float dt) {

    w->timer += dt;
    if(w->timer < w->cooldown) return;
    w->timer = 0.0F;

// find the enemy more closer to the player
    int nearestIndex = -1;
    float nearestDistSq = INFINITY;

    for(int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) continue;
        float dx = enemies[i].pos.x - playerPos.x;
        float dy = enemies[i].pos.y - playerPos.y;
        float distSq = dx*dx + dy*dy;
        if (distSq < nearestDistSq) {
            nearestDistSq = distSq;
            nearestIndex = i;
        }
    }

    if(nearestIndex == -1) return;

    // Shoot to the enemies
    float dx = enemies[nearestIndex].pos.x - playerPos.x
    float dy = enemies[nearestIndex].pos.y - playerPos.y
    float distSq = sqrt(dx*dx + dy*dy);
    if(distSq <=0.0f) return;
    float dirX = dx / dist;
    float dirY = dy / dist;

    // looking for a free slot
    int slot = -1;
    for(int i = 0; i < MAX_PROJECTILES; i++) {
        if(!projectiles[i].active) {slot = 1; break}
    }

    if(slot == -1) return;

    float vel = (Vector2) {dirX * w->projectileSpeed, dirY * w->projectileSpeed}
    Vector2 playerCenter = { playerPos.x + 20.0f, playerPos.y + 20.0f };
    ProjectileInit(&projectiles[slot], playerCenter, vel, w->damage, w->projectileLifetime)
}
