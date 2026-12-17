#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "shared/bt_span_1000_code_800E0B00.h"
#include "span_1000/code_8008F4EC.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
f32 unitDistanceToPoint(CombatUnit *unit, f32 *point) {
    f32 offset[2];
    f32 x = unit->position[0] - point[1];
    f32 z;

    offset[1] = x > 0.0f ? x : -x;
    z = unit->position[2] - point[0];
    offset[0] = z > 0.0f ? z : -z;
    return func_800E0BC4(offset);
}
#else
INCLUDE_ASM("span_1000", unitDistanceToPoint);
#endif
#ifdef NON_MATCHING
#include "span_1000/code_800DDA08.h"

typedef struct NavigationItem {
    EffectHeader header;
    PointZX point;
    s32 value14, state, value1C;
    u8 disabled;
} NavigationItem;


NavigationItem *func_800E1A84(CombatUnit *unit) {
    union {
        InlineBuffer header;
        u8 storage[0x200];
    } buffer;
    NavigationItem *best = NULL;
    NavigationItem *item;
    f32 distance = D_800744D0;
    f32 current;
    f32 point[2];
    s16 id;
    u16 cell;

    func_800DDCA4(&buffer.header);
    point[1] = unit->position[0];
    point[0] = unit->position[2];
    for (id = D_803B8240; id != -1; id = D_803B8248[id].next) {
        item = (NavigationItem *)D_803B8248[id].owner;
        if (item && item->header.kind == 3 && !item->state && !item->disabled) {
            current = func_800E0C8C(point, &item->point.z);
            if (current < distance) {
                cell = func_800DE3EC(&buffer.header, &item->point);
                if (cell && !(u8)func_800E1A08(meshCellEnabled(cell), 3)) {
                    best = item;
                    distance = current;
                }
            }
        }
    }
    return best;
}
#else
INCLUDE_ASM("span_1000", func_800E1A84);
#endif

#ifdef NON_MATCHING
void *func_800E1C00(CombatUnit *unit) {
    ShotEffect *nearest = NULL;
    ShotEffect *shot;
    f32 best = D_800744D4;
    f32 distance;
    s16 id;

    for (id = D_803B8240; id != -1; id = D_803B8248[id].next) {
        shot = (ShotEffect *)D_803B8248[id].owner;
        if (shot && shot->header.kind == 0x1A && !shot->alternate) {
            distance = func_800E0D54(unit->position, shot->position);
            if (distance < D_auto_800744D8 && distance < best) {
                nearest = shot;
                best = distance;
            }
        }
    }
    return nearest;
}
#else
INCLUDE_ASM("span_1000", func_800E1C00);
#endif

INCLUDE_ASM("span_1000", func_800E1D34);

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800E0B00.h"
#include "span_1000/code_80097038.h"

typedef struct Record800E1D40A {
    u8 reserved00[0x9C];
    s32 value9C;
    u8 reservedA0[0x2A4];
    u16 value344;
    u8 reserved346[0x2];
    u8 value348;
} Record800E1D40A;

typedef struct Record800E1D40B {
    s32 value00;
    f32 *value04;
    u8 reserved08[0x9];
    u8 value11;
} Record800E1D40B;

typedef struct Record800E1D40C {
    u8 reserved00[0x8];
    f32 value08;
    f32 value0C;
    s16 value10;
    s16 value12;
    s8 value14;
    s8 value15;
    u8 value16;
} Record800E1D40C;

