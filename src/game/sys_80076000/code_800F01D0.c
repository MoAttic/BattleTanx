#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_8008f4ec.h"
#endif
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
void func_800F01D0(EffectKind21 *effect)
{
    SceneObject *object = &func_800821C0()->objects[effect->slot];
    if (object->alternateModel != -1) {
        u16 model = effect->secondaryModel;
        object->kind = 28;
        object->model = model;
    }
}

#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
void func_800F0234(EffectKind21 *effect)
{
    SceneObject *object;
    u8 flags;
    object = &func_800821C0()->objects[effect->slot];
    flags = object->flags;
    if ((flags & 15) == 15) {
        object->flags = flags & 240;
    }
}

#ifdef NON_MATCHING
#include "shared/bt_externs.h"


void func_800F0294(EffectKind21 *effect) {
    s32 transform[17];
    s32 i;
    Scene *scene;
    union {
        f32 value;
        s32 word;
    } x, z;

    for (i = 0; i < 17; i++) {
        transform[i] = D_auto_80074C30[i];
    }
    if (effect->flags & 4) {
        transform[16] = 0;
        x.value = effect->x;
        z.value = effect->z;
        func_800A7744(transform, x.word, 0, z.word, effect->angle);
        func_800A823C((f32 (*)[4])transform, D_auto_80074C78,
                      (17 - effect->count) / D_80074C74, D_auto_80074C78);
        scene = func_800821C0();
        func_80084A74((s32)scene, effect->model, (s32)transform, 3,
                      scene->objects[effect->slot].flags & 15, &effect->z);
    }
}
#else
INCLUDE_ASM("span_1000", func_800F0294);
#endif

#ifdef NON_MATCHING
void func_800F03B4(void *arg0, s32 *arg1) {
    struct {
        f32 sp20;
        s32 sp24;
        f32 sp28;
        u8 reserved2C[0x4];
        f32 sp30;
        s32 sp34;
        f32 sp38;
    } local;
    f32 temp_f0;
    s16 temp_v0;
    s32 var_v0;
    u8 *temp_a1;
    u8 *temp_v0_3;
    u8 temp_a0_2;
    void *temp_a0;
    void *temp_s1;
    void *temp_v0_2;

    if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 2) {
        temp_s1 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58);
        temp_f0 = (*(f32 *)((u8 *)(temp_s1) + 0x4C));
        local.sp24 = 0;
        local.sp20 = temp_f0;
        local.sp28 = (*(f32 *)((u8 *)(temp_s1) + 0x48));
        if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 8) {
            func_80090428((*(s16 *)((u8 *)(arg0) + 0x2E)), &local.sp20, 0, (*(u16 *)((u8 *)(arg0) + 0x18)), 0, (s32) (*(u16 *)((u8 *)(arg0) + 0x34)), (*(u8 *)((u8 *)(temp_s1) + 0)) & 0xF);
        } else {
            func_800905D8((s32) (*(s16 *)((u8 *)(arg0) + 0x2E)), &local.sp20, 0, (s32) (*(u16 *)((u8 *)(arg0) + 0x18)), 0, (*(u8 *)((u8 *)(temp_s1) + 0)) & 0xF, 0);
        }
        (*(u8 *)((u8 *)(temp_s1) + 0)) = (u8) ((*(u8 *)((u8 *)(temp_s1) + 0)) & 0xF);
        func_80107170((*(s32 *)((u8 *)(arg0) + 0x1C)));
        var_v0 = 2;
        goto block_13;
    }
    if ((*(s16 *)((u8 *)(arg0) + 0x32)) == 0) {
        func_80085B4C(2, (*(f32 *)((u8 *)(arg0) + 0x14)), (*(f32 *)((u8 *)(arg0) + 0x10)));
        local.sp34 = 0;
        local.sp30 = (*(f32 *)((u8 *)(arg0) + 0x14));
        local.sp38 = (*(f32 *)((u8 *)(arg0) + 0x10));
        func_800ED8C0((Unknown800ED8C0 *) &local.sp30, 7);
    }
    temp_v0 = (u16) (*(s16 *)((u8 *)(arg0) + 0x32)) + 1;
    (*(s16 *)((u8 *)(arg0) + 0x32)) = temp_v0;
    if (temp_v0 >= 0xF) {
        temp_a0 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58);
        if ((*(s16 *)((u8 *)(temp_a0) + 0x52)) != -1) {
            (*(s32 *)((u8 *)(temp_a0) + 4)) = 0x1C;
            (*(u16 *)((u8 *)(temp_a0) + 0x54)) = (u16) (*(u16 *)((u8 *)(arg0) + 0x30));
        }
        temp_v0_2 = func_800821C0();
        temp_v0_3 = ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58) + (*(s32 *)((u8 *)(temp_v0_2) + 0x568));
        *temp_v0_3 |= 0xF0;
        temp_a1 = ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58) + (*(s32 *)((u8 *)(temp_v0_2) + 0x568));
        temp_a0_2 = *temp_a1;
        if ((temp_a0_2 & 0xF) == 0xF) {
            *temp_a1 = temp_a0_2 & 0xF0;
        }
        func_80106CCC((*(s32 *)((u8 *)(arg0) + 0x1C)), 4);
        (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) & 0xFB);
        var_v0 = 1;
block_13:
        *arg1 = var_v0;
    }
}
#else
INCLUDE_ASM("span_1000", func_800F03B4);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 func_800F05F4(f32 x, f32 y, s32 slot, u16 id, s32 minX, s32 maxX, s32 minY, s32 maxY) {
    Unknown800F05F4Part2 *effect;
    Unknown800F05F4Part1 *session;

    effect = func_8008AD10(0, 0x21, 0x38);
    if (effect == 0) {
        return -1;
    }
    session = func_800821C0();
    effect->value20 = slot;
    effect->value2C = session->value568[slot].value54;
    effect->value30 = session->value568[slot].value54 + 1;
    effect->value2E = session->value568[slot].value54 + 2;
    effect->value14 = x;
    effect->value10 = y;
    effect->value32 = 0;
    effect->value18 = id;
    effect->value0C = 0;
    effect->value24 = 10;
    effect->value1C = func_80106D18(effect, (s32)x, (s32)y, minX, maxX, minY, maxY, 0x56, id);
    return 0;
}
