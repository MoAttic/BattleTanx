#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#endif
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "span_1000/code_8008F4EC.h"

static inline s32 spawn_effect_kind_08(Vec3f *position, Vec3f *direction, s16 arg2, s16 arg3, u16 arg4, f32 scale, s32 arg6,
                         u8 arg7, f32 arg8, s32 arg9)
{
    EffectKind08 *effect;

    effect = func_8008AD10(1, 8, 0x40);
    if (effect == 0) {
        return -1;
    }
    effect->position = *position;
    effect->velocity = *direction;
    effect->scale = scale;
    effect->value24 = arg2;
    effect->value26 = arg3;
    effect->value28 = arg4;
    effect->value30 = arg6;
    effect->value34 = arg7;
    effect->value38 = arg9;
    effect->value3C = arg8;
    effect->velocity.x *= scale;
    effect->velocity.y *= scale;
    effect->velocity.z *= scale;
    return 0;
}
void func_8008F040(Vec3f *position, s32 count, f32 scale, s32 arg3) {
    Vec3f dir;
    f32 horizontal;
    u16 yaw;
    u16 pitch;
    u16 rx;
    u16 ry;
    u16 rz;
    s32 i;

    for (i = 0; i < count; i++) {
        yaw = func_800F38F4() % 0xFFFF;
        pitch = func_800F38F4() & 0x1FFF;
        horizontal = func_800F3AE0(pitch);
        dir.x = horizontal * 9.0f * func_800F3B40(yaw);
        dir.y = func_800F3B40(pitch) * 9.0f;
        dir.z = horizontal * 9.0f * func_800F3AE0(yaw);
        rx = func_800F38F4() % 0xFFFF;
        ry = func_800F38F4() % 0xFFFF;
        rz = func_800F38F4() % 0xFFFF;
        spawn_effect_kind_08(position, &dir, rx, ry, rz, scale, arg3, 0, 1.0f, 0);
    }
}

