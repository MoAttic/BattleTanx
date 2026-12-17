#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#endif
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/sys_8011C210.h"
#include "span_1000/code_8007963c.h"
s32 func_800796B4(s16 value)
{
    soundPlayerSelectSlot(D_80150380, value);
    return func_8011C300(D_80150380) != 0;
}

#ifdef NON_MATCHING
s32 func_800796F0(s32 arg0, s32 arg1) {
    s16 *var_s2;
    s16 var_s0;
    s16 var_s3;
    s32 temp_s1;
    s32 var_v0;
    u16 var_a1;

    temp_s1 = arg0 * 4;
    var_s3 = func_8011C210(D_80150380, (*(s32 *)((u8 *)((temp_s1 + D_auto_80150390)) + 0x10)));
    var_s0 = 0;
    if (var_s3 == -1) {
        var_s2 = D_801B4A58;
loop_2:
        if (*var_s2 == 0) {
            var_s0 += 1;
            goto block_9;
        }
        soundPlayerSelectSlot(D_80150380, var_s0);
        if (func_8011C300(D_80150380) != 0) {
            var_s0 += 1;
block_9:
            var_s2 += 1;
            if (var_s0 < 0x20) {
                goto loop_2;
            }
        } else {
            func_8011C2B0(D_80150380, var_s0);
            var_s3 = func_8011C210(D_80150380, (*(s32 *)((u8 *)((temp_s1 + D_auto_80150390)) + 0x10)));
        }
        var_v0 = var_s3 << 0x10;
        if (var_s3 != -1) {
            goto block_11;
        }
    } else {
block_11:
        D_801B4A58[var_s3] = 0;
        soundPlayerSelectSlot(D_80150380, var_s3);
        func_8011CB60(D_80150380, var_s3, (arg1 + 5) & 0xFF);
        var_a1 = D_80125774;
        if ((u32) arg0 >= 0x2BU) {
            var_a1 = (var_a1 * 6) / 5;
        }
        func_8011CBB0(D_80150380, (s16) var_a1);
        func_8011CA30(D_80150380);
        var_v0 = var_s3 << 0x10;
    }
    return var_v0 >> 0x10;
}
#else
INCLUDE_ASM("span_1000", func_800796F0);
#endif
