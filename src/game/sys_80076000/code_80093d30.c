#include "game/object_calls.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008b1f0.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void values80125D40Clear(void) {
    D_80125D40 = 0;
    D_80125D44 = 0;
    D_80125D48 = 0;
}

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_8008f4ec.h"
void effectKind04Spawn(void *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    struct {
        s32 sp10;
        s32 sp14;
        s32 sp18;
        s32 sp1C;
        f32 sp20;
        f32 sp24;
        s32 sp28;
        s32 sp2C;
        s16 sp30;
        s16 sp32;
        s16 sp34;
        s16 sp36;
        s16 sp38;
    } local;
    f32 temp_f0;
    f32 temp_f2;
    s32 temp_v1;
    void *temp_v0;

    temp_v0 = effectAllocate(0, 4, 0x2C);
    if (temp_v0 != NULL) {
        (*(s32 *)((u8 *)(temp_v0) + 0x14)) = (s32) (*(s32 *)((u8 *)(arg0) + 0));
        (*(s32 *)((u8 *)(temp_v0) + 0x18)) = (s32) (*(s32 *)((u8 *)(arg0) + 4));
        (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = (s32) (*(s32 *)((u8 *)(arg0) + 8));
        temp_f2 = -arg1;
        temp_f0 = -arg2;
        (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0;
        (*(s32 *)((u8 *)(temp_v0) + 0x20)) = arg3;
        (*(f32 *)((u8 *)(temp_v0) + 0xC)) = temp_f2;
        (*(f32 *)((u8 *)(temp_v0) + 0x10)) = temp_f0;
        local.sp10 = 0;
        local.sp14 = (*(s32 *)((u8 *)(arg0) + 0));
        local.sp18 = (*(s32 *)((u8 *)(arg0) + 4));
        local.sp1C = (*(s32 *)((u8 *)(arg0) + 8));
        local.sp2C = -1;
        local.sp32 = 0x64;
        local.sp30 = 0x64;
        local.sp34 = 0x1E;
        local.sp36 = 0x96;
        local.sp20 = temp_f2;
        local.sp24 = temp_f0;
        local.sp28 = arg4;
        local.sp38 = 0x3C;
        (*(EffectKind2B **)((u8 *)(temp_v0) + 0x24)) = effectSpawnKind2B((EffectKind2BParams *) &local.sp10);
        if ((s16) D_80125D48 == 0) {
            D_80125D44 = (s32) temp_v0;
            D_80125D40 = (s32) temp_v0;
            D_80125D48 = 1;
        } else {
            temp_v1 = D_80125D44;
            D_80125D44 = (s32) temp_v0;
            D_80125D48 = (s16) D_80125D48 + 1;
            (*(void **)((u8 *)(temp_v1) + 0x28)) = temp_v0;
        }
        if ((s16) D_80125D48 >= 0xB) {
            effectMoveToFreeList((void *)D_80125D40);
            D_80125D48 -= 1;
            D_80125D40 = (*(s32 *)((u8 *)(D_80125D40) + 0x28));
        }
    }
}
#else
INCLUDE_ASM("span_1000", effectKind04Spawn);
#endif
#include "span_1000/code_800a6864.h"
#include "game/sys_80076000.h"

int effectReleaseChild(EffectKind04 *arg0, s32 *arg1) {
    s32 temp_a0;

    temp_a0 = arg0->value24;
    if (temp_a0 != 0) {
        unitCancelValue1C(temp_a0, 0);
    }
    *arg1 = 2;
}

#include "shared/bt_span_1000_code_80091a60.h"
/* noopStub80093F34 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void noopStub80093F34(void) {
}

#ifdef NON_MATCHING
s32 effectKind04ReleaseByOwner(void *arg0) {
    s16 var_v0;
    s32 temp_v0;
    s32 var_s0;
    void *temp_a0;

    var_v0 = (s16) D_80125D48;
    if (var_v0 != 0) {
        if (D_80125D40 != 0) {
loop_2:
            if ((*(s32 *)((u8 *)(D_80125D40) + 0x20)) == arg0) {
                effectMoveToFreeList((void *)D_80125D40);
                temp_v0 = (*(s32 *)((u8 *)(D_80125D40) + 0x28));
                D_80125D48 -= 1;
                D_80125D40 = temp_v0;
                if (temp_v0 != 0) {
                    goto loop_2;
                }
            }
        }
        if ((s16) D_80125D48 == 0) {
            D_80125D44 = 0;
            return (s32) (s16) D_80125D48;
        }
        var_s0 = D_80125D40;
loop_7:
        var_v0 = (s16) (*(void **)((u8 *)(var_s0) + 0x28));
        if (var_v0 != 0) {
            temp_a0 = (*(void **)((u8 *)(var_s0) + 0x28));
            if ((*(s32 *)((u8 *)(temp_a0) + 0x20)) != arg0) {
                var_s0 = (s32) temp_a0;
            } else {
                effectMoveToFreeList(temp_a0);
                if (D_80125D44 == (*(void **)((u8 *)(var_s0) + 0x28))) {
                    D_80125D44 = var_s0;
                }
                D_80125D48 -= 1;
                (*(void **)((u8 *)(var_s0) + 0x28)) = (void *) (*(void **)((u8 *)((*(void **)((u8 *)(var_s0) + 0x28))) + 0x28));
            }
            goto loop_7;
        }

        return (s32) var_v0;
    }
    return (s32) var_v0;
}
#else
INCLUDE_ASM("span_1000", effectKind04ReleaseByOwner);
#endif
INCLUDE_DATA("span_1000", D_8009405C);
