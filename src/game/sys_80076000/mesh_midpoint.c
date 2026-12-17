#include "shared/bt_player.h"

#include "game/world_data.h"

void meshMidpoint(const PlayerPoint *a, const PlayerPoint *b, PlayerPoint *middle) {
    middle->x = (a->x + b->x) / D_800744B4;
    middle->z = (a->z + b->z) / D_800744B4;
}
