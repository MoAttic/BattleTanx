#include "include_asm.h"
#include "shared/bt_span_1000_code_8008B1F0.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8007A470.h"
#include "span_1000/code_80097038.h"

typedef struct Record800A1170A {
    u8 reserved00[0x1AE];
    u8 value1AE;
} Record800A1170A;

typedef struct Record800A1170B {
    u8 reserved00[0xD];
    u8 value0D;
    u8 reserved0E[0xE];
    f32 value1C;
    f32 value20;
    u8 reserved24[0xA];
    s16 value2E;
} Record800A1170B;

typedef struct Record800A1170C {
    u8 reserved00[0x1];
    u8 value01;
    u8 reserved02[0x22];
    f32 value24;
    u8 reserved28[0x4];
    f32 value2C;
} Record800A1170C;

void func_800A1170(void *arg0) {
    Record800A1170B *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f20;
    s16 *temp_v0_2;
    s16 *var_s1;
    s16 var_s6;
    s32 temp_v0;
    s32 var_s2;
    s32 var_s3;
    Record800A1170C *temp_v0_3;

    var_f20 = D_80072C78;
    temp_v0 = playerGetCount();
    var_s6 = 0xFF;
    var_s3 = 0;
    if (temp_v0 > 0) {
        do {
            temp_v0_2 = playerGetRecord(var_s3 & 0xFFFF);
            if (((Record800A1170A *)temp_v0_2)->value1AE != arg0Record->value0D) {
                var_s2 = 0;
                var_s1 = temp_v0_2;
                do {
                    temp_v0_3 = unitGetRecord(*var_s1);
                    if (temp_v0_3->value01 == 0) {
                        var_s2 += 1;
                    } else {
                        var_s2 += 1;
                        if (func_8009FB8C(temp_v0_3) != 0) {
                            temp_f2 = temp_v0_3->value24 - arg0Record->value20;
                            temp_f0 = temp_v0_3->value2C - arg0Record->value1C;
                            temp_f2_2 = (temp_f2 * temp_f2) + (temp_f0 * temp_f0);
                            if (temp_f2_2 < var_f20) {
                                var_f20 = temp_f2_2;
                                var_s6 = *var_s1;
                            }
                        }
                    }
                    var_s1 += 1;
                } while (var_s2 < 5);
            }
            var_s3 += 1;
        } while ((var_s3 & 0xFFFF) < temp_v0);
    }
    if ((f32) (s32) ((f32) (D_80125858 * D_80125858) * 0.92f) < var_f20) {
        arg0Record->value2E = 0xFF;
        return;
    }
    arg0Record->value2E = var_s6;
}
#else
INCLUDE_ASM("span_1000", func_800A1170);
#endif

#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_80107168.h"
#include <ultra64.h>
#include "game/sys_80076000.h"

