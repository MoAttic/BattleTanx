#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#include "span_1000/code_80078E30.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
void func_80077B10(QueryObject *arg0, s32 arg1, QueryResult *arg2, s32 arg3) {
    f32 sp30[16];
    struct {
        s32 sp28;
        s32 sp2C;
    } local;
    f32 temp_f20;
    s32 temp_v1;

    temp_f20 = D_80071070;
    (*(s32 *)((u8 *)(arg0) + 8)) = 0x25;
    arg0->prefix[0x14] = 0x40;
    (*(s32 *)((u8 *)(arg0) + 0xC)) = arg1;
    (*(s32 *)((u8 *)(arg0) + 0x10)) = arg1;
    arg0->index = arg2;
    (*(s32 *)((u8 *)(arg0) + 0x1C)) = arg3;
    (*(s32 *)((u8 *)(arg0) + 0x90)) = -1;
    (*(f32 *)((u8 *)(arg0) + 0x20)) = temp_f20;
    func_800A7650((f32 (*)[4]) &sp30[0]);
    local.sp28 = arg3;
    local.sp2C = 0;
    temp_v1 = arg2->kind;
    if (D_802C3804[temp_v1].callback != NULL) {
        D_802C3804[temp_v1].callback(arg2, arg0, 1, &local.sp28, &sp30[0]);
    }
    func_800A7D10((f32 (*)[4]) &sp30[0], arg1, arg0 + 0x30);
    func_800A7D10((f32 (*)[4]) &sp30[0], arg1 + 0xC, arg0 + 0x24);
    (*(s32 *)((u8 *)(arg0) + 0x3C)) = 0;
    (*(f32 *)((u8 *)(arg0) + 0x40)) = temp_f20;
    (*(s32 *)((u8 *)(arg0) + 0x44)) = 0;
    (*(s16 *)((u8 *)(arg0) + 0x8C)) = 0;
    func_80113460(arg0 + 0x48, (*(s32 *)((u8 *)(arg0) + 0x30)), (*(s32 *)((u8 *)(arg0) + 0x34)), (*(s32 *)((u8 *)(arg0) + 0x38)), (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x28)), (*(f32 *)((u8 *)(arg0) + 0x2C)), (*(s32 *)((u8 *)(arg0) + 0x3C)), (*(f32 *)((u8 *)(arg0) + 0x40)), (*(s32 *)((u8 *)(arg0) + 0x44)));
}
#else
INCLUDE_ASM("span_1000", func_80077B10);
#endif
#ifdef NON_MATCHING
void func_80077C78(void *sender, Vec3f *target, Vec3f *result, f32 *start, f32 *fraction) {
    struct {
        u32 owner;
        Vec3f position;
        f32 normal[2];
    } hit;
    f32 end[2], dx, dz;
    s32 input[8], response[4];
    EffectHeader *object;
    EffectKind *kind;
    s32 i, blocked = 0;

    end[0] = target->z;
    end[1] = target->x;
    if (func_8010874C(start, end, 1, &hit, -1)) {
        if (hit.owner < 4) {
            blocked = 1;
        } else {
            object = (EffectHeader *)hit.owner;
            kind = &D_802C3800[object->kind];
            for (i = 0; i < 4; i++) response[i] = D_80071074[i];
            if (kind->event) kind->event(object, sender, 0, input, response);
            blocked = response[0] == 0;
        }
    }
    if (!blocked) {
        *result = *target;
        *fraction = D_auto_80071088;
        return;
    }
    result->x = hit.position.x;
    result->z = hit.position.z;
    dx = target->x - start[1];
    dz = target->z - start[0];
    if ((dz < 0 ? -dz : dz) < (dx < 0 ? -dx : dx)) {
        *fraction = (result->x - start[1]) / dx;
    } else {
        *fraction = (result->z - start[0]) / dz;
    }
    result->y = (target->y - D_80071084) * *fraction + D_80071084;
}
#else
INCLUDE_ASM("span_1000", func_80077C78);
#endif
INCLUDE_ASM("span_1000", func_80077E94);
#include "game/sys_80076000.h"

