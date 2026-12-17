#include "include_asm.h"

#define BIT_LENGTH_TABLE D_auto_80075830
#include "sdk/division.h"

u64 __udivdi3(u64 dividend, u64 divisor) {
    return divideMagnitude(dividend, divisor, 0);
}

INCLUDE_DATA("span_1000", D_80125444);