INCLUDE_RODATA("span_1000", D_80071C58);
INCLUDE_RODATA("span_1000", D_80071C64);
INCLUDE_RODATA("span_1000", D_80071C68);
INCLUDE_RODATA("span_1000", D_80071C6C);
INCLUDE_DATA("span_1000", D_80071C70);
#ifdef NON_MATCHING
void func_8008F248(void *arg0, s32 arg1, u16 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    u16 sp36;
    f32 sp3C;
    f32 sp44;
    f32 sp4C;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f30;
    f32 temp_fp;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 temp_ret_3;
    s32 temp_s0;
    s32 var_s1;
    void *temp_v0;

    temp_f28 = (*(f32 *)((u8 *)(arg0) + 4));
    temp_f26 = (*(f32 *)((u8 *)(arg0) + 0));
    sp3C = (*(f32 *)((u8 *)(arg0) + 0xC)) - temp_f28;
    sp44 = (*(f32 *)((u8 *)(arg0) + 8)) - temp_f26;
    sp4C = (*(f32 *)((u8 *)(arg0) + 0x1C)) - temp_f28;
    var_s1 = 0;
    temp_fp = (*(f32 *)((u8 *)(arg0) + 0x18)) - temp_f26;
    sp36 = arg2;
    if (arg1 > 0) {
        temp_f30 = D_80071C58;
        do {
            sp14 = arg3 + func_800F3880(arg4 - arg3);
            temp_f20 = func_800F3880(temp_f30);
            temp_f0 = func_800F3880(temp_f30);
            sp10 = temp_f28 + (sp3C * temp_f20) + (sp4C * temp_f0);
            sp18 = temp_f26 + (sp44 * temp_f20) + (temp_fp * temp_f0);
            temp_ret = func_800F38F4();
            temp_ret_2 = func_800F38F4();
            temp_ret_3 = func_800F38F4();
            temp_s0 = ((sp36 + (func_800F38F4() & 0xFFF)) - 0x800) & 0xFFFF;
            sp20 = func_800F3AE0(temp_s0) * 9.0f;
            sp28 = func_800F3B40(temp_s0) * 9.0f;
            sp24 = func_800F3880(D_auto_80071C5C) + D_auto_80071C60;
            temp_v0 = func_8008AD10(1, 8, 0x40);
            var_s1 += 1;
            if (temp_v0 != NULL) {
                (*(f32 *)((u8 *)(temp_v0) + 0xC)) = sp10;
                (*(f32 *)((u8 *)(temp_v0) + 0x10)) = sp14;
                (*(f32 *)((u8 *)(temp_v0) + 0x14)) = sp18;
                (*(f32 *)((u8 *)(temp_v0) + 0x18)) = sp20;
                (*(f32 *)((u8 *)(temp_v0) + 0x1C)) = sp24;
                (*(f32 *)((u8 *)(temp_v0) + 0x20)) = sp28;
                (*(f32 *)((u8 *)(temp_v0) + 0x2C)) = arg5;
                (*(s16 *)((u8 *)(temp_v0) + 0x24)) = (s16) (temp_ret % 65535);
                (*(s16 *)((u8 *)(temp_v0) + 0x26)) = (s16) (temp_ret_2 % 65535);
                (*(s16 *)((u8 *)(temp_v0) + 0x28)) = (s16) (temp_ret_3 % 65535);
                (*(s8 *)((u8 *)(temp_v0) + 0x34)) = 0;
                (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0;
                (*(f32 *)((u8 *)(temp_v0) + 0x3C)) = temp_f30;
                (*(s32 *)((u8 *)(temp_v0) + 0x30)) = arg6;
                (*(f32 *)((u8 *)(temp_v0) + 0x18)) = (f32) ((*(f32 *)((u8 *)(temp_v0) + 0x18)) * arg5);
                (*(f32 *)((u8 *)(temp_v0) + 0x1C)) = (f32) ((*(f32 *)((u8 *)(temp_v0) + 0x1C)) * arg5);
                (*(f32 *)((u8 *)(temp_v0) + 0x20)) = (f32) ((*(f32 *)((u8 *)(temp_v0) + 0x20)) * arg5);
            }
        } while (var_s1 < arg1);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008F248);
#endif
#include "game/sys_80076000.h"
void func_8008F4EC(f32 *max, f32 *min, FrameVertex *vertices, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (vertices[i].ob[0] < min[0]) {
            min[0] = vertices[i].ob[0];
        }
        if (vertices[i].ob[1] < min[1]) {
            min[1] = vertices[i].ob[1];
        }
        if (vertices[i].ob[2] < min[2]) {
            min[2] = vertices[i].ob[2];
        }
        if (max[0] < vertices[i].ob[0]) {
            max[0] = vertices[i].ob[0];
        }
        if (max[1] < vertices[i].ob[1]) {
            max[1] = vertices[i].ob[1];
        }
        if (max[2] < vertices[i].ob[2]) {
            max[2] = vertices[i].ob[2];
        }
    }
}

#ifdef NON_MATCHING
void func_8008F5D4(void *arg0, void *arg1, void *arg2) {
    struct {
        f32 sp10;
        f32 sp14;
        f32 sp18;
        u8 reserved1C[0x4];
        f32 sp20;
        f32 sp24;
        f32 sp28;
    } local;
    s32 *temp_a0;
    s32 *var_s0;

    local.sp10 = (*(f32 *)((u8 *)(&D_80071C64) + 0));
    local.sp14 = (*(f32 *)((u8 *)(&D_80071C64) + 4));
    local.sp18 = (*(f32 *)((u8 *)(&D_80071C64) + 8));
    local.sp20 = (*(f32 *)((u8 *)(&D_80071C70) + 0));
    local.sp24 = (*(f32 *)((u8 *)(&D_80071C70) + 4));
    local.sp28 = (*(f32 *)((u8 *)(&D_80071C70) + 8));
    temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x580)) + ((*(s32 *)((u8 *)(arg1) + 4)) * 8);
    if (*temp_a0 != 0xB8000000) {
        var_s0 = temp_a0;
        do {
            if ((*(u8 *)((u8 *)(var_s0) + 0)) == 4) {
                func_8008F4EC(&local.sp20, &local.sp10, (*(s32 *)((u8 *)(var_s0) + 4)), (u16) (*(u16 *)((u8 *)(var_s0) + 2)) >> 0xA);
            }
            var_s0 += 2;
        } while (*var_s0 != 0xB8000000);
    }
    (*(f32 *)((u8 *)(arg2) + 0)) = (f32) ((local.sp10 + local.sp20) / D_80071C7C);
    (*(f32 *)((u8 *)(arg2) + 4)) = (f32) ((local.sp14 + local.sp24) / D_80071C7C);
    (*(f32 *)((u8 *)(arg2) + 8)) = (f32) ((local.sp18 + local.sp28) / D_80071C7C);
}
#else
INCLUDE_ASM("span_1000", func_8008F5D4);
#endif
#ifdef NON_MATCHING
#include "game/effect_drawing.h"

