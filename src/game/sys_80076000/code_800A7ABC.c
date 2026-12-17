#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008B1F0.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void func_800A7ABC(f32 m[4][4], f32 x, f32 y, f32 z, f32 degrees) {
    f32 angle = degrees * D_80126704;
    f32 s = func_8011BE10(angle);
    f32 c = func_801113A0(angle);
    f32 one = D_800730BC;
    f32 tmp = one - c;
    f32 xy = x * y * tmp;
    f32 yz = y * z * tmp;
    f32 zx = z * x * tmp;
    tmp = x * x;
    m[0][0] = tmp + c * (one - tmp);
    m[2][1] = yz - x * s;
    m[1][2] = yz + x * s;
    tmp = y * y;
    m[1][1] = tmp + c * (one - tmp);
    m[2][0] = zx + y * s;
    m[0][2] = zx - y * s;
    tmp = z * z;
    m[2][2] = tmp + c * (one - tmp);
    m[1][0] = xy - z * s;
    m[0][1] = xy + z * s;
}

void func_800A7BE8(EffectMatrix16 *matrix, Vec3f *v, Vec3f *out)
{
    out->x = v->x * matrix->m[0][0] + v->y * matrix->m[1][0] + v->z * matrix->m[2][0];
    out->y = v->x * matrix->m[0][1] + v->y * matrix->m[1][1] + v->z * matrix->m[2][1];
    out->z = v->x * matrix->m[0][2] + v->y * matrix->m[1][2] + v->z * matrix->m[2][2];
}

void func_800A7C7C(f32 matrix[4][4], f32 v[3], f32 out[3])
{
    out[0] = v[0] * matrix[0][0] + v[1] * matrix[1][0] + v[2] * matrix[2][0];
    out[1] = v[0] * matrix[0][1] + v[1] * matrix[1][1] + v[2] * matrix[2][1];
    out[2] = v[0] * matrix[0][2] + v[1] * matrix[1][2] + v[2] * matrix[2][2];
}

#include "shared/bt_span_1000_code_800A7ABC.h"























/* Transforms a vector by the supplied matrix and translation. */
void func_800A7D10(f32 m[4][4], Vec3f *in, Vec3f *out) {
    out->x = (f32) ((in->x * m[0][0]) + (in->y * m[1][0]) + (in->z * m[2][0]) + m[3][0]);
    out->y = (f32) ((in->x * m[0][1]) + (in->y * m[1][1]) + (in->z * m[2][1]) + m[3][1]);
    out->z = (f32) ((in->x * m[0][2]) + (in->y * m[1][2]) + (in->z * m[2][2]) + m[3][2]);
}

#ifdef NON_MATCHING
#include "game/mapped_data.h"

f32 func_800A7DBC(void *matrix, void *in, void *out) {
    f32 (*m)[4] = matrix;
    f32 *src = in;
    f32 *dst = out;
    f32 scale;

    dst[0] = src[0] * m[0][0] + src[1] * m[1][0] + src[2] * m[2][0] + m[3][0];
    dst[1] = src[0] * m[0][1] + src[1] * m[1][1] + src[2] * m[2][1] + m[3][1];
    dst[2] = src[0] * m[0][2] + src[1] * m[1][2] + src[2] * m[2][2] + m[3][2];
    scale = D_800730C0 / (src[0] * m[0][3] + src[1] * m[1][3] + src[2] * m[2][3] + m[3][3]);
    dst[0] *= scale;
    dst[1] *= scale;
    dst[2] *= scale;
    return dst[2];
}
#else
INCLUDE_ASM("span_1000", func_800A7DBC);
#endif

#include "game/sys_80076000.h"
void func_800A7ECC(f32 src[4][4], f32 dst[4][4], f32 scale) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i < 3 && j < 3) {
                dst[i][j] = src[i][j] * scale;
            } else {
                dst[i][j] = src[i][j];
            }
        }
    }
}

