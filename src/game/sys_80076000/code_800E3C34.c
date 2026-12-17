#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "game/ai_commands.h"
#include "span_1000/code_800E21E4.h"
#include "shared/bt_span_1000_code_800E9B9C.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
s32 func_800E3C34(void *arg0, void *arg1, s32 arg2) {
    struct {
        s32 sp18;
        u8 reserved1C[0x1FC];
        f32 sp218;
        f32 sp21C;
    } local;
    s32 var_v0;

    if (arg1 != NULL) {
        var_v0 = 0;
        if ((*(s32 *)((u8 *)(arg1) + 8)) == 0x1B) {
            if ((*(s16 *)((u8 *)(arg1) + 0x2C)) <= 0) {
                return 0;
            }
            if ((arg2 != 0) && ((*(s32 *)((u8 *)(arg1) + 4)) != arg2)) {
                goto block_7;
            }
            local.sp21C = (*(f32 *)((u8 *)(arg0) + 0x24));
            local.sp218 = (*(f32 *)((u8 *)(arg0) + 0x2C));
            func_800DDCA4(&local.sp18);
            func_800DE1B4(&local.sp18, ((*(u16 *)((u8 *)(arg0) + 0x346)) * 3) & 0xFFFF);
            var_v0 = (func_800DE664(&local.sp18, &local.sp218, arg1 + 0x1C, 1, 0) & 0xFFFF) != 0;

            return var_v0;
        }
        return var_v0;
    }
block_7:
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_800E3C34);
#endif
#ifdef NON_MATCHING
f32 func_800E925C(CombatUnit *);
extern f32 D_80074630;
extern f32 D_auto_80074634;