f32 func_800E1D40(void *arg0, void *arg1, f32 *arg2) {
    Record800E1D40A *arg0Record = arg0;
    Record800E1D40B *arg1Record = arg1;
    f32 *temp_s1;
    s16 temp_v0;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_a1;
    s32 var_a2;
    s32 var_v1;

    temp_s0 = arg0 + 0x134;
    temp_s1 = arg0 + 0x334;
    if (arg0Record->value9C != 0) {
        var_a1 = 0;
        if (arg1Record->value00 == 8) {
            var_a1 = arg1Record->value11 != 0;
        }
        var_a2 = 0;
        if ((arg0Record->value344 != 0) || (arg0Record->value348 != 0)) {
            var_a2 = 1;
        }
        var_v1 = 1;
        if (!(((Record800E1D40C *)temp_s1)->value0C < 0.0f)) {
            var_v1 = 0;
        }
        if (var_a2 & (var_a1 == 0)) {
            if (var_v1 == 0) {
                if (((Record800E1D40C *)temp_s1)->value16 == 0) {
                    arg1Record->value04 = temp_s1;
                } else if (D_800744E0 < ((Record800E1D40C *)temp_s1)->value08) {
                    arg1Record->value04 = temp_s1;
                } else {
                    goto block_16;
                }
            } else {
                ((Record800E1D40C *)temp_s1)->value15 = 1;
                arg1Record->value04 = temp_s1;
            }
        } else {
block_16:
            if (var_a1 != 0) {
                arg1Record->value11 = 0U;
            }
            arg1Record->value04 = NULL;
            ((Record800E1D40C *)temp_s1)->value14 = 0;
            ((Record800E1D40C *)temp_s1)->value15 = 0;
            ((Record800E1D40C *)temp_s1)->value10 = 0;
            if ((var_a2 == 0) || (func_800DDE88(temp_s0, 1) != 0)) {
                temp_v0 = func_800DDCCC(temp_s0, 0);
                temp_s0_2 = temp_v0 & 0xFFFF;
                if (temp_s0_2 != 0) {
                    func_800E0B00(temp_s0_2, temp_s1);
                    arg1Record->value04 = temp_s1;
                    ((Record800E1D40C *)temp_s1)->value08 = func_800E0C8C(arg2, temp_s1);
                    ((Record800E1D40C *)temp_s1)->value10 = temp_v0;
                    ((Record800E1D40C *)temp_s1)->value12 = (s16) ((temp_v0 & 0xFFFF) / 3);
                }
            }
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E1D40);
#endif

#include <ultra64.h>
#include "game/sys_80076000.h"


f32 func_800E1ED0(void) {
    return D_800744E4;
}

#include "game/ai_commands.h"

void func_800E1EE0(SearchResult *result) {
    result->value = 0;
    result->point.x = 0.0f;
    result->point.z = 0.0f;
    result->first = 0;
    result->second = 0;
    result->flags = 0;
    result->kind = 0;
    result->active = 1;
    result->distance = D_800744E8;
}

#ifdef NON_MATCHING
typedef struct Record800E1F14A {
    u8 reserved00[0x9C];
    s32 value9C;
    s32 valueA0;
    u8 reservedA4[0x2A0];
    u16 value344;
    u8 reserved346[0x4];
    s8 value34A;
} Record800E1F14A;

typedef struct Record800E1F14B {
    u8 reserved00[0x9C];
    s32 value9C;
    s32 valueA0;
    u8 reservedA4[0xC];
    s32 valueB0;
    u8 reservedB4[0x296];
    s8 value34A;
} Record800E1F14B;

void func_800E1F14(s16 arg0, s16 arg1, f32 arg2) {
    s32 temp_v1;
    void *temp_s1;
    Record800E1F14A *temp_v0;

    temp_s1 = unitGetRecord(arg0);
    temp_v0 = unitGetRecord(arg1);
    temp_v1 = temp_v0->value9C;
    if (temp_v1 == 9) {
        func_800E349C(temp_v0);
        return;
    }
    if (temp_v1 == 8) {
        if (arg2 < D_800744EC) {
            func_800E349C(temp_s1);
        }
    } else if (((Record800E1F14B *)temp_s1)->value9C == 8) {
        if (arg2 < 2.5e+02f) {
            if (((Record800E1F14B *)temp_s1)->valueB0 != temp_v0) {
                func_800E4494(temp_s1);
                return;
            }
            goto block_13;
        }
    } else {
        if (2.5e+02f < arg2) {
            ((Record800E1F14B *)temp_s1)->valueA0 = 0;
            ((Record800E1F14B *)temp_s1)->value34A = 0;
            return;
        }
        if (temp_v0->value344 != 0) {
            func_800E36FC(temp_s1 + 0x9C, arg0, arg1);
block_13:
            temp_v0->valueA0 = 0;
            temp_v0->value34A = 0;
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800E1F14);
#endif

#include "shared/bt_span_1000_code_800E0B00.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800E2058(Unknown800E2058_1 *unit, f32 *point)
{
    Unknown800E2058 *goal = &unit->value334;
    f32 delta[2];
    f32 scale;

    if (point == 0) {
        if (unit->valueA4 == 0) {
            return;
        }
        delta[1] = unit->valueA4[1] - unit->value24;
        delta[0] = unit->valueA4[0] - unit->value2C;
        scale = D_800744F8 / func_800E0BC4(delta);
        goal->value04 = unit->valueA4[1] + delta[1] * scale;
        goal->value00 = unit->valueA4[0] + delta[0] * scale;
    } else {
        goal->value04 = point[1];
        goal->value00 = point[0];
    }
    goal->value10 = 0;
    goal->value15 = 1;
    goal->value14 = 1;
}
#ifdef NON_MATCHING
s32 func_800E2110(void *arg0, s32 arg1) {
    struct {
        f32 sp18;
        f32 sp1C;
        u32 sp20;
        u8 reserved24[0x14];
    } local;
    s32 temp_s0;
    s32 var_v0;

    if ((arg1 == 0) || (arg0 == NULL) || ((local.sp18 = (*(f32 *)((u8 *)(arg0) + 0x2C)), local.sp1C = (*(f32 *)((u8 *)(arg0) + 0x24)), var_v0 = 1, (func_8010874C(arg0, &local.sp18, 4, &local.sp20, (*(s32 *)((u8 *)(arg0) + 0x504))) != 0)) && (var_v0 = 1, ((local.sp20 < 4U) == 0)) && (var_v0 = 1, ((*(s32 *)((u8 *)(local.sp20) + 8)) == 0)) && (temp_s0 = func_8009FBE4((*(void **)((u8 *)(local.sp20) + 0xC))), var_v0 = 1, ((temp_s0 & 0xFF) == (func_8009FBE4(arg0) & 0xFF))))) {
        var_v0 = 0;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800E2110);
#endif
#include "shared/bt_span_1000_code_8007A470.h"
#include "game/sys_80076000.h"


f32 func_800E21B4(void) {
    return (f32) func_8007B1DC() * D_80074500;
}

#ifdef NON_MATCHING
#include "game/navigation_data.h"

void func_800E21E4(CombatUnit *unit, DriveCommand *out, void *target) {
    struct {
        f32 sp18;
        f32 sp1C;
        u32 sp20;
        u8 tail[32];
    } local;
    CombatUnit *temp_a0;
    PlayerRecord *temp_s0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f24;
    f32 temp_f4;
    f32 var_f20;
    f32 var_f22;
    f32 var_f2;
    s16 temp_v0;
    s32 temp_s0_3;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s5;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s8 var_s3;
    s8 var_s4;
    u8 temp_s0_2;

    var_s3 = 0;
    var_s4 = 0;
    temp_s0 = playerGetRecord((u16) unit->player);
    temp_f4 = func_800E95A8(unit->reserved368);
    if (unit->kind == 2) {
        if (unit->flags & 4) {
            var_f2 = temp_s0->railFireRate;
        } else {
            var_f2 = temp_s0->offRailFireRate;
        }
    } else {
        var_f2 = temp_s0->aiFireRate;
    }
    var_s5 = 1;
    if (!(temp_f4 < ((var_f2 * D_80074504) / D_auto_80074508))) {
        var_s5 = 0;
    }
    if (((var_s5 == 0) || (unit->kind == 1)) && (target != NULL)) {
        if ((unit == NULL) || ((local.sp18 = unit->position[2], local.sp1C = unit->position[0], var_v0 = 1, (func_8010874C(&local.sp18, target, 4, &local.sp20, unit->effect) != 0)) && (var_v0 = 1, ((local.sp20 < 4U) == 0)) && (var_v0 = 1, ((*(s32 *)((u8 *)(local.sp20) + 8)) == 0)) && (temp_s0_2 = func_8009FBE4((*(CombatUnit **)((u8 *)(local.sp20) + 0xC))), var_v0 = 1, ((temp_s0_2 & 0xFF) == (func_8009FBE4(unit) & 0xFF))))) {
            var_v0 = 0;
        }
        if (var_v0 != 0) {
            if (func_8007C6D8() == 0) {
                temp_s2 = unit->value374;
                var_f20 = D_auto_8007450C;
                var_s0 = 0;
                switch (temp_s2) {
                case 2:
                    var_f20 = D_auto_8007455C;
                    var_s0 = 4;
                    break;
                case 3:
                    var_f20 = D_auto_80074560;
                    var_s0 = 5;
                    break;
                case 7:
                    var_f20 = D_auto_80074564;
                    var_s0 = 0xB;
                    break;
                case 15:
                    var_f20 = D_auto_80074568;
                    var_s0 = 7;
                    break;
                case 19:
                    var_f20 = D_auto_8007456C;
                    var_s0 = 0xD;
                    break;
                case 9:
                    var_f20 = D_auto_80074570;
                    var_s0 = 0xC;
                    break;
                case 1:
                    var_s0 = 6;
                    var_f20 = D_auto_80074574;
                    break;
                }
                if (unit->flags & 4) {
                    var_f20 /= D_auto_80074578;
                }
                var_v0_2 = 1;
                if (!(func_800F3880(D_auto_8007457C) < var_f20)) {
                    var_v0_2 = 0;
                }
                if (var_v0_2 != 0) {
                    temp_v0 = unit->ammo[var_s0];
                    if ((temp_v0 == 0) && (temp_s2 != 1)) {
                        unit->ammo[var_s0] = temp_v0 + 1;
                    }
                    unit->value474 = var_s0;
                    var_s4 = 1;
                } else {
                    goto block_50;
                }
            } else {
                temp_f20 = (*(f32 *)((u8 *)(func_8007AAF4()) + 0x21C)) * D_auto_80074580 * D_auto_80074584;
                var_f22 = (f32) func_8007B1DC() / temp_f20;
                temp_f24 = D_auto_80074588;
                if (temp_f24 < var_f22) {
                    var_f22 = temp_f24;
                }
                if (unit->secondaryState == 1) {
                    temp_a0 = unit->secondaryTarget;
                    temp_s2_2 = (*(u8 *)((u8 *)(unit) + 0x15)) & 4;
                    temp_s0_3 = (*(u8 *)((u8 *)(temp_a0) + 0x15)) & 4;
                    temp_v0_2 = func_800E3470(temp_a0) & 0xFF;
                    if (temp_s0_3 != 0) {
                        if (temp_v0_2 == 0) {
                            temp_f20_2 = (var_f22 * D_auto_8007458C) + D_auto_80074590;
                            var_v0_3 = 1;
                            if (!(func_800F3880(temp_f24) < temp_f20_2)) {
                                var_v0_3 = 0;
                            }
                            if (var_v0_3 != 0) {
                                var_s4 = 1;
                                unit->value474 = 5;
                                unit->ammo[5] = (u16) unit->ammo[5] + 1;
                            } else {
                                goto block_50;
                            }
                        } else {
                            goto block_50;
                        }
                    } else if (temp_s2_2 != 0) {
                        temp_f20_3 = (var_f22 * D_auto_80074594) + D_auto_80074598;
                        var_v0_4 = 1;
                        if (!(func_800F3880(temp_f24) < temp_f20_3)) {
                            var_v0_4 = 0;
                        }
                        if (var_v0_4 != 0) {
                            unit->value474 = 0;
                            var_s4 = 1;
                        } else {
                            goto block_50;
                        }
                    } else {
                        goto block_50;
                    }
                } else {
block_50:
                    var_s3 = 1;
                }
            }
            if (var_s4 & var_s5) {
                var_s3 = 1;
                var_s4 = 0;
            }
            out->buttons[0] = var_s3;
            out->buttons[1] = var_s3;
            out->buttons[2] = var_s4;
            out->buttons[3] = var_s4;
            if ((var_s5 == 0) && ((var_s4 | var_s3) != 0)) {
                unit->reserved368 = func_8007B1DC();
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800E21E4);
#endif
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_800E21E4.h"
#include "shared/bt_unit.h"

              /* size 0x0 */

s32 func_800E2614(CombatUnit *unit) {
    s32 value = 0x10;
    unit->value40A = value;
    return value;
}

              /* size 0x0 */

s32 func_800E2620(CombatUnit *unit) {
    s32 value = 0x80;
    unit->value40A = value;
    return value;
}

s32 func_800E262C(Unknown800E262C *member)
{
    return ((member->value14 >> 5) ^ 1) & 1;
}
#include "span_1000/code_80097038.h"

s32 func_800E2640(Unknown800E2640 *unit) {
    s16 i;
    s32 start;

    start = unit->value04 * 5;
    for (i = start; i < start + 5; i++) {
        if (unit == unitGetRecord(i)) {
            return i;
        }
    }
    return 0xFF;
}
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

void func_800E26DC(CombatUnit *unit, u8 mode) {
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
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800E0B00.h"
#include "shared/bt_span_1000_code_800F29F0.h"
s32 func_800E27E4(u16 angle, u16 reference) {
    u16 delta;
    if (angle > reference) {
        delta = angle - reference;
        return delta < 0x8000;
    }
    delta = reference - angle;
    return delta > 0x8000;
}

u16 func_800E2820(f32 *from, f32 *to)
{
    f32 offset[2];
    f32 length;
    u16 heading;
    offset[1] = to[1] - from[1];
    offset[0] = to[0] - from[0];
    length = func_800E0BC4(offset);
    offset[1] /= length;
    offset[0] /= length;
    if (offset[1] < 0.0f) {
        heading = -func_800F3BE4(offset[0]);
    } else {
        heading = func_800F3BE4(offset[0]);
    }
    return heading;
}

#include "game/sys_80076000.h"
s32 func_800E289C(s32 from, s32 to) {
    to -= from;
    if (to > 0) {
        if (to > 0x8000) {
            return to - 0xFFFF;
        }
        return to;
    }
    if (to < -0x8000) {
        return to + 0xFFFF;
    }
    return to;
}

#ifdef NON_MATCHING
void func_800E28DC(CombatUnit *unit, f32 *point, s32 *bodyDelta, s32 *headDelta, s32 arg4) {
    struct {
        f32 sp10;
        f32 sp14;
    } local;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_s0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;

    local.sp14 = (*(f32 *)((u8 *)(point) + 4)) - unit->position[0];
    local.sp10 = (*(f32 *)((u8 *)(point) + 0)) - unit->position[2];
    temp_f2 = unit->value400 * D_8007459C;
    if (!(D_auto_800745A0 <= temp_f2)) {
        var_v1 = (s32) temp_f2;
    } else {
        var_v1 = (s32) (temp_f2 - D_auto_800745A0) | 0x80000000;
    }
    temp_f2_2 = unit->value3FC * D_auto_800745A4;
    if (!(D_auto_800745A8 <= temp_f2_2)) {
        var_s0 = (s32) temp_f2_2;
    } else {
        var_s0 = (s32) (temp_f2_2 - D_auto_800745A8) | 0x80000000;
    }
    temp_f0 = func_800E0C44(&local.sp10);
    var_a0 = var_v1;
    if (!(temp_f0 < D_auto_800745AC)) {
        temp_f0_2 = local.sp14 / temp_f0;
        temp_f12 = local.sp10 / temp_f0;
        local.sp14 = temp_f0_2;
        local.sp10 = temp_f12;
        if (temp_f0_2 < 0.0f) {
            var_a0 = -func_800F3BE4(temp_f12);
        } else {
            var_a0 = func_800F3BE4(temp_f12);
        }
    }
    if (bodyDelta != NULL) {
        temp_v1 = (var_a0 & 0xFFFF) - (var_s0 & 0xFFFF);
        if (temp_v1 > 0) {
            if (temp_v1 > 0x8000) {
                var_v0 = temp_v1 + 0xFFFF0001;
            } else {
                goto block_16;
            }
        } else if (temp_v1 < -0x8000) {
            var_v0 = temp_v1 + 0xFFFF;
        } else {
block_16:
            var_v0 = temp_v1;
        }
        *bodyDelta = var_v0;
    }
    if (headDelta != NULL) {
        temp_v1_2 = (var_a0 & 0xFFFF) - (var_v1 & 0xFFFF);
        if (temp_v1_2 > 0) {
            if (temp_v1_2 > 0x8000) {
                var_v0_2 = temp_v1_2 + 0xFFFF0001;
            } else {
                goto block_24;
            }
        } else if (temp_v1_2 < -0x8000) {
            var_v0_2 = temp_v1_2 + 0xFFFF;
        } else {
block_24:
            var_v0_2 = temp_v1_2;
        }
        *headDelta = var_v0_2;
    }
}
#else
INCLUDE_ASM("span_1000", func_800E28DC);
#endif
