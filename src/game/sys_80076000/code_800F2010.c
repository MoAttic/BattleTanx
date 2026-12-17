#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#endif
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008B1F0.h"

#include "shared/bt_span_1000_code_800F29F0.h"
#include "shared/bt_span_1000_code_8008B1F0.h"
#include <ultra64.h>
#include "game/sys_80076000.h"

void func_800F2010(EffectKind20 *arg0, s32 *arg1) {
    if (arg0->value18 <= 0) {
        *arg1 = 2;
        func_80107170(arg0->value1C);
    }
}

#ifdef NON_MATCHING
#include "game/mapped_data.h"
#include "span_1000/code_8008F4EC.h"

typedef struct Record800F2044A {
    u8 reserved00[0xC];
    s32 value0C;
    f32 value10;
    f32 value14;
    s32 value18;
    s32 value1C;
    s32 value20;
} Record800F2044A;

void *func_800F2044(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Record800F2044A *temp_v0;

    temp_v0 = func_8008AD10(1U, 0x17, 0x24);
    if (temp_v0 != NULL) {
        temp_v0->value14 = (f32) arg0;
        temp_v0->value10 = (f32) arg1;
        temp_v0->value20 = arg2;
        temp_v0->value18 = arg3;
        temp_v0->value0C = arg4;
        temp_v0->value1C = func_80106D18((s32) temp_v0, arg0, arg1, -0x55, 0x55, -0x55, 0x55, 4, 0);
        return temp_v0;
    }
    return NULL;
}
#else
INCLUDE_ASM("span_1000", func_800F2044);
#endif

#include "shared/audio_callbacks.h"
#include "shared/bt_callback_state.h"
#include "shared/bt_span_1000_code_800F01D0.h"
#include "game/sys_80076000.h"



              /* size 0x0 */

void func_800F2120(struct CallbackState *arg0) {
    ((arg0))->state = 0;
}

void func_800F2128(EffectKind17 *effect, void *sender, s32 *index)
{
    QueryBox box;
    box = D_803B8254[*index].box;
    effect->x = box.values[1];
    effect->z = box.values[2];
    func_801074AC(effect->motion, box.values[1], box.values[2], box.values[8]);
    func_80109364(&D_803B8254[effect->motion], box.values[3] * D_80074E00, box.values[4] * D_80074E00,
        box.values[5] * D_80074E00, box.values[6] * D_80074E00);
}

