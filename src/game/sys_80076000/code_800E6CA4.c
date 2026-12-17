#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_800E0B00.h"
#include "span_1000/code_800E21E4.h"
#include "include_asm.h"
#include "shared/bt_unit.h"

#include "shared/bt_span_1000_code_800E5328.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_800E0B00.h"










/* Tests whether two points remain within the object's scaled distance threshold. */



/* extern */

s32 func_800E6CA4(CombatUnit *unit, s32 arg1) {
    f32 sp10[4];
    f32 temp_f20;
    f32 temp_f4;
    f32 arg0_2;
    f32 temp_f6;
    s32 var_v0;
    float temp_2;

    temp_f4 = unit->railZ;
    sp10[1] = temp_f4;
    temp_f6 = unit->railX;
    sp10[0] = temp_f6;
    sp10[3] = temp_f4 + (unit->railDirZ * unit->railLength);
    sp10[2] = temp_f6 + ((arg0_2 = unit->railDirX) * unit->railLength);
    temp_f20 = unitDistanceToPoint(arg1, &sp10[0]);
    temp_2 = temp_f20 + unitDistanceToPoint(arg1, &sp10[2]);
    var_v0 = 1;
    if (!(temp_2 < (unit->railLength * 1.2f))) {
        var_v0 = 0;
    }
    return var_v0;
}

INCLUDE_RODATA("span_1000", D_800746C8);
INCLUDE_RODATA("span_1000", D_800746D4);
INCLUDE_RODATA("span_1000", D_800746D8);
INCLUDE_RODATA("span_1000", D_800746DC);
INCLUDE_RODATA("span_1000", D_800746E0);
INCLUDE_RODATA("span_1000", D_800746E8);
INCLUDE_DATA("span_1000", D_800746EC);
INCLUDE_RODATA("span_1000", D_800746F0);
INCLUDE_RODATA("span_1000", D_800746FC);
INCLUDE_RODATA("span_1000", D_80074704);
INCLUDE_RODATA("span_1000", D_8007470C);
#ifdef NON_MATCHING
s32 func_800E6D58(void *arg0) {
    struct {
        f32 sp10;
        f32 sp14;
        f32 sp18;
        f32 sp1C;
        u8 reserved20[0x4];
        s32 sp24;
        u8 reserved28[0x6];
        u16 sp2E;
        u8 reserved30[0x4];
        s32 sp34;
    } local;
    f32 temp_f20;
    f32 temp_f4;
    f32 temp_f6;
    f32 var_f22;
    s16 *temp_v0;
    s16 temp_s0;
    s32 temp_a2;
    s32 var_fp;
    s32 var_s4;
    s32 var_v0;
    u16 temp_s3_2;
    u16 var_s6;
    u16 var_s7;
    u8 temp_s3;
    void *temp_a0;
    void *temp_s0_2;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;

    temp_v1 = (*(void **)((u8 *)(arg0) + 0));
    temp_s3 = (*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 8))) + 0x359));
    temp_a2 = temp_v1 + 0x30;
    local.sp24 = temp_a2;
    local.sp2E = (*(u16 *)((u8 *)(temp_v1) + 0x4E));
    if ((temp_s3 != 0xFF) && ((*(f32 *)((u8 *)(unitFindPairing((*(s16 *)((u8 *)(arg0) + 0x18)), temp_s3)) + 8)) < D_800746C8)) {
        (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1AA)) = (u16) temp_s3;
        return -1;
    }
    var_s6 = 0xFF;
    var_f22 = D_auto_800746CC;
    temp_a0 = (*(void **)((u8 *)(arg0) + 8));
    var_s7 = 0xFF;
    local.sp34 = 0;
    if ((*(s32 *)((u8 *)(temp_a0) + 0xB4)) == 1) {
        local.sp34 = (*(s32 *)((u8 *)(temp_a0) + 0xC4));
    }
    var_s4 = 0;
    var_fp = 0;
    if (local.sp2E != 0) {
        do {
            temp_v0 = ((var_s4 & 0xFFFF) * 2) + local.sp24;
            temp_s0 = *temp_v0;
            temp_s3_2 = (u16) *temp_v0;
            temp_v0_2 = unitFindPairing((*(s16 *)((u8 *)(arg0) + 0x18)), (u8) temp_s0);
            if (((*(u8 *)((u8 *)(temp_v0_2) + 4)) != 0) && ((*(f32 *)((u8 *)(temp_v0_2) + 8)) < var_f22)) {
                temp_v0_3 = unitGetRecord(temp_s0);
                temp_s0_2 = (*(void **)((u8 *)(arg0) + 8));
                temp_f4 = (*(f32 *)((u8 *)(temp_s0_2) + 0x4D4));
                local.sp14 = temp_f4;
                temp_f6 = (*(f32 *)((u8 *)(temp_s0_2) + 0x4D0));
                local.sp10 = temp_f6;
                local.sp1C = temp_f4 + ((*(f32 *)((u8 *)(temp_s0_2) + 0x4DC)) * (*(f32 *)((u8 *)(temp_s0_2) + 0x4E0)));
                local.sp18 = temp_f6 + ((*(f32 *)((u8 *)(temp_s0_2) + 0x4D8)) * (*(f32 *)((u8 *)(temp_s0_2) + 0x4E0)));
                temp_f20 = unitDistanceToPoint(temp_v0_3, &local.sp10);
                var_v0 = 1;
                if (!((temp_f20 + unitDistanceToPoint(temp_v0_3, &local.sp18)) < ((*(f32 *)((u8 *)(temp_s0_2) + 0x4E0)) * D_auto_800746D0))) {
                    var_v0 = 0;
                }
                if (temp_v0_3 == local.sp34) {
                    var_s7 = 0xFF;
                    if (var_v0 != 0) {
                        var_s7 = temp_s3_2;
                    }
                } else if (var_v0 != 0) {
                    var_fp = 1;
                    var_s6 = temp_s3_2;
                    var_f22 = (*(f32 *)((u8 *)(temp_v0_2) + 8));
                }
            }
            var_s4 += 1;
        } while ((u32) (var_s4 & 0xFFFF) < local.sp2E);
    }
    if (var_fp != 0) {
        (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1AA)) = var_s6;
    } else {
        (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1AA)) = var_s7;
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", func_800E6D58);
#endif
#include "shared/bt_span_1000_code_800E5328.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800E9538.h"

