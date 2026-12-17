#include "include_asm.h"

INCLUDE_ASM("span_1000", func_80077B10);
INCLUDE_ASM("span_1000", func_80077C78);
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

INCLUDE_ASM("span_1000", func_800788EC);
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
INCLUDE_ASM("span_1000", func_80078E30);
