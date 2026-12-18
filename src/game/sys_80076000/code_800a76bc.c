#include "game/object_calls.h"
#include <ultra64.h>
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"

#include "include_asm.h"


typedef struct Record800A76BCA {
    f32 value00;
    u8 reserved04[0x4];
    f32 value08;
    u8 reserved0C[0x14];
    f32 value20;
    u8 reserved24[0x4];
    f32 value28;
    u8 reserved2C[0x4];
    s32 value30;
    u8 reserved34[0x4];
    s32 value38;
} Record800A76BCA;

void matrixSetYRotationScaled(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Record800A76BCA *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f20;
    u32 temp_s1;

    temp_s1 = arg3 & 0xFFFF;
    arg0Record->value30 = arg1;
    arg0Record->value38 = arg2;
    if (temp_s1 != 0) {
        temp_f20 = angleCos(temp_s1);
        temp_f0 = angleSin(temp_s1);
        arg0Record->value20 = temp_f0;
        arg0Record->value00 = temp_f20;
        arg0Record->value28 = temp_f20;
        arg0Record->value08 = (f32) -temp_f0;
        return;
    }
    arg0Record->value08 = 0.0f;
    arg0Record->value20 = 0.0f;
    arg0Record->value00 = (f32) D_800730B4;
    arg0Record->value28 = (f32) D_800730B4;
}


typedef struct Record800A7744A {
    f32 value00;
    u8 reserved04[0x4];
    f32 value08;
    u8 reserved0C[0x14];
    f32 value20;
    u8 reserved24[0x4];
    f32 value28;
    u8 reserved2C[0x4];
    s32 value30;
    f32 height;
    s32 value38;
} Record800A7744A;

void targetSetRotationBasis(void *target, s32 value14, f32 height, s32 value10, u16 flags) {
    Record800A7744A *targetRecord = target;
    f32 temp_f0;
    f32 temp_f20;
    u32 temp_s1;

    targetRecord->value30 = value14;
    targetRecord->height = height;
    temp_s1 = flags & 0xFFFF;
    targetRecord->value38 = value10;
    if (temp_s1 != 0) {
        temp_f20 = angleCos(temp_s1);
        temp_f0 = angleSin(temp_s1);
        targetRecord->value20 = temp_f0;
        targetRecord->value00 = temp_f20;
        targetRecord->value28 = temp_f20;
        targetRecord->value08 = (f32) -temp_f0;
        return;
    }
    targetRecord->value08 = 0.0f;
    targetRecord->value20 = 0.0f;
    targetRecord->value00 = (f32) D_800730B8;
    targetRecord->value28 = (f32) D_800730B8;
}

#include "game/ai_commands.h"

void matrixSetYRotationTranslation(f32 matrix[4][4], f32 x, f32 y, f32 z, f32 sine, f32 cosine) {
    matrix[3][0] = x;
    matrix[3][1] = y;
    matrix[3][2] = z;
    matrix[2][0] = sine;
    matrix[0][0] = cosine;
    matrix[2][2] = cosine;
    matrix[0][2] = -sine;
}
#include "shared/bt_span_1000_code_800f29f0.h"
#include <ultra64.h>

void matrixFromEulerAngles16(f32 matrix[4][4], u16 yaw, u16 pitch, u16 roll) {
    f32 sinRoll = angleSin(roll);
    f32 cosRoll = angleCos(roll);
    f32 sinPitch = angleSin(pitch);
    f32 cosPitch = angleCos(pitch);
    f32 sinYaw = angleSin(yaw);
    f32 cosYaw = angleCos(yaw);

    matrix[0][0] = cosPitch * cosYaw;
    matrix[0][1] = cosPitch * sinYaw;
    matrix[0][2] = -sinPitch;
    matrix[1][0] = sinRoll * sinPitch * cosYaw - cosRoll * sinYaw;
    matrix[1][1] = sinRoll * sinPitch * sinYaw + cosRoll * cosYaw;
    matrix[1][2] = sinRoll * cosPitch;
    matrix[2][0] = cosRoll * sinPitch * cosYaw + sinRoll * sinYaw;
    matrix[2][1] = cosRoll * sinPitch * sinYaw - sinRoll * cosYaw;
    matrix[2][2] = cosRoll * cosPitch;
}

#include "game/sys_80076000.h"
void matrixFromEulerRadians(f32 m[4][4], f32 *angles) {
    f32 rz = angles[2] * D_80126700;
    f32 ry = angles[1] * D_80126700;
    f32 rx = angles[0] * D_80126700;
    f32 sz = func_8011BE10(rz);
    f32 cz = func_801113A0(rz);
    f32 sy = func_8011BE10(ry);
    f32 cy = func_801113A0(ry);
    f32 sx = func_8011BE10(rx);
    f32 cx = func_801113A0(rx);
    m[0][0] = cy * cx;
    m[0][1] = cy * sx;
    m[0][2] = -sy;
    m[1][0] = sz * sy * cx - cz * sx;
    m[1][1] = sz * sy * sx + cz * cx;
    m[1][2] = sz * cy;
    m[2][0] = cz * sy * cx + sz * sx;
    m[2][1] = cz * sy * sx - sz * cx;
    m[2][2] = cz * cy;
}
