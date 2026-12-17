#include "include_asm.h"

#include <ultra64.h>

s32 __cmpdi2(s32 leftHigh, u32 leftLow, s32 rightHigh, u32 rightLow) {
    if (leftHigh < rightHigh) {
        return 0;
    }
    if (rightHigh < leftHigh) {
        return 2;
    }
    if (leftLow < rightLow) {
        return 0;
    }
    if (leftLow > rightLow) {
        return 2;
    }
    return 1;
}

INCLUDE_ASM("span_1000", func_80125498);
INCLUDE_DATA("span_1000", D_8012549C);
