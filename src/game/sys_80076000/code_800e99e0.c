#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800E99E0(Unknown800E99E0 *params, s32 value)
{
    params->value30[params->value44] = value;
    params->value44++;
}
void func_800E9A00(Unknown800E9A00 *context, f32 value)
{
    context->value20[context->value40] = value;
    context->value40++;
}
#include "shared/bt_span_1000_code_800e9200.h"

              /* size 0x0 */

s32 func_800E9A20(void) {
    return 0;
}

              /* size 0x0 */

s32 func_800E9A28(void) {
    return 0;
}

#include "game/ai_commands.h"

f32 func_800E9A30(AiScoreContext *context) {
    f32 score = D_800748E4;

    if (context->memberPlay != context->slotPlay) {
        score = 0.0f;
    }
    return score;
}
#include "game/mapped_data.h"

#include "shared/bt_ai_team.h"

f32 func_800E9A54(AiScoreContext *context) {
    f32 score;

    if (context->memberPlay == context->slotPlay) {
        score = D_800748E8;
    } else {
        u16 flags = context->unit->flags;

        score = D_auto_800748EC;
        if (!(flags & 4)) {
            score = 0.0f;
        }
    }
    return score;
}

extern f32 D_auto_800748F4, D_auto_800748F8, D_auto_800748FC, D_auto_80074900;

f32 func_800E9A9C(AiScoreContext *context) {
    f32 score;
    s32 kind;
    CombatUnit *unit;

    if (context->memberPlay == context->slotPlay) {
        return D_800748F0;
    }
    unit = context->unit;
    kind = unit->kind;
    if (kind == 1) {
        goto standard;
    }
    if (kind == 0) {
        goto idle;
    }
    if (kind == 2) {
        score = D_auto_800748F4;
        if (unit->flags & 4) {
            return D_auto_800748F8;
        }
        return score;
    }
    goto standard;
idle:
    return D_auto_800748FC;
standard:
    return D_auto_80074900;
}

f32 func_800E9B24(AiScoreContext *context) {
    f32 score;
    s32 kind;
    CombatUnit *unit;

    if (context->memberPlay != context->slotPlay) {
        unit = context->unit;
        kind = unit->kind;
        if (kind == 1) {
            goto other;
        }
        if (kind == 0) {
            goto zero;
        }
        if (kind != 2) {
            goto other;
        }
        score = D_80074904;
        if (!(unit->flags & 4)) {
            return score;
        }
    }
    return D_auto_80074908;
zero:
    return D_auto_8007490C;
other:
    return D_auto_80074910;
}
