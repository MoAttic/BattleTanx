#ifndef GAME_VIEW_INPUT_H
#define GAME_VIEW_INPUT_H

#include <ultra64.h>

typedef struct DepthSample {
    s32 depth;
    s32 owner;
} DepthSample;

extern DepthSample D_802D5BC0[][3][100];
typedef struct MenuRepeat {
    u32 up, left, right, down;
    s8 x, y;
    u8 reserved[2];
} MenuRepeat;

extern MenuRepeat D_auto_80125E60[];
extern u32 D_80125EB0;

#endif