void matrixMultiply4x4(f32 first[4][4], f32 second[4][4], f32 output[4][4]) {
    s32 column;
    s32 row;

    for (column = 0; column < 4; column++) {
        for (row = 0; row < 4; row++) {
            output[row][column] = first[row][0] * second[0][column] +
                                  first[row][1] * second[1][column] +
                                  first[row][2] * second[2][column] +
                                  first[row][3] * second[3][column];
        }
    }
}
void matrixMultiply3x3(f32 first[4][4], f32 second[4][4], f32 output[4][4]) {
    s32 column;
    s32 row;

    for (column = 0; column < 3; column++) {
        for (row = 0; row < 3; row++) {
            output[row][column] = first[row][0] * second[0][column] +
                                  first[row][1] * second[1][column] +
                                  first[row][2] * second[2][column];
        }
    }
}
#include "game/sys_80076000.h"
static inline void set_identity(f32 matrix[4][4]) {
    s32 row;
    s32 column;
    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            if (row != column) {
                matrix[row][column] = 0.0f;
            } else {
                matrix[row][column] = D_800730C4;
            }
        }
    }
}
void func_800A8034(f32 src[4][4], f32 view[4][4], f32 eye[3], f32 at[3]) {
    f32 dot[3];
    s32 i;
    s32 j;
    eye[0] = src[3][0];
    eye[1] = src[3][1];
    eye[2] = src[3][2];
    at[0] = eye[0] + src[2][0];
    at[1] = eye[1] + src[2][1];
    at[2] = eye[2] + src[2][2];
    set_identity(view);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (i == 1) {
                view[j][1] = src[i][j];
            } else {
                view[j][i] = -src[i][j];
            }
        }
    }
    dot[0] = eye[0] * view[0][0] + eye[1] * view[1][0] + eye[2] * view[2][0];
    dot[1] = eye[0] * view[0][1] + eye[1] * view[1][1] + eye[2] * view[2][1];
    dot[2] = eye[0] * view[0][2] + eye[1] * view[1][2] + eye[2] * view[2][2];
    view[3][0] = -dot[0];
    view[3][1] = -dot[1];
    view[3][2] = -dot[2];
}

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800A7ABC.h"
/* func_800A81F0 -- transposes the 3x3 part of a 4-float-row matrix into another. */

void func_800A81F0(float src[][4], float dst[][4]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            dst[j][i] = src[i][j];
        }
    }
}

void func_800A823C(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    matrix[0][0] *= x;
    matrix[0][1] *= x;
    matrix[0][2] *= x;
    matrix[1][0] *= y;
    matrix[1][1] *= y;
    matrix[1][2] *= y;
    matrix[2][0] *= z;
    matrix[2][1] *= z;
    matrix[2][2] *= z;
}

#ifdef NON_MATCHING
void func_800A82B8(EffectMatrix16 *target, EffectMatrix16 *matrix, u16 angle) {
    struct {
        f32 sp10;
        f32 sp14;
        u8 reserved18[0x8];
        f32 sp20;
        f32 sp24;
    } local;
    EffectMatrix16 *var_a0_2;
    EffectMatrix16 *var_v1_2;
    f32 *var_a0;
    f32 *var_a2;
    f32 *var_a3;
    f32 *var_t1;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f4;
    s32 temp_s0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a3_2;
    s32 var_v1;

    var_a1 = 0;
    var_a3 = &local.sp10;
    var_t1 = var_a3;
    do {
        var_v1 = 0;
        var_a0 = var_a3;
loop_2:
        if (var_a1 == var_v1) {
            *var_t1 = D_800730C8;
        } else {
            *var_a0 = 0.0f;
        }
        var_v1 += 1;
        var_a0 += 1;
        if (var_v1 < 4) {
            goto loop_2;
        }
        var_t1 += 5;
        var_a1 += 1;
        var_a3 += 4;
    } while (var_a1 < 4);
    temp_s0 = angle & 0xFFFF;
    temp_f20 = func_800F3B40(temp_s0);
    temp_f0 = func_800F3AE0(temp_s0);
    var_a3_2 = 0;
    var_a2 = &local.sp10;
    local.sp14 = temp_f0;
    local.sp10 = temp_f20;
    local.sp24 = temp_f20;
    local.sp20 = -temp_f0;
    do {
        var_a1_2 = 0;
        var_v1_2 = target;
        var_a0_2 = matrix;
loop_10:
        temp_f2 = var_v1_2->m[0][2] * (*(f32 *)((u8 *)(var_a2) + 0x20));
        temp_f4 = (var_v1_2->m[0][0] * (*(f32 *)((u8 *)(var_a2) + 0))) + (var_v1_2->m[0][1] * (*(f32 *)((u8 *)(var_a2) + 0x10)));
        var_v1_2 += 0x10;
        var_a1_2 += 1;
        var_a0_2->m[0][var_a3_2] = temp_f4 + temp_f2;
        var_a0_2 += 0x10;
        if (var_a1_2 < 3) {
            goto loop_10;
        }
        var_a3_2 += 1;
        var_a2 += 1;
    } while (var_a3_2 < 3);
    matrix->m[0][3] = target->m[0][3];
    matrix->m[1][3] = target->m[1][3];
    matrix->m[2][3] = target->m[2][3];
    matrix->m[3][3] = target->m[3][3];
    matrix->m[3][2] = target->m[3][2];
    matrix->m[3][1] = target->m[3][1];
    matrix->m[3][0] = target->m[3][0];
}
#else
INCLUDE_ASM("span_1000", func_800A82B8);
#endif
