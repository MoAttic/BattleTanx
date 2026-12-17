#include "shared/bt_player.h"

extern const f32 D_800744B4;

void meshMidpoint(const PlayerPoint *a, const PlayerPoint *b, PlayerPoint *middle) {
    middle->x = (a->x + b->x) / D_800744B4;
    middle->z = (a->z + b->z) / D_800744B4;
}
