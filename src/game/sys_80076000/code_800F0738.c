#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_80091A60.h"
#include "shared/bt_unit.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_8010BFDC.h"
static inline void release_gate(EffectKind21 *effect)
{
    SceneObject *object = &func_800821C0()->objects[effect->slot];
    if ((object->flags & 15) == 15) object->flags &= 240;
    func_8008B89C(effect);
}
void func_800F0738(EffectKind21 *effect, void *sender, void *input, void *output)
{
    struct QueryResult *message = sender;
    s32 *result = output;
    CombatUnit *unit;
    s32 now;
    switch (message->kind) {
    case 2:
    case 12:
    case 22:
    case 34:
        if (effect->flags & 4) break;
        effect->flags |= 2;
        release_gate(effect);
        *result = 0;
        break;
    case 0:
        if (effect->hits != 0) {
            unit = message->object;
            unit->value3D0 -= 6.0;
            if (effect->hits & 1) unit->value3D4 -= 2.0f;
            else unit->value3D4 += 2.0f;
            effect->hits--;
            if (effect->hits == 0) func_80106CCC(effect->motion, 0x10);
            *result = 0;
            break;
        }
        if (effect->count == 0) {
            release_gate(effect);
            effect->flags |= 4;
            func_800821C0()->objects[effect->slot].flags &= 15;
            now = D_801B4AA8;
            if (effect->lastTick + 10 < now) {
                *result = 5;
                effect->lastTick = now;
                break;
            }
        } else {
            now = D_801B4AA8;
            if (effect->lastTick + 10 < now) {
                *result = 4;
                effect->lastTick = now;
                break;
            }
        }
        *result = 1;
        break;
    default:
        *result = 1;
        break;
    }
}

