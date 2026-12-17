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
    temp_f20 = func_800E1A20(arg1, &sp10[0]);
    temp_2 = temp_f20 + func_800E1A20(arg1, &sp10[2]);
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
INCLUDE_ASM("span_1000", func_800E6D58);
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

INCLUDE_ASM("span_1000", func_800E6FF8);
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
INCLUDE_ASM("span_1000", func_800E70DC);
INCLUDE_ASM("span_1000", func_800E7168);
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
INCLUDE_ASM("span_1000", func_800E73A4);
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
    f32 factor = low + range * (1.0f - func_800E9720(context, 0x1000));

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
    f32 factor = low + range * (1.0f - func_800E9720(context, 0x1000));

    unit = context->unit;
    unit->status = (u16)(factor * 1800.0f);
    return -1;
}
#else
INCLUDE_ASM("span_1000", func_800E7628);
#endif
