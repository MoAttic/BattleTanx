#include <ultra64.h>
#include "game/mapped_data.h"

#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void randomSetSeed(s32 arg0) {
    D_80139610 = arg0;
}


typedef struct Record800F3A24A {
    f32 value00;
    f32 value04;
    f32 value08;
} Record800F3A24A;

f32 vec3Normalize(void *arg0) {
    Record800F3A24A *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 var_f0;

    temp_f4 = arg0Record->value00;
    temp_f2_2 = arg0Record->value04;
    temp_f0 = arg0Record->value08;
    temp_f2 = sqrtf((temp_f4 * temp_f4) + (temp_f2_2 * temp_f2_2) + (temp_f0 * temp_f0));
    if (temp_f2 != 0.0f) {
        var_f0 = D_80074F3C / temp_f2;
    } else {
        var_f0 = D_auto_80074F40;
    }
    arg0Record->value00 = (f32) (arg0Record->value00 * var_f0);
    arg0Record->value04 = (f32) (arg0Record->value04 * var_f0);
    arg0Record->value08 = (f32) (arg0Record->value08 * var_f0);
    return temp_f2;
}
