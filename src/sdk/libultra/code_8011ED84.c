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
#ifdef NON_MATCHING
s32 func_8011DC60(s32, s32);
s32 func_8011DCF8(void *);
s32 func_8011EF54();
#include "sdk/audio_data.h"

s32 func_8011F29C(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 spA4;
    void *spA0;
    s16 sp9E;
    s32 sp94;
    s16 sp8E;
    s32 sp74;
    s32 sp60;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 temp_a3;
    s32 temp_t7;
    s32 temp_t8;
    s32 temp_t9;
    s32 temp_t9_3;
    s32 temp_v0;
    u16 temp_t9_2;
    void *temp_a0;
    void *temp_a0_3;
    void *temp_t9_4;
    void *temp_v1;
    void *temp_v1_5;
    void *temp_v1_6;

    spA0 = arg0;
    sp94 = arg3;
    sp8E = 0;
    sp9E = 0;
    spA4 = arg4;
    if ((*(void **)((u8 *)(arg0) + 0x3C)) != NULL) {
loop_1:
        temp_v1 = (*(void **)((u8 *)(arg0) + 0x3C));
        temp_t9 = (*(s32 *)((u8 *)(temp_v1) + 4));
        temp_t7 = temp_t9 - sp94;
        sp60 = temp_t7;
        sp94 = temp_t9;
        if (arg2 >= temp_t7) {
            temp_t9_2 = (*(u16 *)((u8 *)(temp_v1) + 8));
            switch (temp_t9_2) {
            case 13:
                if ((*(s16 *)((u8 *)(temp_v1) + 0xA)) != 0) {
                    (*(s32 (**)())((u8 *)arg0 + 8))(arg0, 8, 0);
                }
                (*(s32 (**)())((u8 *)arg0 + 8))(arg0, 5, (*(s32 *)((u8 *)(temp_v1) + 0x18)));
                (*(s32 (**)())((u8 *)arg0 + 8))(arg0, 9, 0);
                (*(s32 *)((u8 *)(arg0) + 0x38)) = 1;
                (*(s32 *)((u8 *)(arg0) + 0x30)) = 0;
                (*(s32 *)((u8 *)(arg0) + 0x34)) = (s32) (*(s32 *)((u8 *)(temp_v1) + 0x14));
                temp_v1_2 = (*(s16 *)((u8 *)(temp_v1) + 0x10));
                (*(s16 *)((u8 *)(arg0) + 0x1A)) = (s16) ((s32) (temp_v1_2 * temp_v1_2) >> 0xF);
                (*(s16 *)((u8 *)(arg0) + 0x18)) = (s16) (*(u8 *)((u8 *)(temp_v1) + 0x12));
                (*(s16 *)((u8 *)(arg0) + 0x20)) = (s16) *(&D_auto_80145FB0 + ((*(u8 *)((u8 *)(temp_v1) + 0x13)) * 2));
                (*(s16 *)((u8 *)(arg0) + 0x22)) = (s16) *(&D_auto_801460AE + -((*(u8 *)((u8 *)(temp_v1) + 0x13)) * 2));
                if ((*(s32 *)((u8 *)(temp_v1) + 0x14)) != 0) {
                    (*(s16 *)((u8 *)(arg0) + 0x1C)) = 1;
                    (*(s16 *)((u8 *)(arg0) + 0x1E)) = 1;
                } else {
                    temp_v1_3 = (*(s16 *)((u8 *)(arg0) + 0x1A));
                    temp_t9_3 = (*(s16 *)((u8 *)(arg0) + 0x18)) * 2;
                    (*(s16 *)((u8 *)(arg0) + 0x1C)) = (s16) ((s32) (*(&D_auto_80145FB0 + temp_t9_3) * temp_v1_3) >> 0xF);
                    (*(s16 *)((u8 *)(arg0) + 0x1E)) = (s16) ((s32) (*(&D_auto_801460AE + -temp_t9_3) * temp_v1_3) >> 0xF);
                }
                if ((*(void **)((u8 *)(arg0) + 0)) != NULL) {
                    sp74 = (*(s32 *)((u8 *)(temp_v1) + 0xC));
                    temp_a0 = (*(void **)((u8 *)(arg0) + 0));
                    (*(s32 (**)())((u8 *)temp_a0 + 8))(temp_a0, 7, sp74);
                }
                break;
            case 11:
            case 12:
            case 16:
                spA4 = func_8011EF54();
                temp_a0_2 = (*(s32 *)((u8 *)(arg0) + 0x34));
                temp_a3 = (*(s32 *)((u8 *)(arg0) + 0x30));
                if (temp_a3 >= temp_a0_2) {
                    temp_v1_4 = (*(s16 *)((u8 *)(arg0) + 0x1A));
                    temp_t8 = (*(s16 *)((u8 *)(arg0) + 0x18)) * 2;
                    (*(s16 *)((u8 *)(arg0) + 0x28)) = (s16) ((s32) (*(&D_auto_80145FB0 + temp_t8) * temp_v1_4) >> 0xF);
                    (*(s32 *)((u8 *)(arg0) + 0x30)) = temp_a0_2;
                    (*(s16 *)((u8 *)(arg0) + 0x1C)) = (s16) (*(s16 *)((u8 *)(arg0) + 0x28));
                    (*(s16 *)((u8 *)(arg0) + 0x2E)) = (s16) ((s32) (*(&D_auto_801460AE + -temp_t8) * temp_v1_4) >> 0xF);
                    (*(s16 *)((u8 *)(arg0) + 0x1E)) = (s16) (*(s16 *)((u8 *)(arg0) + 0x2E));
                } else {
                    (*(s16 *)((u8 *)(arg0) + 0x1C)) = (s16) (s32) audioAdvanceVolume((f32) (*(s16 *)((u8 *)(arg0) + 0x1C)), temp_a3, (*(s16 *)((u8 *)(arg0) + 0x26)), (*(u16 *)((u8 *)(arg0) + 0x24)));
                    (*(s16 *)((u8 *)(arg0) + 0x1E)) = (s16) (s32) audioAdvanceVolume((f32) (*(s16 *)((u8 *)(arg0) + 0x1E)), (*(s32 *)((u8 *)(arg0) + 0x30)), (*(s16 *)((u8 *)(arg0) + 0x2C)), (*(u16 *)((u8 *)(arg0) + 0x2A)));
                }
                if ((*(s16 *)((u8 *)(arg0) + 0x1C)) == 0) {
                    (*(s16 *)((u8 *)(arg0) + 0x1C)) = 1;
                }
                if ((*(s16 *)((u8 *)(arg0) + 0x1E)) == 0) {
                    (*(s16 *)((u8 *)(arg0) + 0x1E)) = 1;
                }
                temp_v1_5 = (*(void **)((u8 *)(arg0) + 0x3C));
                if ((s16) (*(u16 *)((u8 *)(temp_v1_5) + 8)) == 0xC) {
                    (*(s16 *)((u8 *)(arg0) + 0x18)) = (s16) (*(s32 *)((u8 *)(temp_v1_5) + 0xC));
                }
                if ((s16) (*(u16 *)((u8 *)(temp_v1_5) + 8)) == 0xB) {
                    (*(s32 *)((u8 *)(arg0) + 0x30)) = 0;
                    temp_v0 = (*(s32 *)((u8 *)(temp_v1_5) + 0xC));
                    (*(s16 *)((u8 *)(arg0) + 0x1A)) = (s16) ((s32) (temp_v0 * temp_v0) >> 0xF);
                    (*(s32 *)((u8 *)(arg0) + 0x34)) = (s32) (*(s16 *)((u8 *)(temp_v1_5) + 0x10));
                }
                if ((s16) (*(u16 *)((u8 *)(temp_v1_5) + 8)) == 0x10) {
                    (*(s16 *)((u8 *)(arg0) + 0x20)) = (s16) *(&D_auto_80145FB0 + ((*(s32 *)((u8 *)(temp_v1_5) + 0xC)) * 2));
                    (*(s16 *)((u8 *)(arg0) + 0x22)) = (s16) *(&D_auto_801460AE + -((*(s32 *)((u8 *)(temp_v1_5) + 0xC)) * 2));
                }
                (*(s32 *)((u8 *)(arg0) + 0x38)) = 1;
                break;
            case 14:
                if ((*(s16 *)((u8 *)(temp_v1) + 0xA)) != 0) {
                    (*(s32 (**)())((u8 *)arg0 + 8))(arg0, 8, 0);
                }
                (*(s32 (**)())((u8 *)arg0 + 8))(arg0, 5, (*(s32 *)((u8 *)(temp_v1) + 0xC)));
                (*(s32 (**)())((u8 *)arg0 + 8))(arg0, 9, 0);
                break;
            case 15:
                spA4 = func_8011EF54();
                (*(s32 (**)())((u8 *)arg0 + 8))(arg0, 4, 0);
                break;
            case 0:
                (*(s32 *)((u8 *)((*(s32 *)((u8 *)(temp_v1) + 0xC))) + 0xD8)) = 0;
                func_8011DC60(D_80145E10, (*(s32 *)((u8 *)(temp_v1) + 0xC)));
                break;
            default:
                spA4 = func_8011EF54();
                temp_v1_6 = (*(void **)((u8 *)(arg0) + 0x3C));
                (*(s32 (**)())((u8 *)arg0 + 8))(arg0, (s16) (*(u16 *)((u8 *)(temp_v1_6) + 8)), (*(s32 *)((u8 *)(temp_v1_6) + 0xC)));
                break;
            }
            sp8E += sp60 * 2;
            arg2 -= sp60;
            temp_a0_3 = (*(void **)((u8 *)(arg0) + 0x3C));
            temp_t9_4 = (*(void **)((u8 *)(temp_a0_3) + 0));
            (*(void **)((u8 *)(arg0) + 0x3C)) = temp_t9_4;
            if (temp_t9_4 == NULL) {
                (*(s32 *)((u8 *)(arg0) + 0x40)) = 0;
            }
            func_8011DCF8(temp_a0_3);
            if ((*(s32 *)((u8 *)(spA0) + 0x3C)) != 0) {
                goto loop_1;
            }
        }
    }
    spA4 = func_8011EF54();
    temp_a0_4 = (*(s32 *)((u8 *)(arg0) + 0x34));
    if (temp_a0_4 < (*(s32 *)((u8 *)(arg0) + 0x30))) {
        (*(s32 *)((u8 *)(arg0) + 0x30)) = temp_a0_4;
    }
    return spA4;
}
#else
INCLUDE_ASM("span_1000", func_8011F29C);
#endif