INCLUDE_RODATA("span_1000", D_80074D20);
INCLUDE_DATA("span_1000", D_80074D28);
void func_800F0958(void *arg0, s32 unused1, s32 unused2, void *arg3) {
    void *temp_v0;

    if (!((*(u8 *)((u8 *)(arg0) + 0xC)) & 4)) {
        (*(s8 *)((u8 *)(arg3) + 0)) = 1;
        temp_v0 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58);
        (*(f32 *)((u8 *)(arg3) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
    }
}
#ifdef NON_MATCHING
void func_800F09D0(EffectKind21 *effect, void *sender, void *input, void *output) {
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    s16 var_v0_2;
    s32 var_v0;
    s32 var_v1;
    u8 *temp_a1;
    u8 temp_a0;
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = effect->flags;
    if (!(temp_v1 & 4)) {
        effect->flags = temp_v1 | 3;
        temp_v0 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + (effect->slot * 0x58);
        temp_f4 = (*(f32 *)((u8 *)(input) + 4)) - (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        var_v0 = 1;
        temp_f12 = (*(f32 *)((u8 *)(input) + 0)) - (*(f32 *)((u8 *)(temp_v0) + 0x48));
        if (temp_f4 == 0.0f) {
            var_v0 = 0;
        }
        var_v1 = 1;
        if (temp_f12 == 0.0f) {
            var_v1 = 0;
        }
        if ((var_v0 | var_v1) != 0) {
            effect->flags |= 8;
            if (-temp_f4 < 0.0f) {
                temp_f2 = (temp_f4 * temp_f4) + (temp_f12 * temp_f12);
                var_f0 = sqrtf(temp_f2);
                if (var_f0 != var_f0) {
                    var_f0 = sqrtf(temp_f2);
                }
                var_v0_2 = -func_800F3BE4(-temp_f12 / var_f0);
            } else {
                temp_f2_2 = (temp_f4 * temp_f4) + (temp_f12 * temp_f12);
                var_f0_2 = sqrtf(temp_f2_2);
                if (var_f0_2 != var_f0_2) {
                    var_f0_2 = sqrtf(temp_f2_2);
                }
                var_v0_2 = func_800F3BE4(-temp_f12 / var_f0_2);
            }
            effect->heading = var_v0_2;
        }
        temp_a1 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + (effect->slot * 0x58);
        temp_a0 = *temp_a1;
        if ((temp_a0 & 0xF) == 0xF) {
            *temp_a1 = temp_a0 & 0xF0;
        }
        func_8008B89C(effect);
    }
}
#else
INCLUDE_ASM("span_1000", func_800F09D0);
#endif
#ifdef NON_MATCHING
void func_800F0B60(EffectKind21 *effect, void *sender, void *input) {
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    s16 var_v0_2;
    s32 var_v0;
    s32 var_v1;
    u8 *temp_a1;
    u8 temp_a0;
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = effect->flags;
    if (!(temp_v1 & 4)) {
        effect->flags = temp_v1 | 3;
        temp_v0 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + (effect->slot * 0x58);
        temp_f4 = (*(f32 *)((u8 *)(input) + 4)) - (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        var_v0 = 1;
        temp_f12 = (*(f32 *)((u8 *)(input) + 0)) - (*(f32 *)((u8 *)(temp_v0) + 0x48));
        if (temp_f4 == 0.0f) {
            var_v0 = 0;
        }
        var_v1 = 1;
        if (temp_f12 == 0.0f) {
            var_v1 = 0;
        }
        if ((var_v0 | var_v1) != 0) {
            effect->flags |= 8;
            if (-temp_f4 < 0.0f) {
                temp_f2 = (temp_f4 * temp_f4) + (temp_f12 * temp_f12);
                var_f0 = sqrtf(temp_f2);
                if (var_f0 != var_f0) {
                    var_f0 = sqrtf(temp_f2);
                }
                var_v0_2 = -func_800F3BE4(-temp_f12 / var_f0);
            } else {
                temp_f2_2 = (temp_f4 * temp_f4) + (temp_f12 * temp_f12);
                var_f0_2 = sqrtf(temp_f2_2);
                if (var_f0_2 != var_f0_2) {
                    var_f0_2 = sqrtf(temp_f2_2);
                }
                var_v0_2 = func_800F3BE4(-temp_f12 / var_f0_2);
            }
            effect->heading = var_v0_2;
        }
        temp_a1 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + (effect->slot * 0x58);
        temp_a0 = *temp_a1;
        if ((temp_a0 & 0xF) == 0xF) {
            *temp_a1 = temp_a0 & 0xF0;
        }
        func_8008B89C(effect);
    }
}
#else
INCLUDE_ASM("span_1000", func_800F0B60);
#endif
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"
void func_800F0CF0(EffectKind21 *effect, void *sender, u32 message, void *input, PositionReport *report)
{
    SceneObject *object;
    switch (message) {
    case 0:
        func_800F0738(effect, sender, input, report);
        return;
    case 2:
        if (!(effect->flags & 4)) {
            report->valid = 1;
            object = &func_800821C0()->objects[effect->slot];
            report->x = object->x;
            report->z = object->z;
        }
        return;
    case 3:
        func_800F09D0(effect, 0, input, 0);
        return;
    case 7:
        func_800F0B60(effect, sender, input);
        break;
    }
}

#include <ultra64.h>
#include "game/sys_80076000.h"
void func_800F0DE0(EffectKind0C *effect, s32 *state)
{
    f32 remaining = effect->remaining - D_80074D20;
    s32 sound;

    effect->remaining = remaining;
    if (remaining <= 0.0f) {
        sound = effect->sound;
        if (sound != -1) {
            func_800796F0(sound, 0);
        }
        *state = 2;
    }
}

#ifdef NON_MATCHING
typedef struct BeamSegment {
    EffectHeader header;
    Vec3f position;
    u16 angle;
    f32 length;
} BeamSegment;

void func_8008463C(s32, s32, s32, s32, s32, void *, s32);

void func_800F0E4C(BeamSegment *effect) {
    EffectMatrix16 matrix = D_80074D28;
    EffectMatrix16 rotated = D_auto_80074D68;
    f32 corners[4][2];
    Scene *scene;

    matrix.m[2][2] = effect->length;
    func_800A841C(matrix.m, rotated.m, effect->angle);
    rotated.m[3][0] = effect->position.x;
    rotated.m[3][1] = effect->position.y;
    rotated.m[3][2] = effect->position.z;
    scene = func_800821C0();
    corners[0][0] = corners[3][0] = effect->position.z;
    corners[0][1] = corners[1][1] = effect->position.x;
    corners[2][1] = corners[3][1] = effect->position.x + func_800F3AE0(effect->angle) * effect->length;
    corners[1][0] = corners[2][0] = effect->position.z + func_800F3B40(effect->angle) * effect->length;
    func_8008463C((s32)scene, D_auto_802D5A44, (s32)&rotated, 3, 0, corners, 4);
}
#else
INCLUDE_ASM("span_1000", func_800F0E4C);
#endif
INCLUDE_ASM("span_1000", func_800F0FD8);
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8008F4EC.h"





s32 func_800F15A0(f32 *pos, s16 value18, s8 value1A, s16 value1C, s32 value20, s32 value24,
                         s32 value28, s32 value2C)
{
    EffectKind0D *effect;

    effect = func_8008AD10(1, 0xD, sizeof(EffectKind0D));
    if (effect == 0) {
        return -1;
    }
    effect->value0C = pos[0];
    effect->value10 = pos[1];
    effect->value14 = pos[2];
    effect->value18 = value18;
    effect->value1A = value1A;
    effect->value1C = value1C;
    effect->value20 = value20;
    effect->value24 = value24;
    effect->value28 = value28;
    effect->value2C = value2C;
    return 1;
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800F1670(Unknown800F1670 *spawn, s32 *state)
{
    if (spawn->value2C == 0) {
        func_800F0FD8(spawn->value0C, spawn->value18, spawn->value1A, spawn->value1C, spawn->value20,
                      spawn->value24, spawn->value28, 1);
        *state = 2;
        return;
    }
    spawn->value2C--;
}
#include "game/sys_80076000.h"
void func_800F16E4(EffectKind23 *effect, s32 *state)
{
    effect->age--;
    if (effect->age == 0) {
        *state = 2;
    }
}

#ifdef NON_MATCHING
u8 func_8008488C(Unknown8008488C_1 *, f32, f32, f32);
void func_80082AA8(Scene *, s16, void *, s32, s32, s32, void *, s32, void *);

void func_800F1708(EffectKind23 *effect) {
    EffectMatrix16 matrix = D_auto_80074D68;
    f32 width = D_80074DC4;
    f32 length = width;
    s32 half, i;
    Scene *scene;
    u32 color[2];
    u8 region;

    if (effect->mode == 0) {
        half = (u32)effect->life >> 1;
        if (effect->age < half) {
            return;
        }
        width = (f32)effect->age / effect->life * D_auto_80074DC8 + D_auto_80074DD0;
        length = (f32)(effect->life - effect->age) / half;
    } else if (effect->mode == 1) {
        length = D_auto_80074DD8;
        width = (f32)effect->age / effect->life;
    }
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = effect->axisA[i] * width;
        matrix.m[1][i] = effect->axisB[i] * width;
    }
    matrix.m[2][0] = length * (effect->end.x - effect->position.x);
    matrix.m[2][1] = length * (effect->end.y - effect->position.y);
    matrix.m[2][2] = length * (effect->end.z - effect->position.z);
    matrix.m[3][0] = effect->position.x;
    matrix.m[3][1] = effect->position.y;
    matrix.m[3][2] = effect->position.z;
    scene = func_800821C0();
    color[0] = 0xFA000000;
    color[1] = ((u32)effect->red << 24) | ((u32)effect->green << 16) |
               ((u32)effect->blue << 8) | 255;
    region = func_8008488C((Unknown8008488C_1 *)scene, effect->position.x, effect->position.z, 1.0f);
    func_80082AA8(scene, D_auto_802D5A44, &matrix, 3, 0, region, color, 1, &D_80125808);
}
#else
INCLUDE_ASM("span_1000", func_800F1708);
#endif
#ifdef NON_MATCHING
void func_800F195C(f32 *origin, f32 *position, s32 arg2, s32 arg3, u8 byte0, u8 byte1, u8 byte2) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    void *temp_v0;

    temp_v0 = func_8008AD10(1, 0x23, 0x44);
    if (temp_v0 != NULL) {
        (*(f32 *)((u8 *)(temp_v0) + 0xC)) = (f32) (*(f32 *)((u8 *)(origin) + 0));
        (*(f32 *)((u8 *)(temp_v0) + 0x10)) = (f32) (*(f32 *)((u8 *)(origin) + 4));
        (*(f32 *)((u8 *)(temp_v0) + 0x14)) = (f32) (*(f32 *)((u8 *)(origin) + 8));
        (*(f32 *)((u8 *)(temp_v0) + 0x18)) = (f32) (*(f32 *)((u8 *)(position) + 0));
        (*(f32 *)((u8 *)(temp_v0) + 0x1C)) = (f32) (*(f32 *)((u8 *)(position) + 4));
        (*(f32 *)((u8 *)(temp_v0) + 0x20)) = (f32) (*(f32 *)((u8 *)(position) + 8));
        (*(s8 *)((u8 *)(temp_v0) + 0x3D)) = (s8) arg2;
        (*(s8 *)((u8 *)(temp_v0) + 0x3C)) = (s8) arg2;
        (*(s8 *)((u8 *)(temp_v0) + 0x3E)) = (s8) arg3;
        temp_f4 = (*(f32 *)((u8 *)(temp_v0) + 0x18)) - (*(f32 *)((u8 *)(temp_v0) + 0xC));
        (*(u8 *)((u8 *)(temp_v0) + 0x3F)) = byte0;
        (*(u8 *)((u8 *)(temp_v0) + 0x40)) = byte1;
        (*(u8 *)((u8 *)(temp_v0) + 0x41)) = byte2;
        sp10 = temp_f4;
        temp_f0 = (*(f32 *)((u8 *)(temp_v0) + 0x1C)) - (*(f32 *)((u8 *)(temp_v0) + 0x10));
        sp14 = temp_f0;
        temp_f2 = (*(f32 *)((u8 *)(temp_v0) + 0x20)) - (*(f32 *)((u8 *)(temp_v0) + 0x14));
        temp_f6 = sqrtf((temp_f4 * temp_f4) + (temp_f0 * temp_f0) + (temp_f2 * temp_f2));
        sp18 = temp_f2;
        if (temp_f6 != 0.0f) {
            sp10 /= temp_f6;
            sp14 /= temp_f6;
            sp18 /= temp_f6;
            temp_f0_2 = (*(f32 *)((u8 *)(temp_v0) + 0x18)) - (*(f32 *)((u8 *)(temp_v0) + 0xC));
            sp24 = temp_f0_2;
            temp_f4_2 = (*(f32 *)((u8 *)(temp_v0) + 0x20)) - (*(f32 *)((u8 *)(temp_v0) + 0x14));
            temp_f6_2 = sqrtf((temp_f0_2 * temp_f0_2) + (temp_f4_2 * temp_f4_2));
            sp20 = temp_f4_2;
            if (temp_f6_2 != 0.0f) {
                temp_f0_3 = sp20 / temp_f6_2;
                sp20 = temp_f0_3;
                sp24 /= temp_f6_2;
                (*(f32 *)((u8 *)(temp_v0) + 0x28)) = 0.0f;
                (*(f32 *)((u8 *)(temp_v0) + 0x24)) = (f32) -temp_f0_3;
                (*(f32 *)((u8 *)(temp_v0) + 0x2C)) = sp24;
                (*(f32 *)((u8 *)(temp_v0) + 0x34)) = sqrtf(D_80074DDC - (sp14 * sp14));
                (*(f32 *)((u8 *)(temp_v0) + 0x30)) = (f32) (-sp10 * sp14);
                (*(f32 *)((u8 *)(temp_v0) + 0x38)) = (f32) (-sp18 * sp14);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800F195C);
#endif
#include "game/sys_80076000.h"
void func_800F1BB4(f32 *origin, u8 byte0, u8 byte1, u8 byte2) {
    f32 range = D_80074DE0;
    f32 offset = D_80074DE4;
    f32 position[3];
    s32 i;
    for (i = 0; i < 15; i++) {
        position[0] = origin[0] + func_800F3880(range) - offset;
        position[1] = origin[1] + func_800F3880(range) - offset;
        position[2] = origin[2] + func_800F3880(range) - offset;
        func_800F195C(origin, position, 12, 0, byte0, byte1, byte2);
    }
}

#ifdef NON_MATCHING
void func_800F1CA0(void *arg0, s32 *arg1) {
    struct {
        f32 sp20;
        f32 sp24;
        f32 sp28;
    } local;
    f32 temp_f20;
    f32 temp_f22;

    temp_f22 = D_auto_80074DEC;
    (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x1C)) - D_80074DE8);
    temp_f20 = D_auto_80074DF0;
    local.sp20 = ((*(f32 *)((u8 *)(arg0) + 0xC)) + (*(f32 *)((u8 *)(arg0) + 0x18)) + func_800F3880(temp_f22)) - temp_f20;
    local.sp24 = ((*(f32 *)((u8 *)(arg0) + 0x10)) + (*(f32 *)((u8 *)(arg0) + 0x1C)) + func_800F3880(temp_f22)) - temp_f20;
    local.sp28 = ((*(f32 *)((u8 *)(arg0) + 0x14)) + (*(f32 *)((u8 *)(arg0) + 0x20)) + func_800F3880(temp_f22)) - temp_f20;
    func_800F195C(arg0 + 0xC, &local.sp20, 0xC, 1, (u8) (s32) (*(u8 *)((u8 *)(arg0) + 0x24)), (u8) (s32) (*(u8 *)((u8 *)(arg0) + 0x25)), (u8) (s32) (*(u8 *)((u8 *)(arg0) + 0x26)));
    (*(f32 *)((u8 *)(arg0) + 0xC)) = local.sp20;
    (*(f32 *)((u8 *)(arg0) + 0x10)) = local.sp24;
    (*(f32 *)((u8 *)(arg0) + 0x14)) = local.sp28;
    if ((*(f32 *)((u8 *)(arg0) + 0x10)) < 0.0f) {
        *arg1 = 2;
    }
}
#else
INCLUDE_ASM("span_1000", func_800F1CA0);
#endif
s32 func_800F1DC4(Unknown800F1DC4 *a, Unknown800F1DC4 *b, s32 arg2, s32 arg3, u8 arg4)
{
    Unknown800F1DC4_1 *effect = func_8008AD10(1, 0x24, 0x28);

    if (effect == 0) {
        return -1;
    }
    effect->value0C = *a;
    effect->value18 = *b;
    effect->value24 = arg2;
    effect->value25 = arg3;
    effect->value26 = arg4;
    return 0;
}
#include "shared/bt_span_1000_code_800F29F0.h"

void func_800F1E74(Unknown800F1DC4 *origin) {
    Unknown800F1DC4 velocity;
    Unknown800F1E74 *effect;
    f64 scale;
    f32 sinPitch;
    u16 yaw;
    u16 pitch;
    s8 red;
    s8 green;
    s8 blue;
    s32 i;

    scale = D_80074DF8;
    for (i = 1; i < 7; i++) {
        yaw = func_800F38F4() % 65535;
        pitch = func_800F38F4() & 0x1FFF;
        sinPitch = func_800F3AE0(pitch);
        velocity.value00 = sinPitch * scale * func_800F3AE0(yaw);
        velocity.value04 = func_800F3B40(pitch) * scale;
        velocity.value08 = sinPitch * scale * func_800F3B40(yaw);
        red = (i & 1) ? -6 : 0;
        green = (i & 2) ? -6 : 0;
        blue = (i & 4) ? -6 : 0;
        effect = func_8008AD10(1, 0x24, 0x28);
        if (effect != 0) {
            effect->value0C = *origin;
            effect->value18 = velocity;
            effect->value24[0] = red;
            effect->value24[1] = green;
            effect->value24[2] = blue;
        }
    }
}
