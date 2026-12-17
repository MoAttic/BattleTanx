#ifndef GAME_DEPTH_SAMPLES_H
#define GAME_DEPTH_SAMPLES_H

#include <ultra64.h>

typedef struct DepthSample {
    s32 depth;
    s32 owner;
} DepthSample;

extern DepthSample D_802D5BC0[][3][100];

#endif
