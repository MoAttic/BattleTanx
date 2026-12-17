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
#include "shared/bt_span_1000_code_800E9200.h"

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

#ifdef NON_MATCHING
typedef struct Record800E9A9CA {
    u8 reserved00[0x4];
    void *value04;
    u8 reserved08[0x8];
    s32 value10;
    s32 value14;
} Record800E9A9CA;

typedef struct Record800E9A9CB {
    u8 reserved00[0x14];
    u16 value14;
    u8 reserved16[0x2];
    s32 value18;
} Record800E9A9CB;

f32 func_800E9A9C(void *arg0) {
    Record800E9A9CA *arg0Record = arg0;
    f32 var_f0;
    s32 temp_v1;
    Record800E9A9CB *temp_a0;

    if (arg0Record->value10 == arg0Record->value14) {
        return D_800748F0;
    }
    temp_a0 = arg0Record->value04;
    temp_v1 = temp_a0->value18;
    switch (temp_v1) {
    case 2:
        var_f0 = 0.8f;
        if (temp_a0->value14 & 4) {
            return 0.1f;
        }
        return var_f0;
    case 0:
        return 0.9f;
    default:
    case 1:
        var_f0 = 0.5f;

        return var_f0;
    }
}
#else
INCLUDE_ASM("span_1000", func_800E9A9C);
#endif

#ifdef NON_MATCHING
typedef struct Record800E9B24A {
    u8 reserved00[0x4];
    void *value04;
    u8 reserved08[0x8];
    s32 value10;
    s32 value14;
} Record800E9B24A;

typedef struct Record800E9B24B {
    u8 reserved00[0x14];
    u16 value14;
    u8 reserved16[0x2];
    s32 value18;
} Record800E9B24B;

f32 func_800E9B24(void *arg0) {
    Record800E9B24A *arg0Record = arg0;
    f32 var_f0;
    s32 temp_v1;
    Record800E9B24B *temp_a0;

    if (arg0Record->value10 != arg0Record->value14) {
        temp_a0 = arg0Record->value04;
        temp_v1 = temp_a0->value18;
        switch (temp_v1) {
        case 2:
            var_f0 = D_80074904;
            if (temp_a0->value14 & 4) {
                goto block_5;
            }
            return var_f0;
        case 0:
            return 0.7f;
        default:
        case 1:
            var_f0 = 0.1f;

            return var_f0;
        }
    } else {
block_5:
        return 1.0f;
    }
}
#else
INCLUDE_ASM("span_1000", func_800E9B24);
#endif