s16 func_800E3CF0(AiUnitContext *context, f32 *weights, s32 *tracking) {
    CombatUnit *unit = context->unit;
    AiGroup *group;
    CombatUnit *candidate;
    UnitPairing *pair;
    f32 best, score;
    s16 selected = 0xFF;
    s16 id;
    u16 i;

    if (tracking) {
        if (func_800E3C34(unit, unit->tracked, 0)) {
            *tracking = 1;
            return 0xFF;
        }
        *tracking = 0;
        unit->tracked = NULL;
        unit->tracking = 0;
    }
    group = &context->team->allies;
    best = weights[0] - D_80074630;
    for (i = 0; i < group->unitCount; i++) {
        id = group->unitIds[i];
        candidate = unitGetRecord(id);
        if (!candidate->visible) continue;
        pair = unitFindPairing(context->unitId, id);
        score = 0.0f;
        if (pair->flags[1] && func_8009FB8C(candidate)) score += weights[1];
        score += weights[2] * func_800E925C(candidate);
        if (candidate->value350 == 1) score += weights[4];
        if (candidate->flags & 4) score += weights[3];
        score += weights[5] * pair->value * D_auto_80074634;
        if ((candidate->flags & 4) && !context->player->isAi) score = 0.0f;
        if (score > best) {
            selected = id;
            best = score;
        }
    }
    if (selected == 0xFF && tracking && !*tracking) {
        func_800E986C(unit, 0x1002, 0.0f);
    }
    return selected;
}
#else
INCLUDE_ASM("span_1000", func_800E3CF0);
#endif
#ifdef NON_MATCHING
s16 func_800E3F90(void *arg0) {
    f32 var_f20;
    s16 temp_s0;
    s16 temp_s4;
    s16 var_s5;
    s32 var_s3;
    s32 var_v0;
    u16 temp_a1;
    void *temp_v0;
    void *temp_v0_2;

    var_s5 = 0xFF;
    temp_v0 = (*(void **)((u8 *)(arg0) + 0));
    var_f20 = D_80074638;
    var_s3 = 0;
    temp_a1 = (*(u16 *)((u8 *)(temp_v0) + 0x26));
    if (temp_a1 != 0) {
        temp_s4 = (s16) (*(u16 *)((u8 *)(arg0) + 0x18));
        var_v0 = 0 & 0xFFFF;
        do {
            temp_s0 = *(s16 *)((var_v0 * 2) + (temp_v0 + 8));
            if (temp_s4 != temp_s0) {
                temp_v0_2 = unitFindPairing(temp_s4, temp_s0);
                if (((*(f32 *)((u8 *)(temp_v0_2) + 8)) < var_f20) && ((*(u8 *)((u8 *)(unitGetRecord(temp_s0)) + 1)) != 0)) {
                    var_s5 = temp_s0;
                    var_f20 = (*(f32 *)((u8 *)(temp_v0_2) + 8));
                }
            }
            var_s3 += 1;
            var_v0 = var_s3 & 0xFFFF;
        } while ((u32) (var_s3 & 0xFFFF) < temp_a1);
    }
    return var_s5;
}
#else
INCLUDE_ASM("span_1000", func_800E3F90);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800E21E4.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800E4094(s16 unitId) {
    s16 other;

    for (other = 0; other < 20; other++) {
        if (unitId != other) {
            func_800E566C(unitFindPairing(unitId, other));
        }
    }
}
#ifdef NON_MATCHING
void func_800E4104(s16 arg0, s32 arg1, s8 arg2) {
    struct {
        f32 sp18;
        f32 sp1C;
        u8 reserved20[0x48];
        s32 sp68;
        u8 reserved6C[0x4];
    } local;
    CombatUnit *temp_v0;
    PlayerRecord *temp_s0_3;
    PlayerRecord *temp_s3;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f24_2;
    s32 temp_v0_2;
    s32 var_v0;
    s32 var_v1;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s1;

    temp_v0 = unitGetRecord(arg0);
    temp_s1 = temp_v0 + 0x9C;
    temp_s3 = playerGetRecord((u16) temp_v0->player);
    temp_v0->value350 = 3;
    temp_v0->value40A = 0x10;
    temp_s0 = temp_s1 + 0x30;
    temp_v0->state = 0;
    (*(s32 *)((u8 *)(temp_s1) + 4)) = 0;
    (*(s32 *)((u8 *)(temp_s1) + 0x18)) = 0;
    (*(s32 *)((u8 *)(temp_s1) + 0x1C)) = 0;
    func_800EA1B0(temp_s0);
    if (temp_v0->flags & 0x8000) {
        func_800EA1B8(temp_s0, 0x1C);
    }
    var_v1 = 0;
    var_v0 = 0 & 0xFFFF;
    do {
        (*(s32 *)((u8 *)(((var_v0 * 4) + temp_s1)) + 0x70)) = 0;
        var_v1 += 1;
        var_v0 = var_v1 & 0xFFFF;
    } while ((u32) (var_v1 & 0xFFFF) < 0xAU);
    temp_f24 = temp_s3->aggressiveness;
    temp_f20 = D_8007463C;
    temp_s0_2 = temp_s1 + 0x98;
    temp_f22 = D_auto_80074640;
    (*(f32 *)((u8 *)(temp_s1) + 0x70)) = (f32) ((temp_f24 * temp_f20) + (func_800F3940() * temp_f22));
    temp_f24_2 = temp_s3->intelligence;
    (*(f32 *)((u8 *)(temp_s1) + 0x74)) = (f32) ((temp_f24_2 * temp_f20) + (func_800F3940() * temp_f22));
    func_800DDCA4(temp_s0_2);
    func_800E1EE0(temp_s1 + 0x298);
    local.sp1C = temp_v0->position[0];
    local.sp18 = temp_v0->position[0];
    (*(s16 *)((u8 *)(temp_s1) + 0x2AA)) = func_800DE3EC(temp_s0_2, &local.sp18);
    historyTruncate(temp_s0_2, 0U);
    (*(s32 *)((u8 *)(temp_s1) + 0x2B0)) = 0;
    (*(s8 *)((u8 *)(temp_s1) + 0x2B5)) = 0;
    (*(s8 *)((u8 *)(temp_s1) + 0x2B8)) = (s8) arg0;
    (*(s8 *)((u8 *)(temp_s1) + 0x2B9)) = 0;
    (*(s8 *)((u8 *)(temp_s1) + 0x2BA)) = 1;
    if (!(temp_v0->flags & 4)) {
        (*(s8 *)((u8 *)(temp_s1) + 0x2BB)) = arg2;
    } else {
        (*(s8 *)((u8 *)(temp_s1) + 0x2BB)) = 0;
        temp_s0_3 = playerGetRecord((u16) temp_v0->player);
        func_800E28DC(temp_v0, temp_v0 + 0x4D0, NULL, &local.sp68, 0);
        temp_s0_3->value1A5 = local.sp68 <= 0x7FFF;
    }
    (*(s8 *)((u8 *)(temp_s1) + 0x2BD)) = 0xFF;
    (*(s8 *)((u8 *)(temp_s1) + 0x2BE)) = 1;
    (*(s8 *)((u8 *)(temp_s1) + 0x2BC)) = 0;
    (*(s8 *)((u8 *)(temp_s1) + 0x2BF)) = 0;
    (*(s16 *)((u8 *)(temp_s1) + 0x2C0)) = 0;
    (*(s16 *)((u8 *)(temp_s1) + 0x2C2)) = 0x546;
    temp_v0_2 = func_8007B1DC();
    (*(s32 *)((u8 *)(temp_s1) + 0x2C4)) = 0;
    (*(s32 *)((u8 *)(temp_s1) + 0x2C8)) = temp_v0_2;
    (*(s32 *)((u8 *)(temp_s1) + 0x2CC)) = temp_v0_2;
    (*(s32 *)((u8 *)(temp_s1) + 0x2D0)) = 0;
    func_800E4344(temp_v0, arg1);
    func_800E4A38();
}
#else
INCLUDE_ASM("span_1000", func_800E4104);
#endif
#include "span_1000/code_80097038.h"
#include "shared/bt_unit.h"
static inline s16 find_unit_member_id(CombatUnit *unit) {
    s16 i;
    s32 base;

    base = unit->player * 5;
    for (i = base; i < base + 5; i++) {
        if (unit == unitGetRecord(i)) {
            return i;
        }
    }
    return 0xFF;
}
static inline void set_unit_mode(CombatUnit *unit, u8 mode) {
    Unknown800E26DC_2 context;
    s32 previous;

    previous = unit->value350;
    unit->value350 = mode;
    if (mode == 2) {
        unit->value40A = 0x80;
        if (previous == 1 && !(unit->flags & 4)) {
            func_800E9894(&context, find_unit_member_id(unit));
            func_800EA1FC(&context, 0);
            func_800EA1B8(context.value10, 0xB);
        }
    } else {
        unit->value40A = 0x10;
    }
}

