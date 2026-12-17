#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/trig.h"

f32 func_801113A0(f32 angle) {
    union { f32 value; u32 bits; } input;
    f64 *coeff = D_auto_80075950;
    f64 x, turns, reduced, square, series;
    s32 quadrant;
    u32 magnitude;

    input.value = angle;
    magnitude = (input.bits >> 22) & 0x1FF;
    if (magnitude >= 0x136) {
        return angle != angle ? D_800759F0 : D_80075990;
    }
    x = angle > 0.0f ? angle : -angle;
    turns = x * D_80075978 + 0.5;
    quadrant = turns >= 0.0 ? (s32)(turns + 0.5) : (s32)(turns - 0.5);
    turns = (f64)quadrant - 0.5;
    reduced = (x - turns * D_80075980) - turns * D_auto_80075988;
    square = reduced * reduced;
    series = coeff[1] + square * (coeff[2] + square * (coeff[3] + square * coeff[4]));
    x = reduced * square * series + reduced;
    return (quadrant & 1) ? -(f32)x : (f32)x;
}
#else
INCLUDE_ASM("span_1000", func_801113A0);
#endif