s32 func_800A12E4(f32 x, f32 y, s32 sizeIndex)
{
    struct QueryResult *results[16];
    AreaBox box;
    s32 count;
    f32 half;
    half = D_80126038[sizeIndex] * D_80072C80;
    func_80109268(&box, x, y, -half, half, -half, half, 0);
    return !func_80107A14(&box, 16, results, &count);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"
static inline void build_box(AreaBox *box, f32 x, f32 y, f32 half)
{
    func_80109268(box, x, y, -half, half, -half, half, 0);
}

s32 func_800A137C(f32 x, f32 y, s32 unused2, s32 unused3, s32 sizeIndex)
{
    void *results[16];
    AreaBox box;
    s32 count;
    f32 half;

    half = D_80126038[sizeIndex] * D_80072C84;
    build_box(&box, x, y, half);
    return !func_80107A14(&box, 16, results, &count);
}
#ifdef NON_MATCHING
#include "span_1000/code_8008F4EC.h"


typedef struct PlacedEffect {
    EffectKind1B base;
    s8 value30;
    u8 sequence, value32, value33;
    s32 value34;
} PlacedEffect;

s32 func_800A1408(s32 owner, s32 id, s32 sizeIndex, u16 angle, PointZX *from,
                  PointZX *to, s32 check, s32 flags, s32 variant) {
    struct QueryResult *results[16];
    AreaBox box;
    s32 i, count, low, high;
    PlacedEffect *effect;
    EffectKind1B *base;
    f32 size;

    if (check) {
        for (i = 0; i < 2; i++) {
            size = D_80126038[sizeIndex] * D_80072C88;
            func_80109268(&box, from->x, from->z, -size, size, -size, size, 0);
            if (func_80107A14((struct QueryBox *)&box, 16, results, &count)) return -1;
        }
    }
    effect = func_8008AD10(1, 0x1B, 0x3C);
    if (!effect) return -1;
    base = &effect->base;
    effect->sequence = D_8012607C;
    D_8012607C = (D_8012607C + 1) % 16;
    effect->value32 = 0;
    base->value0D = owner;
    base->value10 = (u32)id >> 16;
    base->value12 = id;
    base->value14 = sizeIndex;
    base->point = *from;
    base->value18 = angle;
    base->value28 = 0;
    base->state = 0;
    effect->value33 = variant;
    effect->value30 = -1;
    base->remaining = D_auto_80126010[sizeIndex];
    func_800A1170(base);
    size = D_80126038[sizeIndex];
    low = size * D_auto_80072C8C;
    high = size * D_auto_80072C90;
    base->spatialHandle = func_80106D18((s32)base, base->point.x, base->point.z,
                                        low, high, low, high, 0xD6, 0);
    if ((u8)flags) base->state |= 4;
    effect->value34 = -1;
    base->value0E = 0;
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_800A1408);
#endif
INCLUDE_ASM("span_1000", func_800A16C0);
#ifdef NON_MATCHING
#include "game/contact_data.h"

void func_800A27D0(void *arg0, void *arg1, void *arg2, s32 *arg3) {
    s32 velocity[3];
    f32 point[3];
    PlayerRecord *temp_v0_3;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    u16 temp_v0_2;

    temp_v0 = (*(s32 *)((u8 *)(arg1) + 8));
    switch (temp_v0) {
    case 2:
    case 12:
    case 22:
    case 34:
    case 44:
        *arg3 = 0;
        temp_v0_2 = (*(u16 *)((u8 *)(arg0) + 0x2C)) - (*(s32 *)((u8 *)(arg2) + 0x10));
        (*(u16 *)((u8 *)(arg0) + 0x2C)) = temp_v0_2;
        if (((temp_v0_2 << 0x10) <= 0) && !((*(u8 *)((u8 *)(arg0) + 0xC)) & 1)) {
            velocity[0] = (*(s32 *)((u8 *)(&D_80072CCC) + 0));
            velocity[1] = (*(s32 *)((u8 *)(&D_80072CCC) + 4));
            velocity[2] = (*(s32 *)((u8 *)(&D_80072CCC) + 8));
            point[1] = 0;
            point[0] = (*(f32 *)((u8 *)(arg0) + 0x20));
            point[2] = (*(f32 *)((u8 *)(arg0) + 0x1C));
            func_800ED8C0((Unknown800ED8C0 *) &point[0], 5);
            func_8008EF1C(&point[0], &velocity[0], 0, (*(u16 *)((u8 *)(arg0) + 0x18)), 0, D_auto_80072D84, D_80125FB0[*(s32 *)((u8 *)arg0 + 0x14)], 1, D_80126038[(*(s32 *)((u8 *)(arg0) + 0x14))], (s32) playerGetRecord((*(u16 *)((u8 *)(arg0) + 0x12)))->soundClass);
            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) | 1);
            temp_v0_3 = playerGetRecord((*(u16 *)((u8 *)(arg2) + 0x16)));
            if (temp_v0_3->team != (*(u8 *)((u8 *)(arg0) + 0xD))) {
                temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x14));
                switch (temp_a0) {
                case 1:
                    func_800A59E8(temp_v0_3, 0x1F4);
                    return;
                case 0:
                    func_800A59E8(temp_v0_3, 0x64);
                    return;
                case 2:
                    func_800A59E8(temp_v0_3, 0x3E8);
                    return;
                case 3:
                    func_800A59E8(temp_v0_3, 0x9C4);
                    return;
                }
            }
        } else {
            temp_a1 = (*(s32 *)((u8 *)(arg1) + 8));
            if (temp_a1 != 0xC) {
                if (temp_a1 < 0xD) {
                    if (temp_a1 != 2) {
                        return;
                    }
                    goto block_21;
                }
                if (temp_a1 == 0x22) {
                    goto block_21;
                }
            } else {
block_21:
                if (((*(s32 *)((u8 *)(arg2) + 0x14)) != (*(s32 *)((u8 *)(arg0) + 0x10))) && ((*(s32 *)((u8 *)(arg0) + 0x34)) == -1)) {
                    (*(s32 *)((u8 *)(arg0) + 0x34)) = (s32) D_801B4AA8;
                    (*(s16 *)((u8 *)(arg0) + 0x38)) = (s16) ((*(u16 *)((u8 *)(arg2) + 0xC)) + 0x8000);
                    return;
                }
                return;
            }
        }
        break;
    case 6:
    case 37:
        *arg3 = 1;
        return;
    default:
        *arg3 = 0;
        break;
    }
}
#else
INCLUDE_ASM("span_1000", func_800A27D0);
#endif
void func_800A2A28(Unknown800A2A28 *object, s32 arg1, s32 arg2, Unknown800A2A28_1 *report)
{
    report->value00 = 1;
    report->value08 = object->value20;
    report->value04 = object->value1C;
}
#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_800F29F0.h"