s32 cameraSetAnchor(AttachedCamera *camera, EffectHeader *anchor) {
    camera->anchor = anchor;
    return func_80077E94(camera);
}
#include "game/sys_80076000.h"
#include "shared/bt_camera.h"
void func_80078654(AttachedCamera *camera, Vec3f *offset) {
    camera->previousOffset = camera->eyeOffset;
    camera->eyeOffset = offset;
    camera->blend = 0;
    func_80077E94(camera);
}

void func_80078680(AttachedCamera *camera, Vec3f *offset) {
    camera->previousOffset = camera->eyeOffset;
    camera->eyeOffset = offset;
    camera->blend = 64;
    func_80077E94(camera);
}

#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800786B0(Unknown800786B0 *record, s32 value) { record->value10 = value; record->value14 = 0; func_80077E94(record); }
void cameraSetAnchorMode(AttachedCamera *camera, s32 mode) {
    camera->anchorArg = mode;
    func_80077E94(camera);
}
void func_800786F4(Unknown800786F4_raw2 *arg0, Unknown800786F4_raw1 *arg1, f32 arg2, f32 arg3, Unknown800786F4_raw0 *arg4) {
    (arg4->value00) = (f32) ((arg1->value00) + (arg2 * (arg0->value48)) + (arg3 * (arg0->value4C)));
    (arg4->value04) = (f32) ((arg1->value04) + (arg2 * (arg0->value58)) + (arg3 * (arg0->value5C)));
    (arg4->value08) = (f32) ((arg1->value08) + (arg2 * (arg0->value68)) + (arg3 * (arg0->value6C)));
}
void func_80078764(Unknown80078764 *camera, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ) {
    func_80113460(camera->value48, eyeX, eyeY, eyeZ, atX, atY, atZ, 0.0f, D_800710B4, 0.0f);
    camera->value88 = 0;
    camera->value30 = eyeX;
    camera->value34 = eyeY;
    camera->value38 = eyeZ;
    camera->value24 = atX;
    camera->value28 = atY;
    camera->value2C = atZ;
}
#include "game/sys_80076000.h"
#include "shared/bt_camera.h"
void func_80078814(AttachedCamera *camera) {
    f32 zero = 0.0f;
    camera->floor = -1000;
    camera->count = 0;
    camera->motion.z = zero;
    camera->motion.y = zero;
    camera->motion.x = zero;
}

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "shared/bt_span_1000_code_8010BFDC.h"

typedef struct Record80078834A {
    u8 reserved00[0xC];
    s8 value0C;
    u8 reserved0D[0x1];
    s16 value0E;
    f32 value10;
    f32 value14;
    u8 value18;
    u8 reserved19[0x3];
    s32 value1C;
} Record80078834A;

void *func_80078834(f32 arg0, f32 arg1, s16 arg2, s8 arg3, u8 arg4) {
    s32 temp_a3;
    Record80078834A *temp_v0;

    temp_v0 = func_8008AE18(1, 7, 0x24);
    temp_a3 = arg3 & 0xFF;
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->value0C = arg3;
    if ((temp_a3 == 0) || ((temp_a3 >= 0) && (temp_a3 < 4) && (temp_a3 >= 2))) {
        temp_v0->value0E = arg2;
        temp_v0->value14 = arg0;
        temp_v0->value10 = arg1;
        temp_v0->value18 = arg4;
    }
    temp_v0->value1C = (s32) D_801B4AA8;
    return temp_v0;
}
#else
INCLUDE_ASM("span_1000", func_80078834);
#endif

#ifdef NON_MATCHING
#include "game/effect_drawing.h"
void *controllerReadMirrored(u8);
s32 func_80085D84(f32, f32);
void *func_800A4374(PlayerRecord *, s32);
void *func_800A4500(PlayerRecord *);
f32 func_800F3AE0(u32);
f32 func_800F3B40(u16);