s32 func_800E6FA0(void) {
    return -1;
}

s32 func_800E6FA8(void) {
    return -1;
}

s32 func_800E6FB0(struct ResetState *arg0) {
    func_800E986C(arg0->unit, 0x1003, 0);
    return -1;
}

#include "game/sys_80076000.h"

s32 func_800E6FD8(struct ResetState *context) {
    func_800E9E5C(context);
    return -1;
}

#ifdef NON_MATCHING
s32 aiSetObjective(struct ResetState *context) {
    PlayerRecord *player = context->owner;
    u16 index = (u32)context->params[0];

    player->objectiveId = index >= 5 ? 0xFF : index;
    return -1;
}
#else
INCLUDE_ASM("span_1000", aiSetObjective);
#endif
#ifdef NON_MATCHING
#include "shared/bt_player.h"

s32 func_800E7064(struct ResetState *context) {
    PlayerRecord *player = context->owner;

    switch (context->field40) {
    case 0:
        player->railSpeed = player->railSpeedTuning;
        break;
    case 1:
        player->railSpeed = context->params[0] * 100.0f;
        break;
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", func_800E7064);
#endif

s32 func_800E70B0(struct ResetState *context) {
    u8 *owner = context->owner;

    owner[0x1A4] = owner[0x1A5];
    return -1;
}

s32 func_800E70C4(struct ResetState *context) {
    u8 *owner = context->owner;

    owner[0x1A4] = !owner[0x1A5];
    return -1;
}
#ifdef NON_MATCHING
s32 func_800E70DC(struct ResetState *context) {
    PlayerRecord *player = context->owner;
    s32 start = (s32)context->params[0];
    s32 range = (s32)context->params[1] - start;
    s32 first = start + func_8007B1DC();
    f32 offset = (f32)range * func_800F3880(D_800746DC);

    player->timerRange[0] = first;
    player->timerRange[1] = first + func_8007B1EC(offset);
    return -1;
}
#else
INCLUDE_ASM("span_1000", func_800E70DC);
#endif
#ifdef NON_MATCHING
s32 func_800E7168(struct ResetState *context, s32 action) {
    f32 var_f20;
    s32 temp_v1;
    s32 var_v0;
    u8 var_v0_2;
    void *temp_a0;
    void *temp_v0;
    void *temp_v1_2;
    void *temp_v1_3;

    var_v0 = func_8007AAA0() < 2;
    if (var_v0 != 0) {
        temp_v1 = context->field40;
        switch (temp_v1) {
        case 0:
            if (action != 3) {
                if ((u32) action < 4U) {
                    var_v0_2 = 0;
                    if (action != 2) {

                    } else {
                        var_v0_2 = (*(u8 *)((u8 *)(func_8007AAF4()) + 0x216));
                    }
                } else {
                    var_v0_2 = 0;
                    if (action == 8) {
                        var_v0_2 = (*(u8 *)((u8 *)(func_8007AAF4()) + 0x214));
                    }
                }
            } else {
                var_v0_2 = (*(u8 *)((u8 *)(func_8007AAF4()) + 0x215));
            }
            var_f20 = (f32) var_v0_2 / D_800746E0;
            break;
        case 1:
            var_f20 = context->params[0];
            break;
        default:
            var_f20 = 0.0f;
            break;
        }
        var_v0 = 8;
        if (func_800F3880(D_auto_800746E4) < var_f20) {
            if (action != 8) {
                temp_v1_2 = (action * 2) + context->unit;
                (*(u16 *)((u8 *)(temp_v1_2) + 0x480)) = (u16) ((*(u16 *)((u8 *)(temp_v1_2) + 0x480)) + 4);
                temp_v0 = context->unit;
                (*(s32 *)((u8 *)(temp_v0) + 0x474)) = action;
                return (s32) temp_v0;
            }
            temp_v1_3 = context->unit;
            var_v0 = (*(s32 *)((u8 *)(temp_v1_3) + 0x4FC));
            if (var_v0 == 0) {
                (*(s32 *)((u8 *)(context->unit) + 0x4FC)) = func_800F2044((s32) (*(f32 *)((u8 *)(temp_v1_3) + 0x24)), (s32) (*(f32 *)((u8 *)(temp_v1_3) + 0x2C)), (*(u8 *)((u8 *)(temp_v1_3) + 4)), 0x64, (*(s32 *)((u8 *)(temp_v1_3) + 0x504)));
                temp_a0 = context->unit;
                var_v0 = (*(s32 *)((u8 *)(temp_a0) + 0x4FC));
                if (var_v0 != 0) {
                    var_v0 = (*(s32 *)((u8 *)(var_v0) + 4));
                    (*(s32 *)((u8 *)(temp_a0) + 0x500)) = var_v0;
                }
            }

            return var_v0;
        }

        return var_v0;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800E7168);
#endif
#include "game/sys_80076000.h"
#include "span_1000/code_800E9538.h"

s32 func_800E72FC(struct ResetState *arg0) {
    func_80099D90(arg0->unit, 0);
    return -1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800E9538.h"

s32 func_800E7320(struct ResetState *arg0) {
    func_800E7168(arg0, 8);
    return -1;
}

s32 func_800E7340(struct ResetState *arg0) {
    func_800E7168(arg0, 3);
    return -1;
}

s32 func_800E7360(struct ResetState *arg0) {
    func_800E7168(arg0, 2);
    return -1;
}


s32 func_800E7380(struct ResetState *context) {
    u8 *state = context->selection;

    state[0x2BA] = 1;
    return -1;
}

s32 func_800E7394(struct ResetState *context) {
    u8 *state = context->selection;

    state[0x2BA] = 0;
    return -1;
}
s32 func_800E73A4(struct ResetState *arg0) {
    void *temp_v0;

    temp_v0 = (*(void **)((u8 *)(arg0->unit) + 0x4FC));
    if (temp_v0 != NULL) {
        (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0;
    }
    return -1;
}
#include "game/sys_80076000.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_unit.h"
#include "shared/bt_span_1000_code_8007A470.h"

s32 func_800E73BC(struct ResetState *arg0) {
    func_800E4494(arg0->unit);
    return -1;
}

s32 func_800E73E0(struct ResetState *context) {
    f32 amount = context->params[0];
    s32 now = func_8007B1DC();
    s32 delay = (amount * D_800746E8) / D_800746EC;
    CombatUnit *unit = context->unit;
    unit->deadline = now + delay;
    return -1;
}

s32 func_800E7448(struct ResetState *context) {
    CombatUnit *unit = context->unit;
    unit->deadline = 0;
    return -1;
}

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
s32 func_800E7458(struct ResetState *context) {
    CombatUnit *unit = context->unit;
    unit->threshold = unit->health - 1;
    return -1;
}

s32 func_800E7470(struct ResetState *context) {
    CombatUnit *unit = context->unit;
    unit->threshold = unit->health / 2;
    return -1;
}

#ifdef NON_MATCHING
s32 aiSetHealthThreshold(struct ResetState *context) {
    CombatUnit *unit;

    f32 low = context->params[0];
    f32 range = context->params[1] - low;
    f32 factor = low + range * (1.0f - aiEvaluateScore(context, 0x1000));

    unit = context->unit;
    if (unit->health > 1000) {
        unit->threshold = 1000;
    } else {
        unit->threshold = (u16)(unit->health * factor);
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", aiSetHealthThreshold);
#endif

#ifdef NON_MATCHING
s32 aiSetMaxHealthThreshold(struct ResetState *context) {
    CombatUnit *unit;
    f32 health;

    unit = context->unit;
    health = unit->maxHealth;
    if (health > 1000.0f) {
        health = 1000.0f;
    }
    unit->threshold = (u16)(health * context->params[0]);
    return -1;
}
#else
INCLUDE_ASM("span_1000", aiSetMaxHealthThreshold);
#endif

#ifdef NON_MATCHING
s32 func_800E75D4(struct ResetState *context) {
    CombatUnit *unit;

    unit = context->unit;
    unit->status = (u16)(context->params[0] * 1800.0f);
    return -1;
}
#else
INCLUDE_ASM("span_1000", func_800E75D4);
#endif

#ifdef NON_MATCHING
s32 func_800E7628(struct ResetState *context) {
    CombatUnit *unit;

    f32 low = context->params[0];
    f32 range = context->params[1] - low;
    f32 factor = low + range * (1.0f - aiEvaluateScore(context, 0x1000));

    unit = context->unit;
    unit->status = (u16)(factor * 1800.0f);
    return -1;
}
#else
INCLUDE_ASM("span_1000", func_800E7628);
#endif
