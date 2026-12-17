#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

typedef struct DepthSample {
    s32 depth;
    s32 owner;
} DepthSample;

extern DepthSample D_802D5BC0[][3][100];

void func_800949D8(s32 left, s32 z0, s32 right, s32 z1, s32 rows, s32 owner, s32 view) {
    s32 owners[3];
    s32 i, x, depth, covered = 1;
    DepthSample *sample;

    for (i = 0; i < rows; i++) {
        sample = &D_802D5BC0[view][i][left];
        if (z0 < sample->depth) {
            sample->depth = z0;
            sample->owner = owner;
            covered = 0;
        }
        owners[i] = sample->owner;
    }
    if (left == right) {
        return;
    }
    for (i = 0; i < rows; i++) {
        sample = &D_802D5BC0[view][i][right];
        if (z1 < sample->depth) {
            sample->depth = z1;
            sample->owner = owner;
            covered = 0;
        }
        if (sample->owner != owners[i]) {
            covered = 0;
        }
    }
    if (covered) {
        return;
    }
    for (x = left + 1; x < right; x++) {
        depth = z0 + (x - left) * (z1 - z0) / (right - left);
        for (i = 0; i < rows; i++) {
            sample = &D_802D5BC0[view][i][x];
            if (depth < sample->depth) {
                sample->depth = depth;
                sample->owner = owner;
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800949D8);
#endif