void func_8008F6F4(f32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 angleX, s32 angleY, s32 angleZ, s32 arg7, s32 arg8, s32 arg9, f32 arg10, void *part, s32 arg12, s32 arg13) {
    struct {
        Vec3f sp10;
        u8 reserved1C[4];
        f32 sp20[16];
        f32 sp60;
        f32 sp64;
        f32 sp68;
        u8 reserved6C[4];
        f32 sp70;
        f32 sp74;
        f32 sp78;
        u8 reserved7C[10];
        u16 sp86;
        u8 reserved88[6];
        u16 sp8E;
        u8 reserved90[6];
        u16 sp96;
        u8 reserved98[6];
        u16 sp9E;
        u8 reservedA0[6];
        u16 spA6;
        u8 tail[32];
    } local;
    s32 *var_a2;
    Scene *temp_v0_2;
    f32 *var_a3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f24;
    f32 temp_f26;
    f32 var_f20;
    s32 *temp_a0;
    s32 *var_s0;
    s32 temp_s0;
    u32 temp_s0_2;
    u32 temp_s0_3;
    u32 temp_s2_2;
    void *temp_s2;
    void *temp_v0;

    local.sp96 = (u16) arg3;
    var_a3 = &local.sp20[0];
    local.sp8E = (u16) arg2;
    local.sp9E = (u16) arg7;
    var_a2 = &D_80071C80;
    local.sp86 = (u16) arg1;
    local.spA6 = (u16) arg8;
    do {
        (*(f32 *)((u8 *)(var_a3) + 0)) = (*(f32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (void *)((u8 *)&D_80071C80 + 0x40));
    temp_v0 = func_8008AD10(1U, 0x11, 0x48);
    if (temp_v0 != NULL) {
        (*(f32 *)((u8 *)(temp_v0) + 0xC)) = (f32) (*(f32 *)((u8 *)(arg0) + 0));
        (*(f32 *)((u8 *)(temp_v0) + 0x10)) = (f32) (*(f32 *)((u8 *)(arg0) + 4));
        (*(f32 *)((u8 *)(temp_v0) + 0x14)) = (f32) (*(f32 *)((u8 *)(arg0) + 8));
        (*(u8 *)((u8 *)(temp_v0) + 0x40)) = (u8) arg13;
        (*(u16 *)((u8 *)(temp_v0) + 0x36)) = (u16) angleX;
        (*(u16 *)((u8 *)(temp_v0) + 0x38)) = (u16) angleY;
        (*(u16 *)((u8 *)(temp_v0) + 0x3A)) = (u16) angleZ;
        (*(void **)((u8 *)(temp_v0) + 0x44)) = part;
        (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = arg12;
        if (part != NULL) {
            temp_s2 = temp_v0 + 0x18;
            temp_v0_2 = func_800821C0();
            local.sp60 = (*(f32 *)((u8 *)(&D_80071C64) + 0));
            local.sp64 = (*(f32 *)((u8 *)(&D_80071C64) + 4));
            local.sp68 = (*(f32 *)((u8 *)(&D_80071C64) + 8));
            local.sp70 = (*(f32 *)((u8 *)(&D_80071C70) + 0));
            local.sp74 = (*(f32 *)((u8 *)(&D_80071C70) + 4));
            local.sp78 = (*(f32 *)((u8 *)(&D_80071C70) + 8));
            temp_a0 = temp_v0_2->parts + ((*(s32 *)((u8 *)(part) + 4)) * 8);
            if (*temp_a0 != 0xB8000000) {
                var_s0 = temp_a0;
                do {
                    if ((*(u8 *)((u8 *)(var_s0) + 0)) == 4) {
                        func_8008F4EC(&local.sp70, &local.sp60, (*(FrameVertex **)((u8 *)(var_s0) + 4)), (s32) ((u16) (*(u16 *)((u8 *)(var_s0) + 2)) >> 0xA));
                    }
                    var_s0 += 2;
                } while (*var_s0 != 0xB8000000);
            }
            (*(f32 *)((u8 *)(temp_v0) + 0x18)) = (f32) ((local.sp60 + local.sp70) / D_80071CC0);
            (*(f32 *)((u8 *)(temp_s2) + 4)) = (f32) ((local.sp64 + local.sp74) / D_80071CC0);
            (*(f32 *)((u8 *)(temp_s2) + 8)) = (f32) ((local.sp68 + local.sp78) / D_80071CC0);
        } else {
            (*(f32 *)((u8 *)(temp_v0) + 0x18)) = 0.0f;
            (*(f32 *)((u8 *)(temp_v0) + 0x1C)) = 0.0f;
            (*(f32 *)((u8 *)(temp_v0) + 0x20)) = 0.0f;
        }
        temp_s0 = (local.sp9E + (func_800F38F4() & 0x1FFF)) - 0x1000;
        temp_s2_2 = ((u16) arg9 + (func_800F38F4() % (u32) (local.spA6 - (u16) arg9))) & 0xFFFF;
        temp_f20 = func_800F3AE0(temp_s2_2);
        if ((u8) arg13 & 8) {
            temp_f22 = D_auto_80071CC4;
            temp_f24 = D_auto_80071CC8;
            temp_s0_2 = temp_s0 & 0xFFFF;
            (*(f32 *)((u8 *)(temp_v0) + 0x28)) = (f32) ((func_800F3880(temp_f22) + temp_f24) * D_auto_80071CCC);
            temp_f26 = D_auto_80071CD0;
            temp_f20_2 = func_800F3AE0(temp_s0_2);
            (*(f32 *)((u8 *)(temp_v0) + 0x24)) = (f32) (temp_f20_2 * temp_f26 * (func_800F3880(temp_f22) + temp_f24));
            temp_f20_3 = func_800F3B40(temp_s0_2);
            var_f20 = temp_f20_3 * temp_f26 * (func_800F3880(temp_f22) + temp_f24);
        } else {
            temp_f22_2 = D_auto_80071CD4;
            temp_f20_4 = temp_f20 * temp_f22_2;
            temp_s0_3 = temp_s0 & 0xFFFF;
            (*(f32 *)((u8 *)(temp_v0) + 0x24)) = (f32) (temp_f20_4 * func_800F3AE0(temp_s0_3) * arg10);
            (*(f32 *)((u8 *)(temp_v0) + 0x28)) = (f32) (func_800F3B40(temp_s2_2) * temp_f22_2);
            var_f20 = temp_f20_4 * func_800F3B40(temp_s0_3) * arg10;
        }
        (*(f32 *)((u8 *)(temp_v0) + 0x2C)) = var_f20;
        func_800A7800((f32 (*)[4]) &local.sp20[0], local.sp96, local.sp8E, local.sp86);
        func_800A7D10((f32 (*)[4]) &local.sp20[0], temp_v0 + 0x18, &local.sp10);
        (*(f32 *)((u8 *)(temp_v0) + 0xC)) = (f32) ((*(f32 *)((u8 *)(temp_v0) + 0xC)) + (*(f32 *)&local.sp10));
        (*(f32 *)((u8 *)(temp_v0) + 0x10)) = (f32) ((*(f32 *)((u8 *)(temp_v0) + 0x10)) + local.sp10.y);
        (*(f32 *)((u8 *)(temp_v0) + 0x1C)) = (f32) -(*(f32 *)((u8 *)(temp_v0) + 0x1C));
        (*(f32 *)((u8 *)(temp_v0) + 0x20)) = (f32) -(*(f32 *)((u8 *)(temp_v0) + 0x20));
        (*(f32 *)((u8 *)(temp_v0) + 0x18)) = (f32) -(*(f32 *)((u8 *)(temp_v0) + 0x18));
        (*(u16 *)((u8 *)(temp_v0) + 0x30)) = local.sp86;
        (*(u16 *)((u8 *)(temp_v0) + 0x32)) = local.sp8E;
        (*(u16 *)((u8 *)(temp_v0) + 0x34)) = local.sp96;
        (*(f32 *)((u8 *)(temp_v0) + 0x14)) = (f32) ((*(f32 *)((u8 *)(temp_v0) + 0x14)) + local.sp10.z);
        if ((u8) arg13 & 8) {
            (*(f32 *)((u8 *)(temp_v0) + 0x10)) = (f32) ((*(f32 *)((u8 *)(temp_v0) + 0x10)) - func_800F3880(D_auto_80071CD8));
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8008F6F4);
#endif
#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8008FB1C(Unknown8008FB1C *d, s32 *state) {
    u8 flags;

    if (d->value40 & 8) {
        if (!(func_800F38F4() & 0xF)) {
            d->value24[0] = -d->value24[0];
            d->value24[2] = -d->value24[2];
        }
    } else {
        d->value24[1] -= D_80071CDC;
    }
    flags = d->value40;
    d->value0C[0] += d->value24[0];
    d->value0C[1] += d->value24[1];
    d->value0C[2] += d->value24[2];
    if (flags & 2) {
        d->value40 = flags ^= 4;
        if (flags & 4) {
            func_800ED8C0(d->value0C, (flags & 0x10) ? 0x19 : 0x15);
        }
    }
    if ((!(d->value24[1] < 0.0f) || (!(d->value40 & 1) && ((d->value40 & 0xA) || (func_800F38F4() & 7)))) && (d->value0C[1] > 0.0f)) {
        d->value30[0] += d->value36[0];
        d->value30[1] += d->value36[1];
        d->value30[2] += d->value36[2];
        return;
    }
    *state = 2;
}
#include "shared/bt_span_1000_code_8008011C.h"

void func_8008FC9C(Unknown8008FC9C_1 *obj) {
    Unknown8008FC9C xf = D_80071C04;
    s32 session;

    if (obj->value44 != 0) {
        session = func_800821C0();
        func_800A86E4(&xf, obj->value18, obj->value0C, obj->value34, obj->value32, obj->value30);
        func_80085978(session, obj->value44, &xf, obj->value0C, obj->value3C);
    }
}
#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_80107168.h"

extern f32 D_80071CE0, D_auto_80071CE4;

void func_8008FD6C(QueryObject *object, s32 *state) {
    f32 pos[3];
    PointZX center;
    QueryResult *hits[32];
    s32 request[8], reply[4];
    s32 count, i, model, flags, a, b, c, angle, mode;
    Scene *scene;
    SceneObject *item;
    u8 *group;
    u8 *options = (u8 *)object + 0x1D;
    u16 *heading = (u16 *)((u8 *)object + 0x1E);
    u16 first;
    u32 random;

    pos[0] = ((s32 *)object)[3];
    pos[1] = 0.0f;
    pos[2] = ((s32 *)object)[4];
    if (!(*options & 1)) {
        if (*options & 16) {
            if (!(*options & 8)) {
                center.x = pos[0];
                center.z = pos[2];
                func_800ED8C0((Unknown800ED8C0 *)pos, 22);
                func_8009F958(object, &center, 108.0f, 20.0f, 255);
            }
        } else {
            func_800ED8C0((Unknown800ED8C0 *)pos, 5);
        }
        func_80107A14(&D_803B8254[object->index].box, 0x100, hits, &count);
        for (i = 0; i < count; i++) {
            if ((u32)hits[i] >= 4 && D_802C3804[hits[i]->kind].callback) {
                D_802C3804[hits[i]->kind].callback(hits[i], object, 0, request, reply);
            }
        }
    }
    if ((((u32 *)object)[7] & 0xC0000) == 0x40000) {
        func_800ED8C0((Unknown800ED8C0 *)pos, 20);
        func_80085B4C(4, pos[0], pos[2]);
    }
    *options &= ~8;
    scene = func_800821C0();
    item = &scene->objects[((s32 *)object)[5]];
    model = item->model;
    if (item->alternateModel != -1) {
        model = ((u16 *)scene->reserved56C)[2 * item->alternateModel + 1] + 1;
    }
    group = (u8 *)scene->modelGroups + ((u16 *)scene->modelRefs)[6 * model + 1] * 4;
    first = ((u16 *)group)[1];
    for (i = 0; i < group[0]; i++) {
        flags = item->flags & 15;
        if (flags >= 14) {
            flags = 0;
        }
        a = func_800F38F4() % 1280;
        b = func_800F38F4() % 1280;
        c = func_800F38F4() % 1280;
        if ((u8)((u32 *)object)[7]) {
            func_8008F6F4(pos, 0, item->heading, 0, a, b, c, *heading, 0x4000, 0x2000,
                          D_80071CE0, &scene->modelParts[first + i], flags, *options & 1);
        } else {
            angle = func_800F38F4() % 65535;
            mode = 1;
            if (!(*options & 1)) {
                random = func_800F38F4();
                mode = random % (u32)(func_8007AAA0() * 8) == 0 ? 2 : 0;
            }
            func_8008F6F4(pos, 0, item->heading, 0, a, b, c, angle, 0x2000, 0,
                          D_auto_80071CE4, &scene->modelParts[first + i], flags, mode);
        }
    }
    func_80107170(object->index);
    *state = 2;
    item->flags &= 15;
}
#else
INCLUDE_ASM("span_1000", func_8008FD6C);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800F29F0.h"

void func_800902BC(f32 *arg0, s32 count) {
    s32 i;
    s32 angleX;
    s32 angleY;
    s32 angleZ;
    s32 spin;

    for (i = 0; i < count; i++) {
        angleX = (func_800F38F4() % 1280) & 0xFFFF;
        angleY = (func_800F38F4() % 1280) & 0xFFFF;
        angleZ = (func_800F38F4() % 1280) & 0xFFFF;
        spin = (func_800F38F4() % 65535) & 0xFFFF;
        func_8008F6F4(arg0, 0, 0, 0, angleX, angleY, angleZ, spin, 0x2000, 0,
                          D_80071CE8, 0, 0, 0x12);
    }
}

#ifdef NON_MATCHING
void func_80090428(s32 arg0, f32 *arg1, u16 arg2, s32 arg3, u16 arg4, u16 arg5, s32 arg6) {
    f32 *sp3C;
    u16 sp46;
    s32 temp_s0;
    s32 temp_s1;
    s32 var_s2;
    void *temp_s3;
    void *temp_v0;

    sp3C = arg1;
    sp46 = arg2;
    temp_v0 = func_800821C0();
    temp_s3 = (*(s32 *)((u8 *)(temp_v0) + 0x574)) + ((*(u16 *)((u8 *)(((*(s32 *)((u8 *)(temp_v0) + 0x570)) + (arg0 * 0xC))) + 2)) * 4);
    var_s2 = 0;
    if ((s32) (*(u8 *)((u8 *)(temp_s3) + 0)) > 0) {
        do {
            temp_s1 = (func_800F38F4() % 1280) & 0xFFFF;
            temp_s0 = (func_800F38F4() % 1280) & 0xFFFF;
            func_8008F6F4(sp3C, (s32) sp46, arg3 & 0xFFFF, arg4 & 0xFFFF, temp_s1, temp_s0, (func_800F38F4() % 1280) & 0xFFFF, (s32) arg5, 0x4000, 0x2000, D_80071CEC, (*(s32 *)((u8 *)(temp_v0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s3) + 2)) + var_s2) * 0xC), arg6, 0);
            var_s2 += 1;
        } while (var_s2 < (s32) (*(u8 *)((u8 *)(temp_s3) + 0)));
    }
}
#else
INCLUDE_ASM("span_1000", func_80090428);
#endif
#ifdef NON_MATCHING
void func_800905D8(s32 sound, f32 *position, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    f32 *sp3C;
    u16 sp46;
    u16 sp4E;
    u16 sp56;
    s32 temp_a0;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 temp_ret_3;
    s32 temp_ret_4;
    s32 temp_s6;
    s32 var_a1;
    s32 var_s1;
    void *temp_s5;
    void *temp_v0;

    sp3C = position;
    sp46 = (u16) arg2;
    sp4E = (u16) arg3;
    sp56 = (u16) arg4;
    temp_v0 = func_800821C0();
    temp_s5 = (*(s32 *)((u8 *)(temp_v0) + 0x574)) + ((*(u16 *)((u8 *)(((*(s32 *)((u8 *)(temp_v0) + 0x570)) + (sound * 0xC))) + 2)) * 4);
    var_s1 = 0;
    if ((s32) (*(u8 *)((u8 *)(temp_s5) + 0)) > 0) {
        temp_s6 = (u8) arg6 & 0xFF;
        do {
            temp_ret = func_800F38F4();
            temp_ret_2 = func_800F38F4();
            temp_ret_3 = func_800F38F4();
            temp_ret_4 = func_800F38F4();
            temp_a0 = temp_ret_4 / 65535;
            if (temp_s6 == 0) {
                var_a1 = ((func_800F38F4() & 7) == 0) * 2;
            } else {
                var_a1 = temp_s6;
            }
            func_8008F6F4(sp3C, (s32) sp46, (s32) sp4E, (s32) sp56, (temp_ret % 1280) & 0xFFFF, (temp_ret_2 % 1280) & 0xFFFF, (temp_ret_3 % 1280) & 0xFFFF, (temp_ret_4 % 65535) & 0xFFFF, 0x2000, 0, D_80071CF0, (*(s32 *)((u8 *)(temp_v0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s5) + 2)) + var_s1) * 0xC), arg5, var_a1);
            var_s1 += 1;
        } while (var_s1 < (s32) (*(u8 *)((u8 *)(temp_s5) + 0)));
    }
}
#else
INCLUDE_ASM("span_1000", func_800905D8);
#endif
#include "shared/bt_span_1000_code_8008F248.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "span_1000/code_8008F4EC.h"

