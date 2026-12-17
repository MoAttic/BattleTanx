#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#include <ultra64.h>
#include "span_1000/code_80094704.h"
int func_80096834(s32 arg0) {
    return (D_802E17D8[D_802E17A8[arg0]].buttons & 0xF) == 0xF;
}


#ifdef NON_MATCHING
ButtonState *controllerReadRaw(s32 player) {
    s32 index = D_802E17A8[player];
    ButtonBinding *current = &D_802E17D8[index];
    ButtonBinding *previous = &D_802E17B8[index];

    D_802D8144 = current->buttons;
    D_802D8148 = current->buttons & ~previous->buttons;
    D_802D814C = previous->buttons & ~current->buttons;
    D_802D8140.mode = current->mode;
    D_802D8141 = current->channel;
    return &D_802D8140;
}
#else
INCLUDE_ASM("span_1000", controllerReadRaw);
#endif
#include "shared/bt_span_1000_code_80094704.h"
#include "shared/bt_span_1000_code_800A8940.h"
/* func_800968FC -- forwards its two arguments to func_800A8EF8 with the second repeated and a zero fourth. */

void func_800968FC(int a, int b) {
    func_800A8EF8(a, b, b, 0);
}

INCLUDE_ASM("span_1000", func_80096920);
#ifdef NON_MATCHING
f32 func_80096D04(void *arg0, s32 arg1, s32 arg2) {
    f32 var_f0;
    f32 var_f2;
    s32 temp_a0;
    s8 temp_v0;
    s8 temp_v0_2;
    u32 temp_v1;

    temp_v1 = *(s32 *)(((arg2 & 0xFF) * 4) + arg1);
    switch (temp_v1) {
    case 0x200000:
        temp_v0 = (*(s8 *)((u8 *)(arg0) + 0));
        if (temp_v0 < 0) {
            if (D_auto_800720F8 < (f64) -temp_v0) {
                goto block_13;
            }
            goto block_22;
        }
        if (D_800720F0 < (f64) temp_v0) {
block_13:
            return (f32) (*(s8 *)((u8 *)(arg0) + 0));
        }
    case 0x100000:
block_22:
        return 0.0f;
    case 0x400000:
        temp_v0_2 = (*(s8 *)((u8 *)(arg0) + 1));
        if (temp_v0_2 < 0) {
            if (D_auto_80072108 < (f64) -temp_v0_2) {
                goto block_21;
            }
            goto block_22;
        }
        if (D_auto_80072100 < (f64) temp_v0_2) {
block_21:
            return (f32) (*(s8 *)((u8 *)(arg0) + 1));
        }
        goto block_22;
    default:
        temp_a0 = (*(s32 *)((u8 *)(arg0) + 4));
        var_f2 = 0.0f;
        if (temp_a0 & temp_v1) {
            var_f2 = D_auto_80072110;
        }
        var_f0 = var_f2;
        if (temp_a0 & (*(s32 *)((u8 *)((((arg2 & 0xFF) * 4) + arg1)) + 4))) {
            var_f0 = var_f2 - D_auto_80072114;
        }
        return var_f0;
    }
}
#else
INCLUDE_ASM("span_1000", func_80096D04);
#endif
INCLUDE_DATA("span_1000", D_80096E74);
