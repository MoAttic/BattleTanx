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
#include "span_1000/code_8007963c.h"


s16 func_80079D9C(void) {
    return func_80119B50(D_80150350);
}

#ifdef NON_MATCHING
s32 func_80079DC8(s32 input) {
    s8 arg0 = (s8)input;
    struct {
        s32 sp10;
        s32 sp14;
        s32 sp18;
        u8 reserved1C[0x8];
        s32 *sp24;
        s32 sp28;
        s8 sp2C;
    } local;
    void *(*sp20)(u8 **);
    f32 temp_f4;
    f64 var_f2;
    s32 temp_f0;
    s32 temp_v0;

    func_801121A0(&D_80150340, &D_auto_80152FA8, 0x61A80);
    local.sp10 = 0x30;
    local.sp14 = 0x30;
    local.sp18 = 0xC4;
    sp20 = func_8007A79C;
    local.sp2C = arg0;
    local.sp28 = osAiSetFrequency(0x5622U);
    local.sp24 = &D_80150340;
    func_8011C1DC(D_801502F0, &local.sp10);
    temp_f4 = (2.0f * (f32) local.sp28) / D_800710E0;
    temp_f0 = (s32) temp_f4;
    var_f2 = (f64) temp_f0;
    D_801B4A40 = temp_f0;
    if (temp_f0 < 0) {
        var_f2 += D_800710E8;
    }
    if ((f32) var_f2 < temp_f4) {
        D_801B4A40 = temp_f0 + 1;
    }
    if (D_801B4A40 & 0xF) {
        D_801B4A40 = (D_801B4A40 & ~0xF) + 0x10;
    }
    temp_v0 = D_801B4A40 + 0x60;
    D_80152EE8 = D_801B4A40 - 0x10;
    D_auto_80152EF8 = temp_v0;
    return temp_v0;
}
#else
INCLUDE_ASM("span_1000", func_80079DC8);
#endif