void func_800788EC(QueryObject *arg0, s32 *arg1) {
    struct {
        f32 sp18;
        f32 sp1C;
        u32 sp20;
        f32 sp24;
        u8 reserved28[4];
        f32 sp2C;
        u8 reserved30[8];
        f32 sp38;
        s32 sp3C;
        f32 sp40;
        u16 sp44;
        u8 reserved46[2];
        s32 sp48;
        s32 sp4C;
        u8 reserved50[8];
        s32 sp58;
        s32 sp5C;
        s32 sp60;
        s32 sp64;
        u8 tail[32];
    } local;
    PlayerRecord *temp_v0;
    f32 temp_f0;
    f32 temp_f14;
    f32 temp_f20;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f0_2;
    s32 temp_v1_2;
    s32 var_s0_2;
    s32 var_v1;
    u16 temp_a0;
    u8 temp_v1;
    void *temp_s0;
    void *temp_v0_2;
    void *var_s0;

    temp_v1 = arg0->prefix[0xC];
    switch (temp_v1) {
    case 0:
        if (D_8012578C != 7) {
            (*(u16 *)((u8 *)(arg0) + 0xE)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0xE)) + 0x200);
            return;
        }
        return;
    case 3:
        temp_s0 = controllerReadMirrored((*(u8 *)((u8 *)(arg0) + 0x18)));
        temp_v0 = playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18)));
        if ((*(s32 *)((u8 *)(temp_s0) + 8)) & temp_v0->controlFlags[4]) {
            if (func_8007AAF4()->unk0 == 2U) {
                var_s0 = func_800A4500(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18))));
            } else {
                var_s0 = func_800A4374(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18))), 2);
            }
            if (var_s0 == NULL) {
                goto block_15;
            }
            goto block_20;
        }
