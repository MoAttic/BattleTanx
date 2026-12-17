#include "include_asm.h"

INCLUDE_ASM("span_1000", func_8011ED84);
INCLUDE_ASM("span_1000", func_8011EF54);
#ifdef NON_MATCHING
#include <ultra64.h>

f32 audioAdvanceVolume(f32 volume, s32 samples, s16 integer, u16 fraction) {
    f32 factor;
    f32 gain = 1.0f;
    int i;

    samples >>= 3;
    if (!samples) {
        return volume;
    }
    factor = ((f32)integer * 65536.0f + fraction) / 65536.0f;
    for (i = 0; i < 32; i++) {
        if (samples & 1) {
            gain *= factor;
        }
        samples >>= 1;
        if (!samples) {
            break;
        }
        factor *= factor;
    }
    return volume * gain;
}
#else
INCLUDE_ASM("span_1000", audioAdvanceVolume);
#endif
INCLUDE_ASM("span_1000", func_8011F29C);
