#ifndef GAME_BILLBOARD_H
#define GAME_BILLBOARD_H

#include <ultra64.h>

typedef struct BillboardItem {
    s32 commands;
    f32 position[3];
    f32 scaleX;
    f32 scaleY;
    u16 angle;
    struct BillboardItem *next;
} BillboardItem;

typedef struct BillboardGroup {
    u32 key;
    BillboardItem *perPlayer[4];
    struct BillboardGroup *next;
} BillboardGroup;

extern BillboardItem D_auto_801C0BC0[256];
extern BillboardGroup D_auto_801C2BC0[32];
extern BillboardGroup *D_auto_801C2EC0[][32];

#endif