typedef struct EffectImpact {
    PointZX point;
    s32 amount;
} EffectImpact;

static void effectPlayImpact(EffectKind1B *effect, f32 dx, f32 dz) {
    f32 position[3];
    u16 angle = 0;

    if (dx != 0.0f || dz != 0.0f) {
        angle = func_800F3BE4(-dz / sqrtf(dx * dx + dz * dz));
        if (dx > 0.0f) {
            angle = -angle;
        }
    }
    position[0] = effect->point.x;
    position[1] = 0.0f;
    position[2] = effect->point.z;
    func_80090428(D_auto_802D5A30[D_80125FB0[effect->value14]], position, 0,
                  effect->value18, 0, angle, playerGetRecord(effect->value12)->soundClass);
}

void func_800A2A44(EffectKind1B *effect, s32 unused, s32 input, s32 flags) {
    PointZX *point = (PointZX *)input;
    f32 dx = point->x - effect->point.x;
    f32 dz = point->z - effect->point.z;
    f32 distance = sqrtf(dx * dx + dz * dz);
    s32 damage = 50;

    if (distance <= D_80072D88) {
        damage += (s32)((D_auto_80072D8C - distance / D_80072D88) * D_auto_80072D90);
    }
    effect->remaining -= damage;
    if (effect->remaining <= 0) {
        effect->remaining = 0;
        effectPlayImpact(effect, dx, dz);
    }
}
#else
INCLUDE_ASM("span_1000", func_800A2A44);
#endif

#ifdef NON_MATCHING
void func_800A2C38(EffectKind1B *effect, s32 unused, s32 input) {
    EffectImpact *impact = (EffectImpact *)input;

    effect->remaining -= impact->amount;
    if (effect->remaining <= 0) {
        effect->remaining = 0;
        effectPlayImpact(effect, impact->point.x - effect->point.x, impact->point.z - effect->point.z);
    }
}
#else
INCLUDE_ASM("span_1000", func_800A2C38);
#endif

#ifdef NON_MATCHING
void func_800A2DC0(EffectKind1B *effect) {
    s32 vector[3];
    f32 position[3];

    vector[0] = D_80072CCC[0];
    vector[1] = D_80072CCC[1];
    vector[2] = D_80072CCC[2];
    effect->remaining = 0;
    position[1] = 0.0f;
    position[0] = effect->point.x;
    position[2] = effect->point.z;
    func_800ED8C0((Unknown800ED8C0 *)position, 5);
    func_8008EF1C(position, vector, 0, effect->value18, 0, D_80072D94,
                  D_80125FB0[effect->value14], 1, D_80126038[effect->value14],
                  playerGetRecord(effect->value12)->soundClass);
    effect->state |= 0x11;
}
#else
INCLUDE_ASM("span_1000", func_800A2DC0);
#endif

#include "shared/bt_span_1000_code_800A27D0.h"














#include "span_1000/code_800A27D0.h"


             /* extern */
   /* extern */





/* extern */

void func_800A2EA4(EffectKind1B *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4) {
    switch (arg2) {                                 /* irregular */
    case 0:
        func_800A27D0(arg0, arg1, arg3, arg4);
        return;
    case 2:
        arg4->valid = 1;
        arg4->x = arg0->point.x;
        arg4->z = arg0->point.z;
        return;
    case 3:
        func_800A2A44(arg0, 0, arg3, 0);
        break;
        return;
    case 7:
        func_800A2C38(arg0, arg1, arg3);
        return;
    }
}

INCLUDE_DATA("span_1000", D_800A2F48);
