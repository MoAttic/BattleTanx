#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_80114520.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
void func_80113460(f32 arg0[4][4], f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f16;
    f32 temp_f18;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f30_2;

    func_801147A0(arg0);
    temp_f0 = arg4 - arg1;
    temp_f22 = arg5 - arg2;
    temp_f24 = arg6 - arg3;
    temp_f2 = (f32) (-1.0 / (f64) sqrtf((temp_f0 * temp_f0) + (temp_f22 * temp_f22) + (temp_f24 * temp_f24)));
    temp_f20 = temp_f0 * temp_f2;
    temp_f22_2 = temp_f22 * temp_f2;
    temp_f24_2 = temp_f24 * temp_f2;
    temp_f26 = (arg8 * temp_f24_2) - (arg9 * temp_f22_2);
    temp_f28 = (arg9 * temp_f20) - (arg7 * temp_f24_2);
    temp_f30 = (arg7 * temp_f22_2) - (arg8 * temp_f20);
    temp_f2_2 = (f32) (1.0 / (f64) sqrtf((temp_f26 * temp_f26) + (temp_f28 * temp_f28) + (temp_f30 * temp_f30)));
    temp_f26_2 = temp_f26 * temp_f2_2;
    temp_f28_2 = temp_f28 * temp_f2_2;
    temp_f30_2 = temp_f30 * temp_f2_2;
    temp_f14 = (temp_f22_2 * temp_f30_2) - (temp_f24_2 * temp_f28_2);
    arg7 = temp_f14;
    temp_f16 = (temp_f24_2 * temp_f26_2) - (temp_f20 * temp_f30_2);
    arg8 = temp_f16;
    temp_f18 = (temp_f20 * temp_f28_2) - (temp_f22_2 * temp_f26_2);
    arg9 = temp_f18;
    temp_f2_3 = (f32) (1.0 / (f64) sqrtf((temp_f14 * temp_f14) + (temp_f16 * temp_f16) + (temp_f18 * temp_f18)));
    temp_f14_2 = arg7 * temp_f2_3;
    temp_f12 = arg8 * temp_f2_3;
    arg9 *= temp_f2_3;
    (*(f32 *)((u8 *)(arg0) + 0)) = temp_f26_2;
    (*(f32 *)((u8 *)(arg0) + 0x10)) = temp_f28_2;
    (*(f32 *)((u8 *)(arg0) + 0x20)) = temp_f30_2;
    (*(f32 *)((u8 *)(arg0) + 4)) = temp_f14_2;
    (*(f32 *)((u8 *)(arg0) + 0x14)) = temp_f12;
    (*(f32 *)((u8 *)(arg0) + 0x30)) = (f32) -((arg1 * temp_f26_2) + (arg2 * temp_f28_2) + (arg3 * temp_f30_2));
    arg8 = temp_f12;
    arg7 = temp_f14_2;
    (*(f32 *)((u8 *)(arg0) + 0x24)) = arg9;
    (*(f32 *)((u8 *)(arg0) + 8)) = temp_f20;
    (*(f32 *)((u8 *)(arg0) + 0x18)) = temp_f22_2;
    (*(f32 *)((u8 *)(arg0) + 0x28)) = temp_f24_2;
    (*(f32 *)((u8 *)(arg0) + 0xC)) = 0.0f;
    (*(f32 *)((u8 *)(arg0) + 0x1C)) = 0.0f;
    (*(f32 *)((u8 *)(arg0) + 0x2C)) = 0.0f;
    (*(f32 *)((u8 *)(arg0) + 0x34)) = (f32) -((arg1 * arg7) + (arg2 * arg8) + (arg3 * arg9));
    (*(f32 *)((u8 *)(arg0) + 0x3C)) = 1.0f;
    (*(f32 *)((u8 *)(arg0) + 0x38)) = (f32) -((arg1 * temp_f20) + (arg2 * temp_f22_2) + (arg3 * temp_f24_2));
}
#else
INCLUDE_ASM("span_1000", func_80113460);
#endif

#ifdef NON_MATCHING
void func_80113718(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    struct {
        s32 sp30;
        u8 reserved34[0x3C];
    } local;

    func_80113460(&local.sp30, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    matrixPackFixed(&local.sp30, arg0);
}
#else
INCLUDE_ASM("span_1000", func_80113718);
#endif
