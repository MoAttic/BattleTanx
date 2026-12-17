#include <ultra64.h>

void matrixPackFixed(f32 values[4][4], s32 *packed) {
    s32 i, j, first, second;
    s32 *integer = packed;
    s32 *fraction = packed + 8;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            first = values[i][j * 2] * 65536.0f;
            second = values[i][j * 2 + 1] * 65536.0f;
            *integer++ = (first & 0xFFFF0000) | ((second >> 16) & 0xFFFF);
            *fraction++ = ((first << 16) & 0xFFFF0000) | (second & 0xFFFF);
        }
    }
}
