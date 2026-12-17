#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
void matrixPackFixed(void *source, void *destination) {
    f32 *values = source;
    u32 *packed = destination;
    s32 i;
    u32 first;
    u32 second;

    for (i = 0; i < 8; i++) {
        first = (s32)(values[i * 2] * 65536.0f);
        second = (s32)(values[i * 2 + 1] * 65536.0f);
        packed[i] = (first & 0xFFFF0000) | (second >> 16);
        packed[i + 8] = (first << 16) | (second & 0xFFFF);
    }
}
#else
INCLUDE_ASM("span_1000", matrixPackFixed);
#endif
