#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_8011d1a0.h"
#endif
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void func_80105750(void **displayList, char *text) {
    u8 ch;
    while ((ch = *text++) != 0) {
        if ((u32)(ch - '0') < 10) {
            D_803B75A9 = 1;
        } else {
            D_803B75A9 = 0;
        }
        func_8010647C(displayList, ch);
    }
    D_803B75A9 = 0;
}

#ifdef NON_MATCHING
void func_801057DC(void *context, s32 unused, s64 value) {
    s64 remaining = value;
    s32 width = 0;
    u8 glyph;

    do {
        glyph = D_803AAD98[0x48 + remaining % 10];
        width += (s32)(D_803AAD98[0x9A + glyph * 4] * D_803AAD90);
        remaining /= 10;
    } while (remaining != 0);
    D_803AAD88 += width / 2;
    if (value < 0) {
        value = -value;
    }
    D_803B75A0 = -1;
    do {
        func_80106010(context, '0' + value % 10);
        value /= 10;
    } while (value != 0);
    D_803B75A0 = 1;
}
#else
INCLUDE_ASM("span_1000", func_801057DC);
#endif
#include "shared/bt_span_1000_code_8011d1a0.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8010595C(s32 ctx, s32 unused, s64 total) {
    char secondsText[8];
    u8 text[0x10];
    s32 seconds;
    s32 minutes;
    s32 len;
    s32 i;

    seconds = total % 60;
    minutes = total / 60;
    formatString(secondsText, D_80075424, seconds + 100);
    formatString(text, D_80075428, minutes, secondsText + 1);
    len = func_8011D3DC(text);
    D_803B75A0 = -1;
    for (i = 0; i < len; i++) {
        func_8010647C(ctx, text[len - 1 - i]);
    }
    D_803B75A0 = 1;
}
#ifdef NON_MATCHING
void func_80105A50(void *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    f32 var_f0;
    s32 var_a0;
    u8 *var_s0;
    u8 *var_t0;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 var_a1;

    var_s0 = arg1;
    var_a0 = 0;
    var_a1 = *var_s0;
    var_t0 = var_s0 + 1;
    if (var_a1 != 0) {
        do {
            if (var_a1 == 0x20) {
                var_f0 = (f32) (D_803B75A0 * 3) * D_803AAD90;
                goto block_6;
            }
            temp_a1 = (*(u8 *)((u8 *)(&D_803AAD98[var_a1]) + 0x18));
            if (temp_a1 != 0xFF) {
                var_f0 = (f32) (*(u8 *)((u8 *)((D_803AAD98 + (temp_a1 * 4))) + 0x9A)) * D_803AAD90;
block_6:
                var_a0 += (s32) var_f0;
            }
            var_a1 = *var_t0;
            var_t0 += 1;
        } while (var_a1 != 0);
    }
    D_803AAD88 = ((s32) ((arg3 - arg2) - var_a0) / 2) + arg2;
loop_10:
    temp_a1_2 = *var_s0;
    var_s0 += 1;
    if (temp_a1_2 != 0) {
        func_80106010(arg0, temp_a1_2);
        goto loop_10;
    }
}
#else
INCLUDE_ASM("span_1000", func_80105A50);
#endif
#ifdef NON_MATCHING
s32 func_80105B48(void *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    f32 var_f0;
    s32 var_a0;
    s32 var_s1;
    u8 *var_s0;
    u8 *var_t0;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 var_a1;

    var_a0 = 0;
    var_t0 = arg1;
loop_1:
    temp_a1 = *var_t0;
    var_t0 += 1;
    if (temp_a1 != 0xA) {
        if (temp_a1 == 0x20) {
            var_f0 = (f32) (D_803B75A0 * 3) * D_803AAD90;
            goto block_6;
        }
        temp_a1_2 = (*(u8 *)((u8 *)(&D_803AAD98[temp_a1]) + 0x18));
        if (temp_a1_2 != 0xFF) {
            var_f0 = (f32) (*(u8 *)((u8 *)((D_803AAD98 + (temp_a1_2 * 4))) + 0x9A)) * D_803AAD90;
block_6:
            var_a0 += (s32) var_f0;
        }
        goto loop_1;
    }
    var_s1 = 0;
    D_803AAD88 = ((s32) ((arg3 - arg2) - var_a0) / 2) + arg2;
    var_a1 = *arg1;
    var_s0 = arg1 + 1;
    if (var_a1 != 0xA) {
        do {
            func_80106010(arg0, var_a1);
            var_a1 = *var_s0;
            var_s1 += 1;
            var_s0 += 1;
        } while (var_a1 != 0xA);
    }
    return var_s1 + 1;
}
#else
INCLUDE_ASM("span_1000", func_80105B48);
#endif