block_15:
        if (((*(s32 *)((u8 *)(arg0) + 0x1C)) + 0x1E) < D_801B4AA8) {
            if (func_8007AAF4()->unk0 == 2U) {
                var_s0 = func_800A4500(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18))));
            } else {
                var_s0 = func_800A4374(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18))), 0);
            }
            if (var_s0 != NULL) {
block_20:
                if ((temp_v0->locked == 0) && !((*(u16 *)((u8 *)(var_s0) + 0x14)) & 4)) {
                    (*(f32 *)((u8 *)(var_s0) + 0x3FC)) = (f32) (*(f32 *)((u8 *)(var_s0) + 0x400));
                }
                func_800A4E40(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18))), (*(s32 *)((u8 *)(var_s0) + 0x504)));
                *arg1 = 2;
                return;
            }
        }
        break;
    case 2:
        var_s0_2 = 0;
        temp_v0_2 = controllerReadMirrored((*(u8 *)((u8 *)(arg0) + 0x18)));
        temp_f2 = (f32) ((*(s8 *)((u8 *)(temp_v0_2) + 0)) * 0xA) * D_801257B0;
        if (D_800710B8 <= temp_f2) {
            var_v1 = (s32) (temp_f2 - D_800710B8) | 0x80000000;
        } else {
            var_v1 = (s32) temp_f2;
        }
        temp_a0 = (*(u16 *)((u8 *)(arg0) + 0xE)) - var_v1;
        (*(u16 *)((u8 *)(arg0) + 0xE)) = temp_a0;
        temp_f20 = (f32) (*(s8 *)((u8 *)(temp_v0_2) + 1)) * D_auto_800710BC * D_801257B0;
        local.sp1C = (*(f32 *)((u8 *)(arg0) + 0x14)) + (temp_f20 * func_800F3AE0(temp_a0 & 0xFFFF));
        temp_f14 = (*(f32 *)((u8 *)(arg0) + 0x10)) + (temp_f20 * func_800F3B40((*(u16 *)((u8 *)(arg0) + 0xE))));
        local.sp18 = temp_f14;
        if (func_80085D84(local.sp1C, temp_f14) != 0) {
            if (func_8010874C(arg0 + 0x10, &local.sp18, 1, &local.sp20, -1) != 0) {
                if (local.sp20 >= 4U) {
                    local.sp58 = (*(s32 *)((u8 *)(&D_80071074) + 0));
                    local.sp5C = (*(s32 *)((u8 *)(&D_80071074) + 4));
                    local.sp60 = (*(s32 *)((u8 *)(&D_80071074) + 8));
                    local.sp64 = (*(s32 *)((u8 *)(&D_80071074) + 0xC));
                    local.sp3C = 0;
                    local.sp38 = local.sp24;
                    local.sp40 = local.sp2C;
                    local.sp48 = 0;
                    local.sp44 = (*(u16 *)((u8 *)(arg0) + 0xE));
                    local.sp4C = (s32) (*(u8 *)((u8 *)(arg0) + 0x18));
                    temp_v1_2 = (*(s32 *)((u8 *)(local.sp20) + 8));
                    if (D_802C3804[temp_v1_2].callback != NULL) {
                        D_802C3804[temp_v1_2].callback((QueryResult *) local.sp20, arg0, 0, &local.sp38, &local.sp58);
                    }
                    if (local.sp58 == 0) {
                        goto block_35;
                    }
                } else {
block_35:
                    var_s0_2 = 1;
                }
            }
            if (var_s0_2 != 0) {
                var_f0 = func_800F3AE0((*(u16 *)((u8 *)(arg0) + 0xE)));
                if (temp_f20 > 0.0f) {
                    var_f0 = -var_f0;
                }
                (*(f32 *)((u8 *)(arg0) + 0x14)) = (f32) (local.sp24 + var_f0);
                temp_f0 = func_800F3B40((*(u16 *)((u8 *)(arg0) + 0xE)));
                if (!(temp_f20 > 0.0f)) {
                    var_f0_2 = local.sp2C + temp_f0;
                } else {
                    var_f0_2 = local.sp2C + -temp_f0;
                }
            } else {
                (*(f32 *)((u8 *)(arg0) + 0x14)) = local.sp1C;
                var_f0_2 = local.sp18;
            }
            (*(f32 *)((u8 *)(arg0) + 0x10)) = var_f0_2;
        }
        break;
    }
}
#else
INCLUDE_ASM("span_1000", func_800788EC);
#endif
void func_80078CF8(Unknown80078CF8 *record, s32 unused, Unknown80078CF8_1 *source, void *target)
{
    switch (record->value0C) {
    case 0:
    case 2:
    case 3:
        func_800A7650(target);
        func_800A7744(target, record->value14, 0, record->value10, record->value0E);
        break;
    case 1:
        func_800EC7A8(target, source->value04);
        break;
    }
}
void func_80078D90(Unknown80078CF8 *record, s32 unused, s32 enabled,
                                       Unknown80078CF8_1 *source, void *target)
{
    if (enabled == 1) {
        switch (record->value0C) {
        case 0:
        case 2:
        case 3:
            func_800A7650(target);
            func_800A7744(target, record->value14, 0, record->value10, record->value0E);
            break;
        case 1:
            func_800EC7A8(target, source->value04);
            break;
        }
    }
}
INCLUDE_ASM("span_1000", func_80078E2C);
#ifdef NON_MATCHING
void func_80078E30(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    OSThread *temp_s0;

    osCreateMesgQueue(&D_8014E0D0, (void **) (D_8014E0D0 + 0x18), 8);
    osCreateViManager(0xFE);
    osViSetMode(((arg2 & 0xFF) * 0x50) + &D_auto_801462A0);
    osViSetSpecialFeatures(0x42U);
    osViBlack(1U);
    osSetEventMesg(4U, &D_8014E0D0, (void *)0x29B);
    osSetEventMesg(9U, &D_8014E0D0, (void *)0x29C);
    osSetEventMesg(0xEU, &D_8014E0D0, (void *)0x29E);
    osViSetEvent(&D_8014E0D0, (void *)0x29A, arg3 & 0xFF);
    D_auto_8014E2BC = (s16) arg4;
    func_8007902C((Unknown8007902C *) &D_8014E0D0);
    temp_s0 = D_8014E0D0 + 0x38;
    osCreateThread(temp_s0, arg0, (void (*)(void *)) func_80078F70, &D_8014E0D0, &D_801502E0, arg1);
    osStartThread(temp_s0);
}
#else
INCLUDE_ASM("span_1000", func_80078E30);
#endif