/* func_8008AD10: types.abi.declared: reuse existing C; propagated semantic conflicts remain named */
/* func_80106D18: types.abi.declared: reuse existing C; propagated semantic conflicts remain named; types.abi.draft_words: complete O32 argument slots, including caller stack operands */

/* types.abi.stack_argument: func_80106D18: stack16: all mapped call sites prove the operand */
/* types.abi.stack_argument: func_80106D18: stack20: all mapped call sites prove the operand */
/* types.abi.stack_argument: func_80106D18: stack24: all mapped call sites prove the operand */
                                                  /* size = 0x50 */

s32 func_800907CC(s32 arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s8 arg8) {
    EffectKind12 *effect;

    effect = func_8008AD10(0, 0x12, 0x20);
    if (effect == 0) {
        return -1;
    }
    effect->value14 = arg0;
    effect->value1D = arg8;
    effect->value18 = func_80106D18((s32) effect, arg1, arg2, arg4, arg5, arg6, arg7, (arg8 & 1) ? 0x20 : 0xF95F, arg3 & 0xFFFF);
    effect->value0C = arg1;
    effect->value10 = arg2;
    effect->value1C = 0;
    return 0;
}

void func_800908CC(Unknown800908CC *effect, void *unused1, void *unused2, Unknown800A0908_1 *report)
{
    report->value00 = 1;
    report->value08 = effect->value0C;
    report->value04 = effect->value10;
}
void func_800908F0(Unknown800908F0 *entity, s32 unused, f32 *target) {
    f32 dx = target[1] - (f32)entity->value0C;
    f32 dz = target[0] - (f32)entity->value10;

    if ((dx != 0.0f) | (dz != 0.0f)) {
        entity->value1C = 1;
        if (-dx < 0.0f) {
            entity->value1E = -func_800F3BE4(-dz / sqrtf(dx * dx + dz * dz));
        } else {
            entity->value1E = func_800F3BE4(-dz / sqrtf(dx * dx + dz * dz));
        }
    }
    entity->value1D |= 8;
    func_8008B89C(entity);
}
void func_80090A0C(Unknown80090A0C *mover, s32 unused, Unknown80090A0C_1 *point) {
    f32 dy = point->value04 - (f32)mover->value0C;
    f32 dx = point->value00 - (f32)mover->value10;
    s16 heading;

    if (dy != 0.0f || dx != 0.0f) {
        mover->value1C = 1;
        if (-dy < 0.0f) {
            heading = -func_800F3BE4(-dx / sqrtf(dy * dy + dx * dx));
        } else {
            heading = func_800F3BE4(-dx / sqrtf(dy * dy + dx * dx));
        }
        mover->value1E = heading;
    }
    func_8008B89C(mover);
}
#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_8008B1F0.h"

