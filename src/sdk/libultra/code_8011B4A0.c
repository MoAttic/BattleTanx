#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "sdk/libultra.h"

f32 func_8011B4A0(s32 arg0) {
    f32 var_f0;
    f32 var_f2;
    s32 temp_t7;
    s32 var_a0;

    var_a0 = arg0;
    var_f2 = 1.0f;
    if (var_a0 >= 0) {
        var_f0 = D_80075C80;
    } else {
        var_f0 = D_80075C84;
        var_a0 = -var_a0;
    }
    if (var_a0 != 0) {
        do {
            temp_t7 = var_a0 >> 1;
            if (var_a0 & 1) {
                var_f2 *= var_f0;
            }
            var_f0 *= var_f0;
            var_a0 = temp_t7;
        } while (temp_t7 != 0);
    }
    return var_f2;
}
#else
INCLUDE_ASM("span_1000", func_8011B4A0);
#endif

#ifdef NON_MATCHING
typedef struct Record8011B4F0A {
    u8 reserved00[0x8];
    void *value08;
} Record8011B4F0A;

typedef struct Record8011B4F0B {
    void *value00;
    u8 reserved04[0x4];
    s32 value08;
    s16 value0C;
} Record8011B4F0B;

typedef struct Record8011B4F0C {
    u8 reserved00[0x8];
    s32 value08;
} Record8011B4F0C;

void func_8011B4F0(void *arg0, s16 arg1) {
    Record8011B4F0A *arg0Record = arg0;
    s32 sp2C;
    Record8011B4F0C *temp_s1;
    Record8011B4F0B *var_s0;

    sp2C = osSetIntMask(1);
    var_s0 = arg0Record->value08;
    if (var_s0 != NULL) {
        do {
            temp_s1 = var_s0->value00;
            if (arg1 == var_s0->value0C) {
                if (temp_s1 != NULL) {
                    temp_s1->value08 = (s32) (temp_s1->value08 + var_s0->value08);
                }
                func_8011C150(var_s0);
                func_8011C180(var_s0, arg0);
            }
            var_s0 = temp_s1;
        } while (temp_s1 != NULL);
    }
    osSetIntMask(sp2C);
}
#else
INCLUDE_ASM("span_1000", func_8011B4F0);
#endif

#ifdef NON_MATCHING
typedef struct Record8011B59CA {
    u8 reserved00[0x8];
    s32 *value08;
} Record8011B59CA;

void func_8011B59C(void *arg0) {
    Record8011B59CA *arg0Record = arg0;
    s32 sp2C;
    s32 *temp_s1;
    s32 *var_s0;

    sp2C = osSetIntMask(1);
    var_s0 = arg0Record->value08;
    if (var_s0 != NULL) {
        do {
            temp_s1 = *var_s0;
            func_8011C150(var_s0);
            func_8011C180(var_s0, arg0);
            var_s0 = temp_s1;
        } while (temp_s1 != NULL);
    }
    osSetIntMask(sp2C);
}
#else
INCLUDE_ASM("span_1000", func_8011B59C);
#endif

#ifdef NON_MATCHING
typedef struct Record8011B60CA {
    u8 reserved00[0x8];
    s32 value08;
} Record8011B60CA;

void func_8011B60C(void **arg0, s32 arg1, s32 arg2) {
    s32 sp1C;
    s32 sp20;
    void *sp2C;
    s32 *temp_v0_2;
    s32 *var_a1;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a3;
    void *temp_t0;

    sp20 = 0;
    temp_v0 = osSetIntMask(1);
    temp_a1 = temp_v0;
    temp_t0 = *arg0;
    if (temp_t0 == NULL) {
        osSetIntMask(temp_v0);
        return;
    }
    sp1C = temp_a1;
    sp2C = temp_t0;
    func_8011C150(temp_t0);
    func_8011B830(arg1, temp_t0 + 0xC, 0x10);
    var_a3 = arg2;
    if (var_a3 == 0x7FFFFFFF) {
        sp20 = -1;
    }
    var_a1 = arg0 + 8;
    if (arg0 != (void **)-8) {
loop_5:
        temp_v0_2 = *var_a1;
        if (temp_v0_2 == NULL) {
            if (sp20 != 0) {
                ((Record8011B60CA *)temp_t0)->value08 = 0;
            } else {
                ((Record8011B60CA *)temp_t0)->value08 = var_a3;
            }
            func_8011C180(temp_t0, var_a1);
        } else {
            temp_v1 = ((Record8011B60CA *)temp_v0_2)->value08;
            if (var_a3 < temp_v1) {
                ((Record8011B60CA *)temp_t0)->value08 = var_a3;
                ((Record8011B60CA *)temp_v0_2)->value08 = (s32) (((Record8011B60CA *)temp_v0_2)->value08 - var_a3);
                func_8011C180(temp_t0, var_a1);
            } else {
                var_a1 = temp_v0_2;
                var_a3 -= temp_v1;
                if (temp_v0_2 != NULL) {
                    goto loop_5;
                }
            }
        }
    }
    osSetIntMask(sp1C);
}
#else
INCLUDE_ASM("span_1000", func_8011B60C);
#endif

#ifdef NON_MATCHING
typedef struct Record8011B730A {
    u8 reserved00[0x8];
    void *value08;
} Record8011B730A;

typedef struct Record8011B730B {
    u8 reserved00[0x8];
    s32 value08;
} Record8011B730B;

s32 func_8011B730(void *arg0, s16 *arg1) {
    Record8011B730A *arg0Record = arg0;
    s32 sp24;
    s32 sp28;
    s32 var_v1;
    void *temp_s0;

    sp24 = osSetIntMask(1);
    temp_s0 = arg0Record->value08;
    var_v1 = 0;
    if (temp_s0 != NULL) {
        func_8011C150(temp_s0);
        func_8011B830(temp_s0 + 0xC, arg1, 0x10);
        func_8011C180(temp_s0, arg0);
        var_v1 = ((Record8011B730B *)temp_s0)->value08;
    } else {
        *arg1 = -1;
    }
    sp28 = var_v1;
    osSetIntMask(sp24);
    return sp28;
}
#else
INCLUDE_ASM("span_1000", func_8011B730);
#endif
