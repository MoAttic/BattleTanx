#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#endif
#include "include_asm.h"

INCLUDE_ASM("span_1000", func_8009E3A4);
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8009EDAC(Unknown8009EDAC *context) { func_8009D4DC(context->value0C); }
#ifdef NON_MATCHING
void func_8009EDD0(void *arg0) {
    f32 temp_f2;
    s16 var_s0;
    s32 temp_v1;
    s32 var_a3;
    u8 temp_v1_2;

    temp_v1 = (*(s32 *)((u8 *)(arg0) + 0x18));
    switch (temp_v1) {
    case 1:
        var_s0 = D_802D5A76;
        break;
    case 2:
        var_s0 = D_802D5A8E;
        break;
    default:
        var_s0 = D_802D5A5A;
        break;
    }
    temp_f2 = (*(f32 *)((u8 *)(arg0) + 0x34)) * D_80072980;
    temp_v1_2 = playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 4)))->soundClass;
    if (!(D_auto_80072984 <= temp_f2)) {
        var_a3 = (s32) temp_f2;
    } else {
        var_a3 = (s32) (temp_f2 - D_auto_80072984) | 0x80000000;
    }
    func_800905D8((s32) var_s0, arg0 + 0x24, 0, var_a3 & 0xFFFF, 0, (s32) temp_v1_2, 0);
    (*(s32 *)((u8 *)(arg0) + 0x1C)) = -1;
}
#else
INCLUDE_ASM("span_1000", func_8009EDD0);
#endif
INCLUDE_ASM("span_1000", func_8009EEC0);

