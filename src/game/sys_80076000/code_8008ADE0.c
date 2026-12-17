#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_8010BFDC.h"
#include "include_asm.h"

#include <ultra64.h>
s32 func_8008ADE0(s32 arg0) {
    switch (arg0) {
    case 2:
    case 4:
    case 12:
    case 13:
    case 17:
    case 24:
    case 27:
    case 29:
    case 30:
    case 34:
        return 0;
    default:
        return 1;
    }
}

INCLUDE_DATA("span_1000", D_800719E4);
INCLUDE_ASM("span_1000", func_8008AE18);
#ifdef NON_MATCHING
void *effectTakeFreeSlot(void) {
    EffectSlot *slot;

    if (D_802C13E0 == -1) {
        return NULL;
    }
    slot = &D_802C3A30[D_802C13E0];
    D_802C13E0 = slot->header.next;
    return slot;
}
#else
INCLUDE_ASM("span_1000", effectTakeFreeSlot);
#endif
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"



void func_8008B030(EffectSlot *node)
{
    s16 oldHead;

    oldHead = D_802C13E0;
    D_802C13E0 = node - D_802C3A30;
    node->header.next = oldHead;
}

void func_8008B080(void) {
    s16 index;

    index = D_802C13E0;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C13F4;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C13E2;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C3A28;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C13F6;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }
}
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"



void func_8008B1F0(void) {
    s16 index;
    s32 next;

    for (index = D_802C13E2; index != -1; index = next) {
        next = D_802C3A30[index].header.next;
        D_802C3A30[index].header.next = D_802C13F4;
        D_802C13F4 = index;
        D_802C13E2 = next;
    }
    for (index = D_802C13F6; index != -1; index = next) {
        next = D_802C3A30[index].header.next;
        D_802C3A30[index].header.next = D_802C3A28;
        D_802C3A28 = index;
        D_802C13F6 = next;
    }
}

INCLUDE_ASM("span_1000", func_8008B2C8);
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"



void func_8008B48C(void)
{
    s32 index;
    EffectSlot *effect;

    for (index = D_802C13F4; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
    for (index = D_802C3A28; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
    for (index = D_802C13E2; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
    for (index = D_802C13F6; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
}

INCLUDE_ASM("span_1000", func_8008B66C);
INCLUDE_ASM("span_1000", func_8008B89C);
INCLUDE_ASM("span_1000", func_8008B9E8);
INCLUDE_ASM("span_1000", func_8008C09C);
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "shared/audio_callbacks.h"
#include "span_1000/code_8008B48C.h"



              /* size 0x0 */


void func_8008C2DC(s32 arg0) {
    D_802C13F0 = arg0;
}

INCLUDE_ASM("span_1000", func_8008C2EC);
INCLUDE_ASM("span_1000", func_8008C6F0);
#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_800F29F0.h"
#include "shared/bt_span_1000_code_8010527C.h"

void func_8008C8D0(f32 arg0, f32 arg1, s16 arg2) {
    f32 corners[8];
    void *temp_v0;

    temp_v0 = func_8008AD10(1, 1, 0x20);
    if (temp_v0 != 0) {
        (*(f32 *)((u8 *)(temp_v0) + 0xC)) = arg0;
        (*(f32 *)((u8 *)(temp_v0) + 0x10)) = arg1;
        (*(s16 *)((u8 *)(temp_v0) + 0x14)) = arg2;
        (*(s8 *)((u8 *)(temp_v0) + 0x1C)) = 1;
        corners[1] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) - D_80071A70;
        corners[0] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) - D_80071A70;
        corners[3] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) + D_80071A70;
        corners[2] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) - D_80071A70;
        corners[5] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) + D_80071A70;
        corners[4] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) + D_80071A70;
        corners[7] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) - D_80071A70;
        corners[6] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) + D_80071A70;
        (*(s32 *)((u8 *)(temp_v0) + 0x18)) = func_80106D00(temp_v0, (s32) (*(f32 *)((u8 *)(temp_v0) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_v0) + 0x10)), 0x32, 0xF85F, 0, corners);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008C8D0);
#endif

#ifdef NON_MATCHING