void func_80090B1C(u8 *effect, EffectContact *sender, u8 *hit, s32 *result) {
    switch (sender->header.kind) {
    case 34:
        if ((effect[0x1D] & 4) && !hit[0x18]) {
            break;
        }
        /* fall through */
    case 2:
    case 12:
    case 22:
        func_8008B89C(effect);
        *result = 0;
        break;
    case 0:
        func_80099CD8(sender->unit, 0x23);
        effect[0x1C] = 1;
        *(u16 *)(effect + 0x1E) = *(u16 *)(hit + 0xC);
        func_8008B89C(effect);
        *result = 4;
        break;
    case 5:
    case 18:
        func_8008B89C(effect);
        break;
    }
}
#else
INCLUDE_ASM("span_1000", func_80090B1C);
#endif

#ifdef NON_MATCHING
typedef struct ImpactMarker {
    u8 prefix[12];
    s32 x, z;
    u8 reserved[8];
    u8 active, flags;
    s16 angle;
} ImpactMarker;

void func_80090BE0(ImpactMarker *marker, s32 *sender, u32 event, f32 *point, s32 *reply) {
    f32 dx, dz, length;
    s16 angle;

    switch (event) {
    case 0:
        switch (sender[2]) {
        case 34:
            if ((marker->flags & 4) && !((u8 *)point)[0x18]) {
                break;
            }
        case 2:
        case 12:
        case 22:
            func_8008B89C(marker);
            *reply = 0;
            break;
        case 0:
            func_80099CD8((struct CombatUnit *)sender[3], 0x23);
            marker->active = 1;
            marker->angle = ((u16 *)point)[6];
            func_8008B89C(marker);
            *reply = 4;
            break;
        }
        break;
    case 2:
        *reply = 1;
        ((f32 *)reply)[2] = marker->x;
        ((f32 *)reply)[1] = marker->z;
        break;
    case 3:
    case 7:
        dx = point[1] - marker->x;
        dz = point[0] - marker->z;
        if (dx != 0.0f || dz != 0.0f) {
            marker->active = 1;
            length = sqrtf(dx * dx + dz * dz);
            angle = func_800F3BE4(-dz / length);
            marker->angle = dx > 0.0f ? -angle : angle;
        }
        if (event == 3) {
            marker->flags |= 8;
        }
    case 5:
    case 18:
        func_8008B89C(marker);
        break;
    }
}
#else
INCLUDE_ASM("span_1000", func_80090BE0);
#endif
