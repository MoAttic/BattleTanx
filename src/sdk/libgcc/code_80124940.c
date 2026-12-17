#include "include_asm.h"

#define BIT_LENGTH_TABLE D_auto_80075730
#include "sdk/division.h"

s64 __moddi3(s64 dividend, s64 divisor) {
    s32 negative = 0;
    DoubleWord left, right;
    s64 value;

    left.value = dividend;
    right.value = divisor;
    if (left.words.high < 0) {
        negative = ~negative;
        left.value = negatePair(left.value);
    }
    if (right.words.high < 0) {
        right.value = negatePair(right.value);
    }
    divideMagnitude(left.value, right.value, (u64 *)&value);
    if (negative) {
        value = negatePair(value);
    }
    return value;
}

INCLUDE_DATA("span_1000", D_80124EB8);