void func_8008C9E4(void *arg0, s32 *arg1) {
    f32 corners[8];
    f32 childCorners[8];
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    s16 temp_s2;
    s16 temp_s2_2;
    s32 temp_a0;
    void *temp_v0;
    void *temp_v0_2;

    if ((*(u8 *)((u8 *)(arg0) + 0x1C)) == 0) {
        *arg1 = 1;
        goto block_17;
    }
    temp_f22 = D_80071A74;
    (*(f32 *)((u8 *)(arg0) + 0xC)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0xC)) + (func_800F3AE0((*(u16 *)((u8 *)(arg0) + 0x14))) * temp_f22));
    temp_f4 = (*(f32 *)((u8 *)(arg0) + 0xC));
    (*(f32 *)((u8 *)(arg0) + 0x10)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x10)) + (func_800F3B40((*(u16 *)((u8 *)(arg0) + 0x14))) * temp_f22));
    if (temp_f4 < D_auto_80071A78) {
        (*(f32 *)((u8 *)(arg0) + 0xC)) = (f32) (temp_f4 + D_auto_80071A7C);
    }
    temp_f2 = (*(f32 *)((u8 *)(arg0) + 0xC));
    if (D_auto_80071A80 < temp_f2) {
        (*(f32 *)((u8 *)(arg0) + 0xC)) = (f32) (temp_f2 - D_auto_80071A84);
    }
    temp_f2_2 = (*(f32 *)((u8 *)(arg0) + 0x10));
    if (temp_f2_2 < D_auto_80071A78) {
        (*(f32 *)((u8 *)(arg0) + 0x10)) = (f32) (temp_f2_2 + D_auto_80071A88);
    }
    if (D_auto_80071A80 < (*(f32 *)((u8 *)(arg0) + 0x10))) {
        (*(f32 *)((u8 *)(arg0) + 0x10)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x10)) - D_auto_80071A8C);
    }
    if ((*(s32 *)((u8 *)(arg0) + 0x18)) >= 0) {
        corners[1] = (*(f32 *)((u8 *)(arg0) + 0xC)) - temp_f22;
        corners[0] = (*(f32 *)((u8 *)(arg0) + 0x10)) - temp_f22;
        corners[3] = (*(f32 *)((u8 *)(arg0) + 0xC)) + temp_f22;
        corners[2] = (*(f32 *)((u8 *)(arg0) + 0x10)) - temp_f22;
        corners[5] = (*(f32 *)((u8 *)(arg0) + 0xC)) + temp_f22;
        corners[4] = (*(f32 *)((u8 *)(arg0) + 0x10)) + temp_f22;
        corners[7] = (*(f32 *)((u8 *)(arg0) + 0xC)) - temp_f22;
        corners[6] = (*(f32 *)((u8 *)(arg0) + 0x10)) + temp_f22;
        func_80106D08((*(s32 *)((u8 *)(arg0) + 0x18)), (s32) (*(f32 *)((u8 *)(arg0) + 0xC)), (s32) (*(f32 *)((u8 *)(arg0) + 0x10)), 0x32, 0, corners);
    }
    if ((f64) func_800F3880(D_auto_80071A90) < D_80071A98) {
        *arg1 = 2;
        temp_f20 = (*(f32 *)((u8 *)(arg0) + 0xC));
        temp_f24 = (*(f32 *)((u8 *)(arg0) + 0x10));
        temp_s2 = (*(u16 *)((u8 *)(arg0) + 0x14)) + 0x1020;
        temp_v0 = func_8008AD10(1, 1, 0x20);
        if (temp_v0 != 0) {
            (*(f32 *)((u8 *)(temp_v0) + 0xC)) = temp_f20;
            (*(f32 *)((u8 *)(temp_v0) + 0x10)) = temp_f24;
            (*(s16 *)((u8 *)(temp_v0) + 0x14)) = temp_s2;
            (*(s8 *)((u8 *)(temp_v0) + 0x1C)) = 1;
            childCorners[1] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) - temp_f22;
            childCorners[0] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) - temp_f22;
            childCorners[3] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) + temp_f22;
            childCorners[2] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) - temp_f22;
            childCorners[5] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) + temp_f22;
            childCorners[4] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) + temp_f22;
            childCorners[7] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) - temp_f22;
            childCorners[6] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) + temp_f22;
            (*(s32 *)((u8 *)(temp_v0) + 0x18)) = func_80106D00(temp_v0, (s32) (*(f32 *)((u8 *)(temp_v0) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_v0) + 0x10)), 0x32, 0xF85F, 0, childCorners);
        }
        temp_f20_2 = (*(f32 *)((u8 *)(arg0) + 0xC));
        temp_f24_2 = (*(f32 *)((u8 *)(arg0) + 0x10));
        temp_s2_2 = (*(u16 *)((u8 *)(arg0) + 0x14)) - 0x1020;
        temp_v0_2 = func_8008AD10(1, 1, 0x20);
        if (temp_v0_2 != 0) {
            (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) = temp_f20_2;
            (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) = temp_f24_2;
            (*(s16 *)((u8 *)(temp_v0_2) + 0x14)) = temp_s2_2;
            (*(s8 *)((u8 *)(temp_v0_2) + 0x1C)) = 1;
            childCorners[1] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) - temp_f22;
            childCorners[0] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) - temp_f22;
            childCorners[3] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) + temp_f22;
            childCorners[2] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) - temp_f22;
            childCorners[5] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) + temp_f22;
            childCorners[4] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) + temp_f22;
            childCorners[7] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) - temp_f22;
            childCorners[6] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) + temp_f22;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = func_80106D00(temp_v0_2, (s32) (*(f32 *)((u8 *)(temp_v0_2) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_v0_2) + 0x10)), 0x32, 0xF85F, 0, childCorners);
        }