void func_8009F100(Unknown8009F100_1 *context, void *unused, Unknown8009F100_2 *event) {
    Unknown8009F100 *unit = context->value0C;

    func_800983E0((CombatUnit *)unit, event->value08, event->value0C, 0);
    unit->value3E0 += event->value08 / 4;
    unit->value3E4 += event->value08 / 4;
}
#ifdef NON_MATCHING
void func_8009F18C(void *arg0, s32 unused1, s32 *arg2, f32 (*arg3)[4]) {
    struct {
        f32 sp10;
        f32 sp14;
        s32 sp18;
        u8 reserved1C[0x4];
        f32 sp20;
        f32 sp24;
        s32 sp28;
    } local;
    f32 (*var_a3)[4];
    f32 *var_a1;
    f32 var_f0_3;
    f32 var_f2;
    f64 var_f0;
    f64 var_f0_2;
    s32 temp_a2;
    void *temp_s0;
    void *var_a2;

    temp_a2 = *arg2;
    temp_s0 = (*(void **)((u8 *)(arg0) + 0xC));
    switch (temp_a2) {
    case 0:
        var_a1 = temp_s0 + 0x30;
block_20:
        func_800A7964(arg3, var_a1);
        func_800A76A0(arg3, temp_s0 + 0x24);
        return;
    case 1:
        var_a3 = arg3;
        var_a2 = temp_s0 + 0x40C;
        do {
            var_a3[0][0] = (*(f32 *)((u8 *)(var_a2) + 0));
            var_a3[0][1] = (*(f32 *)((u8 *)(var_a2) + 4));
            var_a3[0][2] = (*(f32 *)((u8 *)(var_a2) + 8));
            var_a3[0][3] = (*(f32 *)((u8 *)(var_a2) + 0xC));
            var_a2 += 0x10;
            var_a3 += 0x10;
        } while (var_a2 != (temp_s0 + 0x44C));
        return;
    case 2:
        local.sp24 = 0.0f;
        local.sp20 = (*(f32 *)((u8 *)(temp_s0) + 0x3D8));
        local.sp28 = (*(s32 *)((u8 *)(temp_s0) + 0x3DC));
        local.sp10 = local.sp20;
        local.sp14 = local.sp24;
        local.sp18 = local.sp28;
        var_f2 = (*(f32 *)((u8 *)(temp_s0) + 0x3FC)) - (*(f32 *)((u8 *)(temp_s0) + 0x3F8));
        var_f0 = (f64) var_f2;
        if (D_80072A48 < var_f0) {
            do {
                var_f2 = (f32) (var_f0 - D_auto_80072A50);
                var_f0 = (f64) var_f2;
            } while (D_80072A48 < var_f0);
        }
        var_f0_2 = (f64) var_f2;
        if (var_f0_2 < D_auto_80072A58) {
            do {
                var_f2 = (f32) (var_f0_2 + D_auto_80072A60);
                var_f0_2 = (f64) var_f2;
            } while (var_f0_2 < D_auto_80072A58);
        }
        if (var_f2 > 0.0f) {
            var_f0_3 = (*(f32 *)((u8 *)(temp_s0) + 0x3FC)) - 0.0f;
            goto block_18;
        }
        if (var_f2 < D_80072A40) {
            var_f0_3 = (*(f32 *)((u8 *)(temp_s0) + 0x3FC)) + 0.0f;
block_18:
            (*(f32 *)((u8 *)(temp_s0) + 0x3F8)) = var_f0_3;
        }
        var_a1 = &local.sp10;
        local.sp14 = (*(f32 *)((u8 *)(temp_s0) + 0x3F8));
        goto block_20;
    }
}
#else
INCLUDE_ASM("span_1000", func_8009F18C);
#endif
void func_8009F34C(Unknown8009F34C_1 *object, s32 arg1, s32 arg2, s8 *result)
{
    if (object->value0C->value1C > 0) {
        *result = 2;
        object->value10 = 0;
    }
}
#ifdef NON_MATCHING
void func_8009F36C(void *arg0, s32 unused1, void *arg2) {
    CombatUnit *temp_s0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 var_s1;
    s32 var_a1;
    s32 var_a3;
    u32 temp_v1;
    u8 temp_v1_2;

    if ((*(u8 *)((u8 *)(arg0) + 0x10)) == 0) {
        temp_s0 = (*(CombatUnit **)((u8 *)(arg0) + 0xC));
        temp_f2 = (*(f32 *)((u8 *)(arg2) + 4)) - temp_s0->position[0];
        temp_f0 = (*(f32 *)((u8 *)(arg2) + 0)) - temp_s0->position[2];
        temp_f12 = (temp_f2 * temp_f2) + (temp_f0 * temp_f0);
        if (temp_f12 < (f32) (*(s32 *)((u8 *)(arg2) + 8))) {
            temp_f0_2 = sqrtf(temp_f12);
            (*(u8 *)((u8 *)(arg0) + 0x10)) = 1U;
            var_a1 = 0x32;
            if (!(D_80072A68 < temp_f0_2)) {
                var_a1 = (s32) ((D_auto_80072A6C - (temp_f0_2 / D_80072A68)) * D_auto_80072A70) + 0x32;
            }
            func_800983E0(temp_s0, var_a1, (u8) (*(s32 *)((u8 *)(arg2) + 0xC)), 0);
            if (temp_s0->health == 0) {
                temp_v1 = temp_s0->kind;
                switch (temp_v1) {
                case 1:
                    var_s1 = D_802D5A76;
                    break;
                case 2:
                    var_s1 = D_802D5A8E;
                    break;
                default:
                    var_s1 = D_802D5A5A;
                    break;
                }
                temp_f2_2 = temp_s0->heading * D_auto_80072A74;
                temp_v1_2 = playerGetRecord((u16) temp_s0->player)->soundClass;
                if (!(D_auto_80072A78 <= temp_f2_2)) {
                    var_a3 = (s32) temp_f2_2;
                } else {
                    var_a3 = (s32) (temp_f2_2 - D_auto_80072A78) | 0x80000000;
                }
                func_800905D8((s32) var_s1, temp_s0->position, 0, var_a3 & 0xFFFF, 0, (s32) temp_v1_2, 0);
                temp_s0->health = -1;
                func_80097DD0(temp_s0, -1, 0);
            }
            temp_s0->value3D0 = (f32) ((f64) temp_s0->value3D0 - D_80072A80);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8009F36C);
#endif
#include "shared/bt_menu_render.h"
#include "shared/bt_unit.h"

void func_8009F544(Unknown8009F544 *contact)
{
    CombatUnit *unit;

    unit = contact->value0C;
    if (unit->value458 != -1) {
        func_800798C0(unit->value458);
        unit->value458 = -1;
    }
    if (unit->value45C != -1) {
        func_800798C0(unit->value45C);
        unit->value45C = -1;
    }
    if (unit->value4F0 != -1) {
        func_800798C0(unit->value4F0);
        unit->value4F0 = -1;
    }
}
#ifdef NON_MATCHING
#include "game/ai_commands.h"

void func_8009F5BC(UnitReference *reference, f32 position[3]) {
    position[0] = reference->unit->position[0];
    position[1] = reference->unit->position[1];
    position[2] = reference->unit->position[2];
}
#else
INCLUDE_ASM("span_1000", func_8009F5BC);
#endif
INCLUDE_ASM("span_1000", func_8009F5E0);

void func_8009F8EC(Unknown8009F100 *t, f32 x, f32 y)
{
    if (t->value3E0 < x) {
        t->value3E0 += x;
        t->value3E0 = ((t->value3E0) < (x) ? (t->value3E0) : (x));
    }
    if (t->value3E4 < y) {
        t->value3E4 += y;
        t->value3E4 = ((t->value3E4) < (y) ? (t->value3E4) : (y));
    }
}
#ifdef NON_MATCHING
void func_8009F958(void *sender, PointZX *center, f32 radius, f32 damage, u8 owner) {
    struct {
        u32 sp18;
        u8 reserved1C[0xFC];
        f32 sp118;
        f32 sp11C;
        s32 sp120;
        s32 sp124;
        s32 sp128;
        u8 reserved12C[0x4];
        s32 sp130;
        u8 reserved134[0xC];
    } local;
    s32 temp_f2;
    s32 temp_v0;
    s32 var_s1;
    u32 *var_s0;
    u32 temp_v1;

    local.sp120 = (s32) damage;
    local.sp124 = (s32) owner;
    local.sp11C = center->x;
    var_s0 = &local.sp18;
    temp_f2 = (s32) radius;
    local.sp128 = temp_f2;
    local.sp118 = center->z;
    if (func_8010823C((s32) center->x, (s32) center->z, temp_f2, 0x40, var_s0, &local.sp130) & 0xFF) {
        var_s1 = 0;
        if (local.sp130 > 0) {
            do {
                temp_v1 = *var_s0;
                if (temp_v1 >= 4U) {
                    temp_v0 = (*(s32 *)((u8 *)(temp_v1) + 8));
                    if (D_802C3804[temp_v0].callback != NULL) {
                        D_802C3804[temp_v0].callback((QueryResult *) *var_s0, (QueryObject *) sender, 7, &local.sp118, NULL);
                    }
                }
                var_s1 += 1;
                var_s0 += 2;
            } while (var_s1 < local.sp130);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8009F958);
#endif
#ifdef NON_MATCHING
void func_8009FA70(s16 arg0, u16 arg1, void *arg2, s32 arg3, u8 arg4, u8 arg5, u8 arg6) {
    struct {
        s8 sp10;
        u8 reserved11[0x1];
        u16 sp12;
        f32 sp14;
        s32 sp18;
        f32 sp1C;
        u16 sp20;
        s8 sp22;
        u8 reserved23[0x1];
        s16 sp24;
        s8 sp26;
        u8 reserved27[0x1];
        s32 sp28;
        u16 sp2C;
        u8 sp2E;
    } local;
    u16 temp_s0;
    u16 var_v0;

    unitGetRecord(arg0);
    local.sp10 = 0;
    local.sp12 = arg1;
    local.sp18 = 0;
    local.sp14 = (*(f32 *)((u8 *)(arg2) + 0));
    local.sp1C = (*(f32 *)((u8 *)(arg2) + 4));
    local.sp22 = 0;
    local.sp24 = 0;
    local.sp26 = 0;
    local.sp28 = arg3;
    local.sp20 = (*(u16 *)((u8 *)(arg2) + 8));
    temp_s0 = (arg5 != 0) << 8;
    var_v0 = temp_s0 | 0x1000;
    if ((func_8007AAF4()->unk0 != 9U) && (arg6 == 0)) {
        var_v0 = temp_s0;
    }
    local.sp2C = var_v0;
    if ((func_8007C6D8() != 0) && ((local.sp12 == 0) & (arg5 == 0))) {
        local.sp2C |= 0x8000;
    }
    local.sp2E = arg4;
    func_80097038(arg0, &local.sp10);
}
#else
INCLUDE_ASM("span_1000", func_8009FA70);
#endif