#ifdef NON_MATCHING
s32 func_800F2270(void *effect, void *sender, void *input, void *output) {
    struct {
        f32 sp10;
        f32 sp14;
        s32 sp18;
        u8 reserved1C[0x1C];
        f32 sp38;
        f32 sp3C;
        f32 sp40;
    } local;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    f32 temp_f6;
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v1;

    temp_v1 = (*(s32 *)((u8 *)(sender) + 8));
    if (temp_v1 != 0xC) {
        if (temp_v1 < 0xD) {
            if (temp_v1 != 2) {
                goto block_14;
            }
            goto block_6;
        }
        if ((temp_v1 == 0x16) || (temp_v1 == 0x22)) {
            goto block_6;
        }
        goto block_14;
    }
block_6:
    if ((*(s32 *)((u8 *)(input) + 0x14)) != (*(s32 *)((u8 *)(effect) + 0x20))) {
        local.sp14 = (*(f32 *)((u8 *)(input) + 0)) + func_800F3AE0((*(u16 *)((u8 *)(input) + 0xC)));
        local.sp10 = (*(f32 *)((u8 *)(input) + 8)) + func_800F3B40((*(u16 *)((u8 *)(input) + 0xC)));
        func_80108E74((*(s32 *)((u8 *)(effect) + 0x1C)), &local.sp18);
        if (func_80094774(&local.sp18, &local.sp10) == 0) {
            goto block_14;
        }
        temp_f22 = (*(f32 *)((u8 *)(input) + 0)) - (*(f32 *)((u8 *)(effect) + 0x14));
        temp_f20 = (*(f32 *)((u8 *)(input) + 8)) - (*(f32 *)((u8 *)(effect) + 0x10));
        temp_f6 = sqrtf((temp_f22 * temp_f22) + (temp_f20 * temp_f20));
        temp_f20_2 = temp_f20 / temp_f6;
        if (-(temp_f22 / temp_f6) < 0.0f) {
            var_v1 = -func_800F3BE4(-temp_f20_2);
        } else {
            var_v1 = func_800F3BE4(-temp_f20_2);
        }
        (*(s32 *)((u8 *)(output) + 0)) = 7;
        temp_a2 = (s32) ((*(u16 *)((u8 *)(input) + 0xC)) + (var_v1 & 0xFFFF) + 0x8000) >> 1;
        (*(s16 *)((u8 *)(output) + 0xC)) = (s16) (((temp_a2 & 0xFFFF) * 2) - (*(u16 *)((u8 *)(input) + 0xC)));
        local.sp38 = (*(f32 *)((u8 *)(input) + 0)) - (*(f32 *)((u8 *)(effect) + 0x14));
        local.sp3C = (*(f32 *)((u8 *)(input) + 4));
        local.sp40 = (*(f32 *)((u8 *)(input) + 8)) - (*(f32 *)((u8 *)(effect) + 0x10));
        func_800F2630((*(s32 *)((u8 *)(effect) + 0xC)), &local.sp38, (temp_a2 + 0x4000) & 0xFFFF);
        func_80085B4C(0x21, (*(f32 *)((u8 *)(input) + 0)), (*(f32 *)((u8 *)(input) + 8)));
        temp_v0 = (*(s32 *)((u8 *)(effect) + 0x18)) - (*(s32 *)((u8 *)(input) + 0x10));
        (*(s32 *)((u8 *)(effect) + 0x18)) = temp_v0;
        return temp_v0;
    }
block_14:
    (*(s32 *)((u8 *)(output) + 0)) = 1;
    return 1;
}
#else
INCLUDE_ASM("span_1000", func_800F2270);
#endif
#include "game/sys_80076000.h"
void func_800F2478(EffectKind17 *effect, void *sender, u32 event, s32 *index, void *output)
{
    QueryBox box;
    switch (event) {
    case 0:
        func_800F2270(effect, sender, index, output);
        break;
    case 5:
    box = D_803B8254[*index].box;
    effect->x = box.values[1];
    effect->z = box.values[2];
    func_801074AC(effect->motion, box.values[1], box.values[2], box.values[8]);
    func_80109364(&D_803B8254[effect->motion], box.values[3] * D_80074E04, box.values[4] * D_80074E04,
        box.values[5] * D_80074E04, box.values[6] * D_80074E04);
        break;
    case 4:
        effect->active = 0;
        break;
    }
}

#include "span_1000/code_800A6864.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8008F4EC.h"
int func_800F2614(EffectKind18 *arg0, s32 *arg1) {
    if (arg0->frame >= 0x10) {
        *arg1 = 2;
    }
}

void func_800F2630(EffectHeader *owner, Vec3f *position, s16 angle)
{
    EffectKind18 *effect = func_8008AD10(1, 0x18, sizeof(EffectKind18));
    if (effect != 0) {
        effect->position = *position;
        effect->angle = angle;
        effect->owner = owner;
        effect->ownerSerial = owner->serial;
        effect->frame = 0;
    }
}

#ifdef NON_MATCHING
#include "game/effect_drawing.h"