block_17:
        temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x18));
        if (temp_a0 >= 0) {
            func_80107170(temp_a0);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8008C9E4);
#endif

#ifdef NON_MATCHING
void func_8008CDB0(void *arg0) {
    s32 point[2];
    s32 transform[17];
    s32 i;
    s32 temp_a0;

    for (i = 0; i < 17; i++) {
        transform[i] = D_80071AA0[i];
    }
    func_800A76BC(transform, (*(s32 *)((u8 *)(arg0) + 0xC)), (*(s32 *)((u8 *)(arg0) + 0x10)), (*(u16 *)((u8 *)(arg0) + 0x14)));
    temp_a0 = func_800821C0();
    point[1] = (*(s32 *)((u8 *)(arg0) + 0xC));
    point[0] = (*(s32 *)((u8 *)(arg0) + 0x10));
    func_80084A74(temp_a0, D_auto_802D5A60, transform, 2, 0, point);
}
#else
INCLUDE_ASM("span_1000", func_8008CDB0);
#endif

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8008CE74(Unknown8008CE9C *effect, Unknown8010DAA0_1 *contact, s32 unused, s32 *result)
{
    switch (contact->value08) {
    case 2:
    case 0x16:
        *result = 0;
        effect->value1C = 0;
        break;
    }
}
void func_8008CE9C(Unknown8008CE9C *effect, Unknown8010DAA0_1 *contact, s32 event, s32 data, s32 *result)
{
    if (event != 0) {
        return;
    }
    switch (contact->value08) {
    case 2:
    case 0x16:
        *result = 0;
        effect->value1C = 0;
        break;
    }
}
INCLUDE_ASM("span_1000", func_8008CECC);
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8008011C.h"
s32 func_8008CED0(void)
{
    u8 *context;
    u8 *table;
    u8 *group;
    u8 *entry;
    context = func_800821C0();
    table = *(u8 **)(context + 0x570) + D_802D5A36 * 0xC;
    group = *(u8 **)(context + 0x574) + *(u16 *)(table + 2) * 4;
    entry = *(u8 **)(context + 0x578) + *(u16 *)(group + 2) * 0xC;
    return *(s32 *)(context + 0x580) + *(s32 *)(entry + 4) * 8;
}

