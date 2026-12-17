#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/trig.h"

f32 func_8011BE10(f32 angle) {
    union { f32 value; u32 bits; } input;
    f64 *coeff = D_auto_80075D10;
    f64 x, turns, reduced, square, series;
    s32 quadrant;
    u32 magnitude;

    input.value = angle;
    magnitude = (input.bits >> 22) & 0x1FF;
    if (magnitude >= 0x136) {
        return angle != angle ? D_800759F0 : D_80075D50;
    }
    x = angle;
    if (magnitude < 0xFF) {
        if (magnitude < 0xE6) {
            return angle;
        }
        square = x * x;
        series = coeff[1] + square * (coeff[2] + square * (coeff[3] + square * coeff[4]));
        return (f32)(x * square * series + x);
    }
    turns = x * D_auto_80075D38;
    quadrant = turns >= 0.0 ? (s32)(turns + 0.5) : (s32)(turns - 0.5);
    turns = (f64)quadrant;
    reduced = (x - turns * D_auto_80075D40) - turns * D_auto_80075D48;
    square = reduced * reduced;
    series = coeff[1] + square * (coeff[2] + square * (coeff[3] + square * coeff[4]));
    x = reduced * square * series + reduced;
    return (quadrant & 1) ? -(f32)x : (f32)x;
}
#else
INCLUDE_ASM("span_1000", func_8011BE10);
#endif

INCLUDE_DATA("span_1000", D_8011C07C);
