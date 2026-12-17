#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "span_1000/code_8008F4EC.h"
#include "game/ai_commands.h"
#include "span_1000/code_800E21E4.h"
#include <ultra64.h>
#include "game/ai_commands.h"
#include "game/mapped_calls.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007A470.h"
#include "shared/bt_span_1000_code_800E21E4.h"
#include "span_1000/code_80097038.h"

#include "include_asm.h"

#ifdef NON_MATCHING
UnitPairing *unitFindPairing(s32 first, s32 second) {
    u8 index;

    first = (s16)first;
    second = (s16)second;
    if (first < second) {
        index = D_auto_8033B450[first][second];
    } else if (second < first) {
        index = D_auto_8033B450[second][first];
    } else {
        return NULL;
    }
    return &D_8033AAE8[index];
}
#else
INCLUDE_ASM("span_1000", unitFindPairing);
#endif
#ifdef NON_MATCHING
static void unitAddPairing(s16 a, s16 b, u8 connected) {
    s16 first = a < b ? a : b;
    s16 second = a < b ? b : a;
    u8 *index = &D_auto_8033B450[first][second];

    if (*index == 0xFF) {
        *index = D_8033B448;
        func_800E5688(&D_8033AAE8[*index], first, second, connected);
        D_8033B448++;
    }
}

