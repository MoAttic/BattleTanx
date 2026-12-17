#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#endif
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_ai_team.h"
f32 func_800E9B9C(AiScoreContext *context)
{
    CombatUnit *member;
    f32 score;

    if (context->memberPlay == context->slotPlay) {
        return 1.0f;
    }
    member = context->unit;
    switch (member->kind) {
    case 2:
        score = 0.8f;
        if (member->flags & 4) {
            score = 0.1f;
        }
        return score;
    case 0:
        return 0.9f;
    case 1:
    default:
        return 0.5f;
    }
}

INCLUDE_RODATA("span_1000", D_80074928);
INCLUDE_RODATA("span_1000", D_80074948);
INCLUDE_RODATA("span_1000", D_8007494C);
#ifdef NON_MATCHING
f32 func_800E9C24(void *arg0) {
    struct {
        s32 sp10;
        u8 reserved14[0x4];
    } local;
    f32 temp_f0;
    f32 var_f0;
    s32 temp_v1;
    void *temp_a0;

    if ((*(s32 *)((u8 *)(arg0) + 0x10)) == (*(s32 *)((u8 *)(arg0) + 0x14))) {
        return D_80074928;
    }
    if (func_800E377C((*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 8))) + 0x1A8)), &local.sp10, 1) != NULL) {
        temp_f0 = unitDistanceToPoint((*(void **)((u8 *)(arg0) + 4)), &local.sp10);
        if (temp_f0 < D_auto_8007492C) {
            return (temp_f0 / D_auto_80074930) + D_auto_80074934;
        }
        temp_a0 = (*(void **)((u8 *)(arg0) + 4));
        temp_v1 = (*(s32 *)((u8 *)(temp_a0) + 0x18));
        switch (temp_v1) {
        case 2:
            var_f0 = D_auto_80074938;
            if ((*(u16 *)((u8 *)(temp_a0) + 0x14)) & 4) {
                return D_auto_8007493C;
            }

            return var_f0;
        case 0:
            return D_auto_80074940;
        case 1:
            return D_auto_80074944;
        }
    } else {
        var_f0 = 0.0f;
        return var_f0;
    }
}
#else
INCLUDE_ASM("span_1000", func_800E9C24);
#endif
#include "span_1000/code_8008f4ec.h"
#include "game/ai_commands.h"

f32 func_800E9D30(AiScoreContext *context) {
    if (context->memberPlay == context->slotPlay && func_800E3460(context->unit)) {
        return D_80074948;
    }
    return 0.0f;
}
f32 func_800E9D80(AiScoreContext *context) {
    f32 score = D_8007494C;

    if (context->memberPlay != context->slotPlay) {
        score = 0.0f;
    }
    return score;
}