void func_800E4344(CombatUnit *unit, s32 engaged) {
    if (unit->visible) {
        if (engaged) {
            set_unit_mode(unit, 2);
        } else {
            set_unit_mode(unit, 1);
        }
    } else {
        set_unit_mode(unit, 0);
    }
}
#ifdef NON_MATCHING
#include "shared/bt_externs.h"

void func_800E445C(CombatUnit *unit) {
    func_800E4344(unit, 0);
    unit->value350 = 0;
    unit->value40A = 16;
}
#else
INCLUDE_ASM("span_1000", func_800E445C);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "shared/bt_unit.h"
#include "span_1000/code_8007EBA0.h"
void func_800E4494(CombatUnit *unit)
{
    PlayerRecord *entity;
    u16 count;

    func_800983E0(unit, 10000, unit->player, 0);
    entity = playerGetRecord(unit->player);
    count = entity->killCount;
    if (count < 10000) {
        entity->killCount = count + 1;
    }
}

void func_800E44EC(Unknown800E44EC_raw0 *arg0, Unknown800E44EC_raw1 *arg1) {
    u16 temp_v1;
    u8 var_a0;
    Unknown800E44EC_raw2 *temp_v0;

    if ((arg0->value98) != 0) {
        func_800983E0(arg1, 0x2710, (arg1->value04), 0);
        var_a0 = (arg1->value04);
        goto block_4;
    }
    if ((arg1->value98) != 0) {
        func_800983E0(arg0, 0x2710, (arg0->value04), 0);
        var_a0 = (arg0->value04);
block_4:
        temp_v0 = playerGetRecord(var_a0);
        temp_v1 = (temp_v0->value1AC);
        if (temp_v1 < 0x2710U) {
            (temp_v0->value1AC) = (u16) (temp_v1 + 1);
        }
    }
}
void func_800E4584(Unknown800E4584_1 *first, Unknown800E4584_1 *second)
{
    Unknown800A5D5C *record;
    u8 entityId;
    Unknown800E4584 *contact = &second->value9C;

    if (first->value9C.value00 == 8 && first->value9C.value14 == second) {
        first->value9C.value11 = 1;
    } else if (contact->value00 == 8 && contact->value14 == first) {
        contact->value11 = 1;
    }

    if (first->value98 != 0) {
        func_800983E0(second, 10000, second->value04, 0);
        entityId = second->value04;
    } else if (second->value98 != 0) {
        func_800983E0(first, 10000, first->value04, 0);
        entityId = first->value04;
    } else {
        return;
    }

    record = playerGetRecord(entityId);
    if (record->value1AC < 10000) {
        record->value1AC++;
    }
}
#ifdef NON_MATCHING
extern void func_800A2DC0(void *);

void func_800E4660(CombatUnit *unit, void *effect, s32 unused, f32 *point) {
    struct Contact {
        u8 reserved[8];
        s32 kind;
        CombatUnit *unit;
    } *contact = effect;
    CombatUnit *other;
    CombatUnit *victim;
    PlayerRecord *player;
    s32 delta;
    s32 kind;

    if (unit->value350 == 1 || !effect) {
        return;
    }
    kind = contact->kind;
    if (kind == 0x1B) {
        func_800A2DC0(effect);
    } else if (kind == 0) {
        other = contact->unit;
        if (unit->value350 == 2) {
            if (other->value350 != 2) {
                unit->reserved351[0] = 60;
            } else if (playerGetRecord(unit->player)->team == playerGetRecord(other->player)->team) {
                if (unit->state == 8 && unit->reserved0B0 == (u32)other) {
                    *((u8 *)unit + 0xAD) = 1;
                } else if (other->state == 8 && other->reserved0B0 == (u32)unit) {
                    *((u8 *)other + 0xAD) = 1;
                }
                victim = unit->value98 ? other : (other->value98 ? unit : NULL);
                if (victim) {
                    func_800983E0(victim, 10000, victim->player, 0);
                    player = playerGetRecord(victim->player);
                    if (player->killCount < 10000) {
                        player->killCount++;
                    }
                }
            }
        } else if (other->value350 == 2) {
            other->reserved351[0] = 60;
        }
    } else {
        return;
    }
    func_800E28DC(unit, point, NULL, &delta, 0);
}
#else
INCLUDE_ASM("span_1000", func_800E4660);
#endif
#include "shared/bt_span_1000_code_800E3BC0.h"

/* func_800E480C -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void func_800E480C(void) {
}

              /* size 0x0 */

void func_800E4814(void) {

}

INCLUDE_DATA("span_1000", D_800E481C);
