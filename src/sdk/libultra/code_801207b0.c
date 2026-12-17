#include "sdk/delay_line.h"

typedef struct Record801207B0A {
    u8 reserved00[0x10];
    f32 value10;
    f32 value14;
    u8 reserved18[0x4];
    f32 value1C;
} Record801207B0A;

f32 func_801207B0(void *arg0, s32 arg1) {
    Record801207B0A *arg0Record = arg0;
    f32 var_f2;
    f64 temp_f0;

    arg0Record->value14 = (f32) (arg0Record->value14 + (arg0Record->value10 * (f32) arg1));
    temp_f0 = (f64) arg0Record->value14;
    if (temp_f0 > 2.0) {
        arg0Record->value14 = (f32) (temp_f0 - 4.0);
    } else {
        arg0Record->value14 = (f32) temp_f0;
    }
    var_f2 = arg0Record->value14;
    if (var_f2 < 0.0f) {
        var_f2 = -var_f2;
    }
    var_f2 -= 1.0;
    return arg0Record->value1C * var_f2;
}
