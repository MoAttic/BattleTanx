#ifndef GAME_HORIZONTAL_LENGTH_H
#define GAME_HORIZONTAL_LENGTH_H

#include <ultra64.h>

static inline f32 approxHorizontalLength(f32 *v, const f32 *aScale, const f32 *aDivisor,
                                         const f32 *bScale, const f32 *bDivisor) {
    f32 a = v[1];
    f32 b;
    if (!(a > 0.0f)) {
        a = -a;
    }
    b = v[0];
    if (!(b > 0.0f)) {
        b = -b;
    }
    if (b < a) {
        return a + (b * *aScale) / *aDivisor;
    }
    return b + (a * *bScale) / *bDivisor;
}

#endif