void func_800E5328(u16 teamCount, AiTeam *teams) {
    CombatUnit *unit;
    AiGroup *own, *allies;
    s32 i, j, team;

    D_auto_8033B5E0 = 0;
    D_8033B448 = 0;
    for (i = 0; i < 20; i++) {
        unit = unitGetRecord(i);
        unit->value354 = i;
    }
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            D_auto_8033B450[i][j] = 0xFF;
        }
    }
    for (team = 0; team < teamCount; team++) {
        own = &teams[team].own;
        allies = &teams[team].allies;
        for (i = 0; i < own->unitCount; i++) {
            for (j = 0; j < own->unitCount; j++) {
                if (i != j) {
                    unitAddPairing(own->unitIds[i], own->unitIds[j], 1);
                }
            }
        }
        for (i = 0; i < own->unitCount; i++) {
            for (j = 0; j < allies->unitCount; j++) {
                unitAddPairing(own->unitIds[i], allies->unitIds[j], 0);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800E5328);
#endif
#include "shared/bt_span_1000_code_800E5328.h"
#include <ultra64.h>
#include "span_1000/code_800E5328.h"
#include "game/sys_80076000.h"

struct Rec;



/* Clears five bytes and one word of a record: the bytes at 0x4..0x7, the word at
 * 0x8, and last the byte at 0x3.
 * sb fixes 0x3..0x7 as single bytes and sw fixes 0x8 as a 32-bit field. */



void func_800E566C(struct Rec *r) {
    r->b = 0;
    r->c = 0;
    r->d = 0;
    r->e = 0;
    r->f = 0;
    r->a = 0;
}

void func_800E5688(UnitPairing *pair, u8 first, u8 second, u8 connected)
{
    pair->first = first;
    pair->second = second;
    pair->connected = connected;
    pair->flags[0] = 0;
    pair->flags[1] = 0;
    pair->flags[2] = 0;
    pair->flags[3] = 0;
    pair->value = 0;
    pair->state = 0;
}

#ifdef NON_MATCHING
void func_800E1F14(s16, s16, f32);
extern f32 D_80074650;
extern f32 D_auto_80074654;

void func_800E56B0(void *pairing) {
    UnitPairing *pair = pairing;
    CombatUnit *first = unitGetRecord(pair->first);
    CombatUnit *second = unitGetRecord(pair->second);
    u8 previous = pair->flags[1];
    f32 a[2], b[2];
    f32 distance, targets, toFirst, toSecond;
    u32 path[128];
    s32 reverse;

    pair->flags[0] = pair->flags[1] = pair->flags[2] = pair->flags[3] = 0;
    pair->value = 0.0f;
    pair->state = 0;
    if (!first->visible || !second->visible) return;
    a[0] = first->position[2];
    a[1] = first->position[0];
    b[0] = second->position[2];
    b[1] = second->position[0];
    distance = func_800E0C8C(a, b);
    pair->value = distance;
    pair->flags[0] = 1;
    pair->flags[2] = distance < func_800DDC68();
    if (!pair->flags[2]) return;
    if (!pair->connected) {
        func_800DDCA4((struct InlineBuffer *)path);
        pair->flags[1] = (u16)func_800DE664(path, a, b, 1, 0) != 0;
        return;
    }

    if (!first->target || !second->target) {
        if (distance > D_80074650 || !func_800E3460(first) || !func_800E3460(second)) return;
        if ((first->flags | second->flags) & 4) return;
        if (!first->target && !second->target) return;
        reverse = first->target != NULL;
    } else {
        targets = func_800E0C8C(first->target, second->target);
        toSecond = func_800E0C8C(a, second->target);
        toFirst = func_800E0C8C(b, first->target);
        if (!func_800E3460(first) || !func_800E3460(second)) return;
        if ((first->flags | second->flags) & 4) return;
        if (targets > D_auto_80074654 && toSecond > D_auto_80074654 &&
            toFirst > D_auto_80074654 && (!previous || distance > D_auto_80074654)) return;
        pair->flags[1] = 1;
        if (!first->value34A || !second->value34A) return;
        if (second->state == 8 && ((CombatUnit *)second->reserved0B0)->value98) {
            reverse = 0;
        } else if (first->state == 8 && ((CombatUnit *)first->reserved0B0)->value98) {
            reverse = 1;
        } else {
            reverse = !second->value98 && (first->value98 || toSecond < toFirst);
        }
    }
    if (reverse) func_800E1F14(pair->second, pair->first, distance);
    else func_800E1F14(pair->first, pair->second, distance);
}
#else
INCLUDE_ASM("span_1000", func_800E56B0);
#endif

typedef struct Record800E5A70A {
    u8 reserved00[0x364];
    s32 value364;
} Record800E5A70A;

void func_800E5A70(void *arg0, s32 arg1) {
    Record800E5A70A *arg0Record = arg0;
    if (arg1 != 0) {
        func_800E986C(arg0, 0x1002U, 1.0f);
        arg0Record->value364 = func_8007B1DC();
    }
}

#ifdef NON_MATCHING
typedef struct Record800E5AB0A {
    u8 reserved00[0x1];
    u8 value01;
    u8 reserved02[0x34A];
    void *value34C;
    u8 reserved350[0x8];
    u8 value358;
    u8 reserved359[0xB];
    s32 value364;
} Record800E5AB0A;

typedef struct Record800E5AB0B {
    u8 reserved00[0x8];
    s32 value08;
} Record800E5AB0B;

typedef struct Record800E5AB0C {
    u8 reserved00[0x2E];
    u16 value2E;
} Record800E5AB0C;

void func_800E5AB0(void) {
    s16 temp_v0;
    s16 var_s1;
    s32 var_a0;
    s32 var_v1;
    Record800E5AB0A *temp_v0_2;
    Record800E5AB0B *temp_v1;
    Record800E5AB0C *var_v0;

    var_s1 = 0;
    var_a0 = 0 << 0x10;
    do {
        temp_v0_2 = unitGetRecord(var_a0 >> 0x10);
        if (temp_v0_2->value01 != 0) {
            temp_v1 = temp_v0_2->value34C;
            var_v0 = NULL;
            if (temp_v1 != NULL) {
                var_v0 = NULL;
                if (temp_v1->value08 == 0x1B) {
                    var_v0 = temp_v1;
                }
            }
            var_v1 = 0;
            if (var_v0 != NULL) {
                var_v1 = var_v0->value2E == var_s1;
            }
            if (var_v1 != temp_v0_2->value358) {
                if (var_v1 != 0) {
                    func_800E986C(temp_v0_2, 0x1002U, 1.0f);
                    temp_v0_2->value364 = func_8007B1DC();
                    temp_v0_2->value358 = 1U;
                } else {
                    temp_v0_2->value34C = NULL;
                    temp_v0_2->value358 = 0U;
                }
            }
        }
        temp_v0 = var_s1 + 1;
        var_s1 = temp_v0;
        var_a0 = var_s1 << 0x10;
    } while (temp_v0 < 0x14);
}
#else
INCLUDE_ASM("span_1000", func_800E5AB0);
#endif

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007A470.h"
#include "shared/bt_span_1000_code_800E5328.h"
#include "shared/bt_unit.h"



static inline void clear_unit_pairing(UnitPairing *p) {
    p->flags[0] = 0;
    p->flags[1] = 0;
    p->flags[2] = 0;
    p->flags[3] = 0;
    p->value = 0;
    p->state = 0;
}
static inline void restart_paired_unit(CombatUnit *unit) {
    func_800E986C(unit, 0x1002, 1.0f);
    unit->startTick = func_8007B1DC();
}
void func_800E5BA0(s32 arg0, s32 arg1) {
    s16 i;
    u16 j;

    if (arg0 != 0) {
        i = 0;
        do {
            CombatUnit *unit = unitGetRecord(i);
            if (unit->visible != 0) {
                unit->value34A = 1;
            }
            i++;
        } while (i < 20);
    }
    if (arg1 != 0) {
        i = 0;
        do {
            func_800E986C(unitGetRecord(i), 0x1002, 0);
            i++;
        } while (i < 20);
    }
    j = 0;
    if (D_8033B448 != 0) {
        do {
            UnitPairing *p = &D_8033AAE8[j];
            if (p->connected != 0) {
                if (arg0 != 0) {
                    func_800E56B0(p);
                }
            } else if (arg1 != 0) {
                CombatUnit *a = unitGetRecord(p->first);
                CombatUnit *b = unitGetRecord(p->second);
                if (a->visible == 0) {
                    clear_unit_pairing(p);
                } else if (((a->flags & 4) && (b->flags & 4)) ||
                           (func_800E3470(a) != 0 && func_800E3470(b) != 0)) {
                    clear_unit_pairing(p);
                    p->flags[0] = 1;
                    p->flags[3] = 1;
                } else {
                    func_800E56B0(p);
                    if (p->flags[1] != 0) {
                        restart_paired_unit(a);
                        restart_paired_unit(b);
                    }
                }
            }
            j++;
        } while (j < D_8033B448);
    }
}

#ifdef NON_MATCHING
void func_800E5DE4(s32 id) {
    CombatUnit *unit = unitGetRecord((s16)id);
    AiGroup *group = &D_8033A980[playerGetRecord(unit->player)->team].own;
    f32 best = D_80074658;
    u8 nearest = 0xFF;
    UnitPairing *pair;
    s32 i;
    s16 other;

    for (i = 0; i < group->unitCount; i++) {
        other = group->unitIds[i];
        if (other != (s16)id) {
            pair = unitFindPairing(id, other);
            if (pair->flags[0] && pair->value < best) {
                best = pair->value;
                nearest = other;
            }
        }
    }
    unit->nearestMember = nearest;
}
#else
INCLUDE_ASM("span_1000", func_800E5DE4);
#endif
#include "shared/bt_unit.h"
#include "game/sys_80076000.h"
void func_800E5F30(CombatUnit *unit)
{
    f32 point[2];
    s32 flag;
    point[1] = unit->position[0];
    flag = 1;
    point[0] = unit->position[2];
    func_800E5FA8(unit, &unit->state, point, &flag,
        func_800E9880(unit, 0x1004), func_800E9880(unit, 0x1005));
}

#ifdef NON_MATCHING
s8 func_800DFA68(u8 *, f32 *, f32 *, CombatUnit *);
s32 func_800E031C(u8 *, f32 *, f32 *);
f32 func_800E1ED0();
s32 func_800E2058(CombatUnit *, void *);
s32 func_800E3C34(CombatUnit *, void *, void *);
#include "game/navigation_data.h"

void func_800E5FA8(CombatUnit *unit, void *command, f32 *point, s32 *flags, f32 *a, f32 *b) {
    struct {
        f32 sp10;
        f32 sp14;
        f32 sp18;
        f32 sp1C;
        u8 tail[32];
    } local;
    f32 *temp_s2;
    f32 *var_a1;
    f32 temp_f0;
    f32 temp_f22;
    f32 var_f20;
    s32 var_s3;
    u32 temp_v1;
    u8 var_a0;
    void *temp_s1;
    void *temp_s2_2;
    void *temp_v0;
    void *temp_v1_2;

    var_f20 = D_auto_80074660;
    var_s3 = 0;
    temp_f22 = func_800E1ED0() * D_8007465C;
    if (flags != NULL) {
        var_s3 = *flags;
    }
    temp_v1 = (*(u32 *)((u8 *)(command) + 0));
    switch (temp_v1) {
    case 4:
        temp_v0 = (*(void **)((u8 *)(command) + 0x10));
        if ((temp_v0 != NULL) && (var_a1 = command + 8, ((*(void **)((u8 *)(command) + 0x14)) == (*(s32 *)((u8 *)(temp_v0) + 4))))) {
            (*(f32 **)((u8 *)(command) + 4)) = var_a1;
block_11:
            var_f20 = func_800E0C8C(point, var_a1);
        } else {
block_31:
            func_800E3480((s32 *) command);
        }
        break;
    case 1:
        temp_s1 = (*(void **)((u8 *)(command) + 0x10));
        if (((*(u8 *)((u8 *)(temp_s1) + 1)) != 0) && ((*(u8 *)((u8 *)((*(void **)((u8 *)(command) + 0x14))) + 5)) != 0) && (func_8009FB8C(temp_s1) != 0)) {
            (*(f32 *)((u8 *)((*(f32 **)((u8 *)(command) + 4))) + 4)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x24));
            (*(f32 *)((u8 *)((*(f32 **)((u8 *)(command) + 4))) + 0)) = (*(f32 *)((u8 *)(temp_s1) + 0x2C));
            var_a1 = (*(f32 **)((u8 *)(command) + 4));
            goto block_11;
        }
        goto block_31;
    case 5:
        temp_v1_2 = (*(void **)((u8 *)(command) + 0x10));
        if ((*(u8 *)((u8 *)(temp_v1_2) + 1)) != 0) {
            if (var_s3 != 0) {
                local.sp14 = (*(f32 *)((u8 *)(temp_v1_2) + 0x24));
                local.sp10 = (*(f32 *)((u8 *)(temp_v1_2) + 0x2C));
                (*(s8 *)((u8 *)(unit) + 0x35B)) = func_800DFA68(unit->reserved134, point, &local.sp10, unit);
block_39:
                *flags = 0;
            }
block_40:
            var_f20 = (*(f32 *)((u8 *)(unit) + 0x33C));
        } else {
            goto block_31;
        }
        break;
    case 3:
        if (func_800E3C34(unit, (*(void **)((u8 *)(command) + 0x10)), (*(void **)((u8 *)(command) + 0x14))) == 0) {
            func_800E3480((s32 *) command);
            unit->tracked = NULL;
        }
        break;
    case 9:
        if ((*(f32 *)((u8 *)(unit) + 0x33C)) < D_auto_8007469C) {
            func_800E349C(unit);
        } else {
            func_800E2058(unit, command + 8);
            goto block_40;
        }
        break;
    case 8:
        func_800E360C(command);
        if (var_s3 != 0) {
            (*(s8 *)((u8 *)(unit) + 0x35B)) = func_800DFA68(unit->reserved134, point, command + 8, unit);
            goto block_39;
        }
        goto block_40;
    case 6:
    case 12:
        local.sp14 = unit->position[0];
        temp_s2 = command + 8;
        local.sp10 = unit->position[2];
        temp_f0 = func_800E0C8C(&local.sp10, temp_s2);
        if ((temp_f0 < D_auto_800746A0) && ((temp_f0 < D_auto_800746A4) || ((*(u16 *)((u8 *)(unit) + 0x13C)) == 1))) {
            func_800E2058(unit, NULL);
        } else if (var_s3 != 0) {
            (*(s8 *)((u8 *)(unit) + 0x35B)) = func_800DFA68(unit->reserved134, point, temp_s2, unit);
            goto block_39;
        }
        goto block_40;
    case 7:
        if (var_s3 != 0) {
            (*(s8 *)((u8 *)(unit) + 0x35B)) = func_800DFA68(unit->reserved134, point, command + 8, unit);
            goto block_39;
        }
        goto block_40;
    case 10:
        temp_s2_2 = (*(void **)((u8 *)(command) + 0x10));
        if ((*(u8 *)((u8 *)(temp_s2_2) + 1)) == 0) {
            goto block_31;
        }
        if ((u8) D_8033B44A != 0) {
            var_a0 = (*(u8 *)((u8 *)((*(void **)((u8 *)(command) + 0x14))) + 0));
        } else {
            var_a0 = (*(u8 *)((u8 *)((*(void **)((u8 *)(command) + 0x14))) + 1));
        }
        if (temp_s2_2 == unitGetRecord(var_a0)) {
            (*(f32 **)((u8 *)(command) + 4)) = NULL;
        } else {
            if (var_s3 != 0) {
                local.sp1C = (*(f32 *)((u8 *)(temp_s2_2) + 0x24));
                local.sp18 = (*(f32 *)((u8 *)(temp_s2_2) + 0x2C));
                func_800E031C(unit->reserved134, point, &local.sp18);
                goto block_39;
            }
            goto block_40;
        }
        break;
    }
    if (!(var_f20 <= temp_f22)) {
        *a = temp_f22 / var_f20;
    } else {
        *a = D_auto_800746A8;
    }
    *b = var_f20 / D_auto_800746AC;
}
#else
INCLUDE_ASM("span_1000", func_800E5FA8);
#endif
#include "shared/bt_unit.h"
#include "game/sys_80076000.h"
void func_800E6340(CombatUnit *unit, s32 *flags)
{
    f32 point[2];
    point[1] = unit->position[0];
    point[0] = unit->position[2];
    func_800E5FA8(unit, &unit->state, point, flags,
        func_800E9880(unit, 0x1004), func_800E9880(unit, 0x1005));
    func_800E5FA8(unit, &unit->secondaryState, point, 0,
        func_800E9880(unit, 0x1006), func_800E9880(unit, 0x1007));
}

#ifdef NON_MATCHING
void func_800E63F4(s32 unused0, s32 unused1, s32 *arg2) {
    struct {
        f32 sp18;
        f32 sp1C;
    } local;
    CombatUnit *temp_v0;
    f32 *temp_s0_2;
    f32 *temp_s0_3;
    f32 *temp_s0_5;
    f32 *temp_s0_6;
    s16 temp_a0;
    s16 var_s2;
    s16 var_v0_2;
    s32 temp_s0;
    s32 temp_s0_4;
    s32 temp_v1;
    s32 var_a0;
    s32 var_v0;

    var_s2 = 0;
    var_v0 = 0 << 0x10;
    do {
        temp_s0 = var_v0 >> 0x10;
        temp_v0 = unitGetRecord(temp_s0);
        if ((temp_v0->visible == 0) || (func_800E3470(temp_v0) != 0)) {
            var_v0_2 = var_s2 + 1;
            if (temp_s0 == D_801358B0) {
                D_801358B0 = (temp_s0 + 1) % 20;
                var_v0_2 = var_s2 + 1;
            }
        } else {
            if ((temp_s0 == D_801358B0) && (*arg2 != 0)) {
                local.sp1C = temp_v0->position[0];
                local.sp18 = temp_v0->position[2];
                temp_s0_2 = func_800E9880(temp_v0, 0x1004);
                func_800E5FA8(temp_v0, &temp_v0->state, &local.sp18, arg2, temp_s0_2, func_800E9880(temp_v0, 0x1005));
                temp_s0_3 = func_800E9880(temp_v0, 0x1006);
                func_800E5FA8(temp_v0, &temp_v0->secondaryState, &local.sp18, NULL, temp_s0_3, func_800E9880(temp_v0, 0x1007));
                temp_v1 = temp_v0->state;
                temp_a0 = (D_801358B0 + 1) % 20;
                D_801358B0 = temp_a0;
                if ((u32) temp_v1 < 0xAU) {
                    if ((u32) temp_v1 < 8U) {
                        temp_v0->value36C = 0;
                        goto block_18;
                    }
                    if (temp_v0->secondaryState != 0) {
                        goto block_12;
                    }
                    if (temp_v0->value36C == 0) {
                        temp_s0_4 = func_8007B1DC();
                        temp_v0->value36C = temp_s0_4 + func_8007B1EC(D_800746B0);
                        goto block_18;
                    }
                    if (temp_v0->value36C < func_8007B1DC()) {
                        func_800E4494(temp_v0);
                        var_a0 = var_s2 << 0x10;
                    } else {
                        goto block_18;
                    }
                } else {
block_12:
                    temp_v0->value36C = 0;
                    goto block_18;
                }
            } else {
                local.sp1C = temp_v0->position[0];
                local.sp18 = temp_v0->position[2];
                temp_s0_5 = func_800E9880(temp_v0, 0x1004);
                func_800E5FA8(temp_v0, &temp_v0->state, &local.sp18, NULL, temp_s0_5, func_800E9880(temp_v0, 0x1005));
                temp_s0_6 = func_800E9880(temp_v0, 0x1006);
                func_800E5FA8(temp_v0, &temp_v0->secondaryState, &local.sp18, NULL, temp_s0_6, func_800E9880(temp_v0, 0x1007));
block_18:
                var_a0 = var_s2 << 0x10;
            }
            func_800E5DE4(var_a0 >> 0x10);
            var_v0_2 = var_s2 + 1;
        }
        var_s2 = var_v0_2;
        var_v0 = var_s2 << 0x10;
    } while (var_v0_2 < 0x14);
}
#else
INCLUDE_ASM("span_1000", func_800E63F4);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_ai_team.h"
#include "span_1000/code_8008F4EC.h"

EffectKind11 *func_800E66BC(u16 id, AiTeam *arg)
{
    EffectKind11 *effect;

    if (func_800EC644() != 0) {
        return 0;
    }
    effect = func_8008AD10(1, 0xB, 0x10);
    if (effect == 0) {
        return 0;
    }
    func_800E5328(id, arg);
    D_8033B44A = 1;
    D_8033B44C = 0;
    D_8033AAE0 = 0;
    effect->active = 1;
    return effect;
}

#ifdef NON_MATCHING
void func_800E6754(void *arg0, s32 *arg1) {
    struct {
        s32 sp10;
        u8 reserved14[0x14];
    } local;
    s16 temp_v0;
    s16 var_s1;
    s16 var_v0_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_v1;
    void *temp_v0_2;
    void *temp_v1_2;
    void *var_v0;

    temp_v1 = (*(s32 *)((u8 *)(arg0) + 0xC));
    if (temp_v1 == 2) {
        *arg1 = temp_v1;
    }
    if (D_8033AAE0 > 0) {
        D_8033AAE0 -= 1;
    } else {
        D_8033AAE0 = 0x1F4;
        D_8033B44A = (u8) D_8033B44A == 0;
    }
    switch (D_auto_8033B5E0) {
    case 0:
        func_800E5BA0(1, 0);
block_29:
        D_auto_8033B5E0 = (u16) D_auto_8033B5E0 + 1;
        return;
    case 1:
        func_800E5BA0(0, 1);
        var_s1 = 0;
        var_a0 = 0 << 0x10;
        do {
            temp_v0_2 = unitGetRecord(var_a0 >> 0x10);
            if ((*(u8 *)((u8 *)(temp_v0_2) + 1)) != 0) {
                temp_v1_2 = (*(void **)((u8 *)(temp_v0_2) + 0x34C));
                var_v0 = NULL;
                if (temp_v1_2 != NULL) {
                    var_v0 = NULL;
                    if ((*(s32 *)((u8 *)(temp_v1_2) + 8)) == 0x1B) {
                        var_v0 = temp_v1_2;
                    }
                }
                var_v1 = 0;
                if (var_v0 != NULL) {
                    var_v1 = (*(u16 *)((u8 *)(var_v0) + 0x2E)) == var_s1;
                }
                if (var_v1 != (*(u8 *)((u8 *)(temp_v0_2) + 0x358))) {
                    if (var_v1 != 0) {
                        func_800E986C(temp_v0_2, 0x1002U, 1.0f);
                        (*(s32 *)((u8 *)(temp_v0_2) + 0x364)) = func_8007B1DC();
                        (*(u8 *)((u8 *)(temp_v0_2) + 0x358)) = 1U;
                    } else {
                        (*(void **)((u8 *)(temp_v0_2) + 0x34C)) = NULL;
                        (*(u8 *)((u8 *)(temp_v0_2) + 0x358)) = 0U;
                    }
                }
            }
            temp_v0 = var_s1 + 1;
            var_s1 = temp_v0;
            var_a0 = var_s1 << 0x10;
        } while (temp_v0 < 0x14);
        goto block_29;
    case 2:
        func_800E4AA4();
        goto block_29;
    case 3:
        if (D_8033B44C > 0) {
            var_v0_2 = D_8033B44C - 1;
            local.sp10 = 0;
        } else {
            var_v0_2 = 3;
            local.sp10 = 1;
        }
        D_8033B44C = var_v0_2;
        func_800E63F4(D_auto_80135894, D_8033A980, &local.sp10);
        D_auto_8033B5E0 = 0;
        return;
    }
}
#else
INCLUDE_ASM("span_1000", func_800E6754);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "span_1000/code_800E9538.h"
s32 func_800E6970(struct ResetState *context)
{
    PlayerRecord *player = context->owner;
    func_800E3980(context->selection, context->unk18, player->objectiveId, 1);
    return -1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800E9538.h"

s32 func_800E69A4(struct ResetState *arg0) {
    func_800E3980(arg0->selection, arg0->unk18, arg0->unk1A, 1);
    return -1;
}

s32 func_800E69D4(s32 arg0) {
    s16 temp_v0;

    temp_v0 = func_800E3CF0(arg0, &D_auto_80135860, 0);
    if (temp_v0 != 0xFF) {
        func_800E3AB0((*(s32 *)((u8 *)(arg0) + 0xC)), (*(s16 *)((u8 *)(arg0) + 0x18)), temp_v0);
    }
    return -1;
}

typedef struct Record800E6A30A {
    u8 reserved00[0xC];
    s32 value0C;
    u8 reserved10[0x8];
    s16 value18;
} Record800E6A30A;

s32 func_800E6A30(void *arg0) {
    Record800E6A30A *arg0Record = arg0;
    func_800E3B38(arg0Record->value0C, arg0Record->value18, func_800E3F90(arg0));
    return -1;
}

#include "shared/bt_span_1000_code_800E5328.h"

s32 func_800E6A70(void) {
    return -1;
}

#ifdef NON_MATCHING
s32 func_800E6A78(struct ResetState *context) {
    PlayerRecord *player = context->owner;
    f32 point[2];

    point[1] = 0.0f;
    point[0] = 0.0f;
    func_800E3A38(context->selection, &player->value144, point);
    return -1;
}
#else
INCLUDE_ASM("span_1000", func_800E6A78);
#endif

s32 func_800E6AAC(struct ResetState *context) {
    func_800E3480(context->selection);
    if (context->field40 == 1 && context->params[0] > 0.0f) {
        historyTruncate(&((SelectionPath *)context->selection)->history, 0);
    }
    return -1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800E9538.h"

s32 func_800E6B14(struct ResetState *arg0) {
    func_800E3554(arg0->selection + 0x18, arg0->unk18);
    return -1;
}

s32 func_800E6B3C(s32 arg0) {
    struct {
        s32 sp10;
        u8 reserved14[0x4];
    } local;
    s16 temp_v0;

    temp_v0 = func_800E3CF0(arg0, &D_80135878, &local.sp10);
    if (temp_v0 == 0xFF) {
        if (local.sp10 != 0) {
            func_800E3A64((*(s32 *)((u8 *)(arg0) + 0xC)) + 0x18, (*(s32 *)((u8 *)(arg0) + 8)));
            return -1;
        }

        return -1;
    }
    func_800E34B4((*(s32 *)((u8 *)(arg0) + 0xC)) + 0x18, (*(s16 *)((u8 *)(arg0) + 0x18)), temp_v0);
    return -1;
}
#include "game/ai_commands.h"

s32 func_800E6BBC(struct ResetState *context) {
    PlayerRecord *player = context->owner;
    SelectionState *selection = context->selection;

    func_800E3980(selection->command, context->unk18, player->objectiveId, 0);
    return -1;
}
#include "shared/bt_span_1000_code_800E21E4.h"

s32 func_800E6BF0(struct ResetState *context) {
    SelectionState *selection = context->selection;

    func_800E3480(selection->command);
    return -1;
}