void func_800F26B4(QueryObject *arg0) {
    struct {
        f32 sp28;
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        u8 reserved3C[4];
        u8 sp40;
        u8 sp41;
        u8 sp42;
        u8 sp43;
        u8 reserved44[4];
        u8 sp48;
        u8 sp49;
        u8 sp4A;
        u8 sp4B;
        u8 reserved4C[4];
        f32 sp50;
        f32 sp54;
        f32 sp58;
        u8 reserved5C[4];
        EffectMatrix16 sp60;
        s32 spA0;
        u8 reservedA4[4];
        EffectMatrix16 spA8;
        s32 spE8;
        s32 spEC;
        s32 spF0;
        s32 spF4;
        u8 tail[32];
    } local;
    f32 (*var_a3)[4];
    s32 *var_a1;
    s32 *var_a2_2;
    s32 *var_s0;
    s32 *var_s1;
    Scene *temp_a0;
    f32 *var_a2;
    f32 temp_f2;
    f32 var_a3_2;
    f32 var_f20;
    f32 var_f22;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2_3;
    s32 var_v0;

    var_a3 = local.sp60.m;
    var_a2 = &D_80074E08;
    do {
        var_a3[0][0] = (*(f32 *)((u8 *)(var_a2) + 0));
        var_a3[0][1] = (*(f32 *)((u8 *)(var_a2) + 4));
        var_a3[0][2] = (*(f32 *)((u8 *)(var_a2) + 8));
        var_a3[0][3] = (*(f32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3++;
    } while (var_a2 != (void *)((u8 *)&D_80074E08 + 0x40));
    local.spA0 = *(s32 *)var_a2;
    var_v0 = 0x10;
    if ((*(s32 *)((u8 *)(arg0) + 0x20)) == (*(QueryResult **)((u8 *)(arg0) + 0x1C))->unused[1]) {
        local.spA0 = 0;
        temp_v1 = (*(QueryResult **)((u8 *)(arg0) + 0x1C))->kind;
        if (D_802C3804[temp_v1].callback != NULL) {
            D_802C3804[temp_v1].callback((*(QueryResult **)((u8 *)(arg0) + 0x1C)), arg0, 6, NULL, &local.sp50);
        }
        local.sp30 = local.sp50 + (*(f32 *)((u8 *)(arg0) + 0xC));
        local.sp34 = local.sp54 + (*(f32 *)((u8 *)(arg0) + 0x10));
        local.sp38 = local.sp58 + (*(f32 *)((u8 *)(arg0) + 0x14));
        temp_v1_2 = (*(s32 *)((u8 *)(arg0) + 0x24));
        if (temp_v1_2 >= 7) {
            var_f20 = (f32) (temp_v1_2 - 6) / D_80074E4C;
            var_s1 = &D_auto_80139604;
            var_a1 = &D_auto_80139604;
            var_s0 = &D_auto_80139608;
            var_a2_2 = &D_auto_80139608;
            var_a3_2 = var_f20;
            var_f22 = (D_auto_80074E50 - var_f20) * D_auto_80074E54;
        } else {
            var_f20 = (f32) temp_v1_2 / D_auto_80074E58;
            var_s1 = &D_auto_80139600;
            var_a1 = &D_auto_80139600;
            var_s0 = &D_auto_80139604;
            var_a2_2 = &D_auto_80139604;
            var_a3_2 = var_f20;
            var_f22 = var_f20 * D_auto_80074E5C;
        }
        func_800AB24C(&local.sp40, var_a1, var_a2_2, var_a3_2);
        func_800AB24C(&local.sp48, var_s1, var_s0, var_f20);
        func_800A76A0(&local.sp60, &local.sp30);
        temp_f2 = (f32) (*(s32 *)((u8 *)(arg0) + 0x24)) * D_auto_80074E60;
        if (!(D_auto_80074E64 <= temp_f2)) {
            var_a2_3 = (s32) temp_f2;
        } else {
            var_a2_3 = (s32) (temp_f2 - D_auto_80074E64) | 0x80000000;
        }
        func_800A82B8(&local.sp60, &local.spA8, var_a2_3 & 0xFFFF);
        func_800A841C((f32 (*)[4]) &local.spA8, (f32 (*)[4]) &local.sp60, (*(u16 *)((u8 *)(arg0) + 0x18)));
        func_800A823C((f32 (*)[4]) &local.sp60, var_f22, var_f22, var_f22);
        temp_a0 = func_800821C0();
        local.spE8 = 0xFA000000;
        local.spF0 = 0xFB000000;
        local.spEC = (local.sp48 << 0x18) | (local.sp49 << 0x10) | (local.sp4A << 8) | local.sp4B;
        local.sp2C = local.sp30;
        local.sp28 = local.sp38;
        local.spF4 = (local.sp40 << 0x18) | (local.sp41 << 0x10) | (local.sp42 << 8) | local.sp43;
        func_80084DF4(temp_a0, D_auto_802D5AB6, &local.sp60, 0, 4, 0, &local.spE8, 2, &local.sp28, var_f22);
        var_v0 = (*(s32 *)((u8 *)(arg0) + 0x24)) + 1;
    }
    (*(s32 *)((u8 *)(arg0) + 0x24)) = var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800F26B4);
#endif
INCLUDE_ASM("span_1000", func_800F29EC);

#ifdef NON_MATCHING
typedef struct Record800F29F0A {
    u8 reserved00[0xC];
    f32 value0C;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    s16 value24;
    s16 value26;
    s8 value28;
    u8 reserved29[0x3];
    s32 value2C;
    s32 value30;
} Record800F29F0A;

typedef struct Record800F29F0B {
    f32 value00;
    f32 value04;
    f32 value08;
} Record800F29F0B;

s32 func_800F29F0(void *arg0, s32 arg1, s8 arg2, s32 arg3) {
    Record800F29F0B *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f20;
    u32 temp_s0;
    Record800F29F0A *temp_v0;

    temp_v0 = func_8008AD10(1U, 0xE, 0x34);
    temp_s0 = arg1 & 0xFFFF;
    if (temp_v0 != NULL) {
        temp_f20 = D_80074E70;
        temp_v0->value28 = arg2;
        temp_f0 = func_800F3AE0(temp_s0) * temp_f20;
        temp_v0->value1C = (f32) 1e+01f;
        temp_v0->value18 = temp_f0;
        temp_v0->value20 = (f32) (func_800F3B40(temp_s0) * temp_f20);
        temp_v0->value0C = (f32) arg0Record->value00;
        temp_v0->value10 = (f32) arg0Record->value04;
        temp_v0->value24 = 0xC8;
        temp_v0->value26 = 0;
        temp_v0->value2C = arg3;
        temp_v0->value30 = -1;
        temp_v0->value14 = (f32) arg0Record->value08;
        func_800796F0(0x14, 0);
        return 0;
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", func_800F29F0);
#endif

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_8008B1F0.h"

typedef struct BouncingEffect {
    u8 prefix[12];
    f32 pos[3], velocity[3];
    u16 timer, angle;
    u8 id;
    s32 ignore, sound;
} BouncingEffect;

s32 func_800798C0(s32);
extern f32 D_80074E78, D_auto_80074E7C, D_auto_80074E80, D_auto_80074E84;
extern f32 D_auto_80074E88, D_auto_80074E8C;

void func_800F2AE4(BouncingEffect *effect, s32 *state) {
    struct {
        s32 owner;
        f32 position[3], normal[2];
    } hit;
    f32 start[2], end[2], dot, drag;
    f32 *pos = effect->pos;
    f32 *v = effect->velocity;

    if (--effect->timer == 50) {
        effect->sound = func_800796F0(20, 0);
    }
    if (!effect->timer) {
        func_8008C2DC(effect->id);
        func_800798C0(effect->sound);
        func_800ED8C0((Unknown800ED8C0 *)pos, 8);
        func_800796F0(11, 0);
        *state = 2;
    }
    effect->angle += 0x800;
    v[1] -= D_80074E78;
    end[1] = pos[0] + v[0];
    end[0] = pos[2] + v[2];
    pos[1] += v[1];
    if (pos[1] <= D_auto_80074E7C) {
        v[1] = -v[1];
        pos[1] = D_auto_80074E7C;
        drag = D_auto_80074E80;
        if (D_auto_80074E84 < v[1]) {
            func_80085B4C(26, pos[0], pos[2]);
        }
    } else {
        drag = D_auto_80074E88;
    }
    v[0] -= v[0] * drag;
    v[2] -= v[2] * drag;
    start[0] = pos[2];
    start[1] = pos[0];
    if (func_8010874C(start, end, 16, &hit, effect->ignore)) {
        dot = hit.normal[1] * -v[0] + hit.normal[0] * -v[2];
        v[0] = 2.0f * (dot * hit.normal[1] + v[0]) - v[0];
        v[2] = 2.0f * (dot * hit.normal[0] + v[2]) - v[2];
        effect->angle = -effect->angle;
        effect->ignore = -1;
        v[0] -= v[0] * D_auto_80074E8C;
        v[2] -= v[2] * D_auto_80074E8C;
    } else {
        pos[0] = end[1];
        pos[2] = end[0];
    }
}
#else
INCLUDE_ASM("span_1000", func_800F2AE4);
#endif
#ifdef NON_MATCHING
void func_800F2D58(void *arg0) {
    struct {
        f32 sp18;
        f32 sp1C;
        f32 sp20;
        u8 reserved24[0x4];
        f32 sp28;
        u8 reserved2C[0x14];
        f32 sp40;
        u8 reserved44[0x4];
        f32 sp48;
    } local;
    f32 *var_a2;
    f32 *var_a3;
    f32 temp_f20;
    f32 temp_f22;
    s32 temp_a0;
    s32 temp_a1;

    var_a3 = &local.sp20;
    var_a2 = &D_80074E90;
    do {
        temp_a1 = (*(s32 *)((u8 *)(var_a2) + 0xC));
        (*(f32 *)((u8 *)(var_a3) + 0)) = (*(f32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = temp_a1;
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (&D_80074E90 + 0x40));
    *var_a3 = *var_a2;
    temp_f22 = func_800F3AE0((*(u16 *)((u8 *)(arg0) + 0x26)));
    temp_f20 = func_800F3B40((*(u16 *)((u8 *)(arg0) + 0x26)));
    func_800A76A0(&local.sp20, arg0 + 0xC);
    local.sp20 = temp_f20;
    local.sp48 = temp_f20;
    local.sp40 = temp_f22;
    local.sp28 = -temp_f22;
    temp_a0 = func_800821C0();
    local.sp1C = (*(f32 *)((u8 *)(arg0) + 0xC));
    local.sp18 = (*(f32 *)((u8 *)(arg0) + 0x14));
    func_80084A74(temp_a0, D_auto_802D5A7A, &local.sp20, 3, 0, &local.sp18);
}
#else
INCLUDE_ASM("span_1000", func_800F2D58);
#endif
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800F2E50(s8 value0C, s8 value0D, s8 value0E, s32 value10, s32 value18)
{
    Unknown800F2E50 *effect;

    effect = func_8008AD10(1, 0x19, sizeof(Unknown800F2E50));
    if (effect != 0) {
        effect->value0C = value0C;
        effect->value0D = value0D;
        effect->value0E = value0E;
        effect->value10 = value10;
        effect->value14 = 0;
        effect->value18 = value18;
    }
}
#include "game/sys_80076000.h"
void func_800F2ED4(EffectKind19 *effect, s32 *state)
{
    effect->frame++;
    if (effect->frame >= effect->frameLimit) {
        *state = 2;
    }
}

#ifdef NON_MATCHING
void func_800F2EFC(void *arg0) {
    s32 temp_t0;
    s32 var_s1;

    temp_t0 = (*(s32 *)((u8 *)(arg0) + 0x18));
    if (temp_t0 == -1) {
        var_s1 = 0;
        if (func_800EC644() != 0) {
            var_s1 = playerGetRecord(0U)->value0F4 == (s32) &D_auto_010001E0;
        }
        func_8008054C((*(u8 *)((u8 *)(arg0) + 0xC)), (*(u8 *)((u8 *)(arg0) + 0xD)), (*(u8 *)((u8 *)(arg0) + 0xE)), ~((s32) ((*(s32 *)((u8 *)(arg0) + 0x14)) << 8) / (s32) (*(s32 *)((u8 *)(arg0) + 0x10))) & 0xFF, var_s1);
        return;
    }
    func_80080580((*(u8 *)((u8 *)(arg0) + 0xC)), (*(u8 *)((u8 *)(arg0) + 0xD)), (*(u8 *)((u8 *)(arg0) + 0xE)), ~((s32) ((*(s32 *)((u8 *)(arg0) + 0x14)) << 8) / (s32) (*(s32 *)((u8 *)(arg0) + 0x10))) & 0xFF, temp_t0);
}
#else
INCLUDE_ASM("span_1000", func_800F2EFC);
#endif
#include "shared/bt_span_1000_code_800F29F0.h"







#include "span_1000/code_8008F4EC.h"


     /* extern */

void func_800F3014(s8 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4, u8 arg5, s32 arg6, s32 arg7) {
    EffectKind20 *effect;

    effect = func_8008AD10(1, 0x20, 0x20);
    if (effect != ((void *)0)) {
        effect->value0C = arg0;
        effect->value0D = arg1;
        effect->value0E = arg2;
        effect->value0F = arg3;
        effect->value10 = arg4;
        effect->value11 = arg5;
        effect->value14 = arg6;
        effect->value18 = 0;
        effect->value1C = arg7;
    }
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800F30C8(Unknown800F30C8 *effect, s32 *state) {
    Unknown800F30C8 *next;
    s32 mode;

    if (++effect->value18 < effect->value14) {
        return;
    }
    *state = 2;
    mode = effect->value1C;
    switch (mode) {
    case 0:
        return;
    case 1: {
        u8 a = effect->value0C[3];
        u8 b = effect->value0C[4];
        u8 c = effect->value0C[5];
        u8 d = effect->value0C[0];
        u8 e = effect->value0C[1];
        u8 g = effect->value0C[2];
        s32 duration = effect->value14;

        next = func_8008AD10(1, 0x20, 0x20);
        if (next == 0) {
            return;
        }
        next->value0C[0] = a;
        next->value0C[1] = b;
        next->value0C[2] = c;
        next->value0C[3] = d;
        next->value0C[4] = e;
        next->value0C[5] = g;
        next->value14 = duration;
        next->value18 = 0;
        next->value1C = mode;
        break;
    }
    case 2: {
        u8 r = func_800F38F4();
        u8 g = func_800F38F4();
        u8 b = func_800F38F4();
        u8 a = effect->value0C[3];
        u8 c = effect->value0C[4];
        u8 d = effect->value0C[5];
        s32 duration = effect->value14;
        s32 nextMode = effect->value1C;

        next = func_8008AD10(1, 0x20, 0x20);
        if (next == 0) {
            return;
        }
        next->value0C[0] = a;
        next->value0C[1] = c;
        next->value0C[2] = d;
        next->value0C[3] = r;
        next->value0C[4] = g;
        next->value0C[5] = b;
        next->value14 = duration;
        next->value18 = 0;
        next->value1C = nextMode;
        break;
    }
    }
}
void videoInterpolateFadeColor(Unknown800F3234 *fade) {
    s32 elapsed = fade->value18;
    s32 duration = fade->value14;

    videoSetFadeColor((u8)(fade->value0C + ((fade->value0F - fade->value0C) * elapsed) / duration),
                  (u8)(fade->value0D + ((fade->value10 - fade->value0D) * elapsed) / duration),
                  (u8)(fade->value0E + ((fade->value11 - fade->value0E) * elapsed) / duration));
}

#ifdef NON_MATCHING
typedef struct Record800F3344A {
    u8 reserved00[0xC];
    f32 value0C;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    s16 value24;
    s16 value26;
    s8 value28;
    u8 reserved29[0x3];
    s32 value2C;
} Record800F3344A;

typedef struct Record800F3344B {
    f32 value00;
    f32 value04;
    f32 value08;
} Record800F3344B;

s32 func_800F3344(void *arg0, s32 arg1, s8 arg2, s32 arg3) {
    Record800F3344B *arg0Record = arg0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f26;
    u32 temp_s0;
    Record800F3344A *temp_v0;

    temp_v0 = func_8008AD10(1U, 0xF, 0x30);
    temp_s0 = arg1 & 0xFFFF;
    if (temp_v0 != NULL) {
        temp_f26 = D_80074ED4;
        temp_v0->value28 = arg2;
        temp_f20 = func_800F3AE0(temp_s0);
        temp_f24 = 3e+01f;
        temp_f22 = 0.8f;
        temp_v0->value18 = (f32) (temp_f20 * temp_f24 * (func_800F3880(temp_f26) + temp_f22));
        temp_v0->value1C = (f32) ((func_800F3880(0.2f) + 0.9f) * 1e+01f);
        temp_f20_2 = func_800F3B40(temp_s0);
        temp_v0->value20 = (f32) (temp_f20_2 * temp_f24 * (func_800F3880(temp_f26) + temp_f22));
        temp_v0->value0C = (f32) arg0Record->value00;
        temp_v0->value10 = (f32) arg0Record->value04;
        temp_v0->value26 = 0;
        temp_v0->value24 = 0x50;
        temp_v0->value2C = arg3;
        temp_v0->value14 = (f32) arg0Record->value08;
        return 0;
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", func_800F3344);
#endif
