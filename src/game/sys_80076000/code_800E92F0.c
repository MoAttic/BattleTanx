#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/ai_commands.h"
#include "span_1000/code_800E21E4.h"
#endif
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
f32 func_800E92F0(struct ResetState *context) {
    CombatUnit *unit = context->unit;
    if (unit->kind == 1) return 1.0f;
    return 0.0f;
}

INCLUDE_RODATA("span_1000", D_80074864);
INCLUDE_RODATA("span_1000", D_8007486C);
INCLUDE_RODATA("span_1000", D_80074870);
INCLUDE_RODATA("span_1000", D_80074878);
#ifdef NON_MATCHING
f32 func_800E9318(void *arg0) {
    struct {
        f32 sp18;
        f32 sp1C;
        s32 sp20;
        u8 reserved24[0x1FC];
        f32 sp220;
        f32 sp224;
        s32 sp228;
        u8 reserved22C[0x1FC];
    } local;
    s32 *var_a0;
    f32 *temp_s1;
    f32 *var_a1;
    f32 *var_a2;
    f32 temp_f20;
    u32 temp_v1;
    void *temp_a1;

    temp_a1 = (*(void **)((u8 *)(arg0) + 8));
    temp_v1 = (*(u32 *)((u8 *)(temp_a1) + 0x9C));
    switch (temp_v1) {
    case 6:
        local.sp1C = (*(f32 *)((u8 *)(temp_a1) + 0x24));
        temp_s1 = temp_a1 + 0xA4;
        local.sp18 = (*(f32 *)((u8 *)((*(void **)((u8 *)(arg0) + 8))) + 0x2C));
        temp_f20 = func_800E0C8C(&local.sp18, temp_s1);
        if (!(func_800DDC68() < temp_f20)) {
            func_800DDCA4(&local.sp20);
            var_a0 = &local.sp20;
            var_a1 = temp_s1;
            var_a2 = &local.sp18;
block_8:
            if (func_800DE664(var_a0, var_a1, var_a2, 1, 0) & 0xFFFF) {
                return D_80074864;
            }
            goto block_13;
        }
block_13:
    default:
        return 0.0f;
    case 7:
        local.sp224 = (*(f32 *)((u8 *)(temp_a1) + 0x24));
        local.sp220 = (*(f32 *)((u8 *)((*(void **)((u8 *)(arg0) + 8))) + 0x2C));
        func_800DDCA4(&local.sp228);
        var_a0 = &local.sp228;
        var_a1 = temp_a1 + 0xA4;
        var_a2 = &local.sp220;
        goto block_8;
    case 5:
        if ((*(u8 *)((u8 *)((*(void **)((u8 *)(temp_a1) + 0xB0))) + 5)) != 0) {
            return D_auto_80074868;
        }

        return 0.0f;
    }
}
#else
INCLUDE_ASM("span_1000", func_800E9318);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"

float func_800E9458(void *context) {
    return D_8007486C - func_800E9318(context);
}

#ifdef NON_MATCHING
f32 func_800E9480(void *arg0) {
    u8 temp_a1;

    temp_a1 = (*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 8))) + 0x359));
    if (temp_a1 != 0xFF) {
        return (*(f32 *)((u8 *)(unitFindPairing((*(s16 *)((u8 *)(arg0) + 0x18)), temp_a1)) + 8)) * D_80074870;
    }
    return D_auto_80074874;
}
#else
INCLUDE_ASM("span_1000", func_800E9480);
#endif
#ifdef NON_MATCHING
f32 func_800E94D8(void *arg0) {
    f32 var_f2;
    u8 temp_a1;

    temp_a1 = (*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 8))) + 0x359));
    if (temp_a1 == 0xFF) {
        var_f2 = D_80074878;
    } else {
        var_f2 = (*(f32 *)((u8 *)(unitFindPairing((*(s16 *)((u8 *)(arg0) + 0x18)), temp_a1)) + 8)) * D_auto_8007487C;
    }
    return D_auto_80074880 - var_f2;
}
#else
INCLUDE_ASM("span_1000", func_800E94D8);
#endif
