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
void func_80114970(void *m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale) {
    f32 sp1C;
    f32 sp20;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f18;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f8;
    f32 var_f10;
    f32 var_f12;
    f32 var_f14;
    f32 var_f16;
    f64 temp_f0;
    s32 var_v1;
    u32 temp_t8;
    void *temp_v0;
    void *var_v0;

    func_801147A0(m);
    temp_f12 = (f32) ((f64) fovy * D_80075A00) / 2.0f;
    sp1C = temp_f12;
    sp20 = func_801113A0(temp_f12);
    temp_f2 = sp20 / func_8011BE10(temp_f12);
    temp_f18 = near + far;
    var_v0 = m;
    temp_f12_2 = near - far;
    (*(f32 *)((u8 *)(var_v0) + 0x2C)) = -1.0f;
    (*(f32 *)((u8 *)(var_v0) + 0x14)) = temp_f2;
    (*(f32 *)((u8 *)(var_v0) + 0x28)) = (f32) (temp_f18 / temp_f12_2);
    (*(f32 *)((u8 *)(var_v0) + 0)) = (f32) (temp_f2 / aspect);
    (*(f32 *)((u8 *)(var_v0) + 0x3C)) = 0.0f;
    (*(f32 *)((u8 *)(var_v0) + 0x38)) = (f32) ((2.0f * near * far) / temp_f12_2);
    var_v1 = 1;
    var_f16 = (*(f32 *)((u8 *)(var_v0) + 4));
    var_f10 = (*(f32 *)((u8 *)(var_v0) + 0)) * scale;
    var_f12 = (*(f32 *)((u8 *)(var_v0) + 8));
    var_f14 = (*(f32 *)((u8 *)(var_v0) + 0xC));
    if (1 != 4) {
        do {
            temp_f8 = var_f16 * scale;
            var_f16 = (*(f32 *)((u8 *)(var_v0) + 0x14));
            temp_f4 = var_f12 * scale;
            var_f12 = (*(f32 *)((u8 *)(var_v0) + 0x18));
            var_v1 += 1;
            temp_f2_2 = var_f14 * scale;
            var_f14 = (*(f32 *)((u8 *)(var_v0) + 0x1C));
            (*(f32 *)((u8 *)(var_v0) + 0)) = var_f10;
            var_f10 = (*(f32 *)((u8 *)(var_v0) + 0x10)) * scale;
            (*(f32 *)((u8 *)(var_v0) + 4)) = temp_f8;
            (*(f32 *)((u8 *)(var_v0) + 8)) = temp_f4;
            var_v0 += 0x10;
            (*(f32 *)((u8 *)(var_v0) + -4)) = temp_f2_2;
        } while (var_v1 != 4);
    }
    temp_v0 = var_v0 + 0x10;
    (*(f32 *)((u8 *)(temp_v0) + -0x10)) = var_f10;
    (*(f32 *)((u8 *)(temp_v0) + -0xC)) = (f32) (var_f16 * scale);
    (*(f32 *)((u8 *)(temp_v0) + -8)) = (f32) (var_f12 * scale);
    (*(f32 *)((u8 *)(temp_v0) + -4)) = (f32) (var_f14 * scale);
    if (perspNorm != NULL) {
        temp_f0 = (f64) temp_f18;
        if (temp_f0 <= 2.0) {
            *perspNorm = 0xFFFF;
            return;
        }
        temp_t8 = (u32) (131072.0 / temp_f0);
        *perspNorm = (u16) temp_t8;
        if ((temp_t8 & 0xFFFF) <= 0) {
            *perspNorm = 1;
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_80114970);
#endif
#ifdef NON_MATCHING
void func_80114BA0(s32 arg0, u16 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    struct {
        s32 sp28;
        u8 reserved2C[0x3C];
    } local;

    func_80114970(&local.sp28, arg1, arg2, arg3, arg4, arg5, arg6);
    matrixPackFixed(&local.sp28, arg0);
}
#else
INCLUDE_ASM("span_1000", func_80114BA0);
#endif
