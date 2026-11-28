#include "entities/enemy_types.h"

const EnemyType ENEMY_TYPES[NUM_ENEMY_TYPES] = {
    {150.0f, 10, 10.0f, 40.0f}, /*fragile */
    {80.0f, 20, 12.0f, 40.0f},  /* normal */
    {40.0f, 60, 18.0f, 20.0f},  /* slow */
};
