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