INCLUDE_ASM("span_1000", func_8008CF40);
#ifdef NON_MATCHING
void func_8008D588(void *arg0) {
    struct {
        s32 sp18;
        s32 sp1C;
        s32 sp20;
        u8 reserved24[0x44];
    } local;
    s32 *var_a2;
    s32 *var_a3;
    s32 temp_a0;

    var_a3 = &local.sp20;
    var_a2 = &D_80071B10;
    do {
        (*(s32 *)((u8 *)(var_a3) + 0)) = (*(s32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (&D_80071B10 + 0x40));
    *var_a3 = *var_a2;
    if ((*(s16 *)((u8 *)(arg0) + 0x2E)) == 1) {
        func_800A7744(&local.sp20, (*(s32 *)((u8 *)(arg0) + 0xC)), (*(s32 *)((u8 *)(arg0) + 0x10)), (*(s32 *)((u8 *)(arg0) + 0x14)), (s32) (*(u16 *)((u8 *)(arg0) + 0x28)));
        temp_a0 = func_800821C0();
        local.sp1C = (*(s32 *)((u8 *)(arg0) + 0xC));
        local.sp18 = (*(s32 *)((u8 *)(arg0) + 0x14));
        func_80084A74(temp_a0, D_auto_802D5A78, &local.sp20, 3, 0, &local.sp18);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008D588);
#endif
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 func_8008D660(f32 *pos, f32 *pairA, f32 *pairB, s16 value28, u8 value2D,
                                u8 value2C, u16 value2E, u16 value30, s32 value34, u8 value32)
{
    Unknown8008D660 *effect;

    effect = func_8008AD10(1, 2, sizeof(Unknown8008D660));
    if (effect == 0) {
        return -1;
    }
    effect->value32 = value32;
    effect->value2E = value2E;
    effect->value30 = value30;
    effect->value0C = pos[0];
    effect->value10 = pos[1];
    effect->value14 = pos[2];
    effect->value1C = pairA[1];
    effect->value18 = pairA[0];
    effect->value24 = pairB[1];
    effect->value20 = pairB[0];
    effect->value2C = value2C;
    effect->value28 = value28;
    effect->value2A = 0x70;
    effect->value2D = value2D;
    effect->value34 = value34;
    return 0;
}
INCLUDE_ASM("span_1000", func_8008D768);
#ifdef NON_MATCHING
void func_8008DDCC(void *arg0) {
    struct {
        f32 sp18;
        f32 sp1C;
        EffectMatrix16 sp20;
        u8 reserved24[0x44];
        EffectMatrix16 sp68;
        u8 reserved6C[0x3C];
    } local;
    EffectMatrix16 *var_a3;
    f32 *var_a2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v1;

    var_a3 = &local.sp20;
    var_a2 = &D_80071B10;
    do {
        var_a3->m[0][0] = (*(f32 *)((u8 *)(var_a2) + 0));
        var_a3->m[0][1] = (*(f32 *)((u8 *)(var_a2) + 4));
        var_a3->m[0][2] = (*(f32 *)((u8 *)(var_a2) + 8));
        var_a3->m[0][3] = (*(f32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 0x10;
    } while (var_a2 != (&D_80071B10 + 0x40));
    var_a3->m[0][0] = *var_a2;
    if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
        func_800A76A0(&local.sp20, arg0 + 0xC);
        func_800A82B8(&local.sp20, &local.sp68, ~((*(u16 *)((u8 *)(arg0) + 0x1E)) * 6) & 0xFFFF);
        func_800A841C((f32 (*)[4]) &local.sp68, (f32 (*)[4]) &local.sp20, (*(u16 *)((u8 *)(arg0) + 0x1C)));
        if (((*(u8 *)((u8 *)(arg0) + 0x46)) != 0) && ((*(s16 *)((u8 *)(arg0) + 0x44)) >= 0)) {
            func_800A823C((f32 (*)[4]) &local.sp20, D_80071B68, D_80071B68, D_80071B68);
        }
        temp_v0 = func_800821C0();
        var_v1 = D_801B4AA8;
        local.sp1C = (*(f32 *)((u8 *)(arg0) + 0xC));
        local.sp18 = (*(f32 *)((u8 *)(arg0) + 0x14));
        if (var_v1 < 0) {
            var_v1 += 7;
        }
        temp_v0_2 = var_v1 >> 3;
        func_80084A74(temp_v0, D_auto_802D5AB2, &local.sp20, 3, temp_v0_2 - (((s32) (temp_v0_2 + ((u32) var_v1 >> 0x1F)) >> 1) * 2), &local.sp18);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008DDCC);
#endif
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800A7ABC.h"
#include "span_1000/code_8008F4EC.h"









EffectKind16 *func_8008DF2C(Vec3f *pos, f32 speed, u16 angle, s8 arg3, u8 arg4, u16 arg5, u8 useLocalPoints,
                                   Vec3f *start, Vec3f *end, s32 arg9, s16 arg10)
{
    EffectMatrix16 rotation;
    EffectMatrix16 inverse;
    Vec3f startOffset;
    Vec3f endOffset;
    EffectKind16 *e;

    e = func_8008AD10(1, 0x16, 0x48);
    if (e == 0) {
        return 0;
    }
    e->value20 = arg5;
    e->pos.x = pos->x;
    e->pos.y = pos->y;
    e->pos.z = pos->z;
    if (arg10 != 0) {
        f32 divisor = D_80071BAC;

        if (arg10 < 0) {
            divisor = D_80071BB0;
        }
        e->speed = speed / divisor;
    } else {
        e->speed = speed;
    }
    e->value25 = arg4;
    e->angle = angle;
    e->value22 = arg10 ? 8000 : 400;
    e->value26 = arg3;
    e->value27 = 1;
    e->value24 = 1;
    e->value1E = 0;
    e->value40 = arg9;
    e->value44 = arg10;
    e->value46 = arg10 != 0;
    if (useLocalPoints) {
        rotation = D_80071B6C;
        inverse = D_80071B6C;
        func_800A82B8(&rotation, &inverse, ~(e->value1E * 3));
        func_800A841C(&inverse, &rotation, e->angle);
        func_800A81F0(rotation.m, inverse.m);
        startOffset.x = start->x - e->pos.x;
        startOffset.y = start->y - e->pos.y;
        startOffset.z = start->z - e->pos.z;
        endOffset.x = end->x - e->pos.x;
        endOffset.y = end->y - e->pos.y;
        endOffset.z = end->z - e->pos.z;
        func_800A7BE8(&inverse, &startOffset, &e->localStart);
        func_800A7BE8(&inverse, &endOffset, &e->localEnd);
    }
    return e;
}

void func_8008E1BC(Unknown8008E1BC *record, s32 unused1, s32 unused2, void *target)
{
    Unknown8008E1BC_1 matrix;

    func_800A76A0(target, record->value0C);
    func_800A82B8(target, &matrix, ~(record->value1E * 3) & 0xFFFF);
    func_800A841C(&matrix, target, record->value1C);
}
void func_8008E228(Unknown8008E1BC *record, s32 unused, s32 enabled,
                                       s32 unused3, void *target)
{
    Unknown8008E1BC_1 matrix;

    if (enabled == 1) {
        func_800A76A0(target, record->value0C);
        func_800A82B8(target, &matrix, ~(record->value1E * 3) & 0xFFFF);
        func_800A841C(&matrix, target, record->value1C);
    }
}
INCLUDE_ASM("span_1000", func_8008E29C);
INCLUDE_ASM("span_1000", func_8008E480);
#ifdef NON_MATCHING
void func_8008EBA0(void *arg0) {
    struct {
        s32 sp18;
        s32 sp1C;
        s32 sp20;
        u8 reserved24[0x44];
    } local;
    s32 *var_a2;
    s32 *var_a3;
    s32 temp_a0;

    var_a3 = &local.sp20;
    var_a2 = &D_80071B10;
    do {
        (*(s32 *)((u8 *)(var_a3) + 0)) = (*(s32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (&D_80071B10 + 0x40));
    *var_a3 = *var_a2;
    if ((*(u8 *)((u8 *)(arg0) + 0x34)) == 1) {
        func_800A7744(&local.sp20, (*(s32 *)((u8 *)(arg0) + 0xC)), (*(s32 *)((u8 *)(arg0) + 0x10)), (*(s32 *)((u8 *)(arg0) + 0x14)), (s32) (*(u16 *)((u8 *)(arg0) + 0x30)));
        temp_a0 = func_800821C0();
        local.sp1C = (*(s32 *)((u8 *)(arg0) + 0xC));
        local.sp18 = (*(s32 *)((u8 *)(arg0) + 0x14));
        func_80084A74(temp_a0, D_auto_802D5A78, &local.sp20, 3, 0, &local.sp18);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008EBA0);
#endif
