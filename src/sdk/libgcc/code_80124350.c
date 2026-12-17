#include "include_asm.h"

#define BIT_LENGTH_TABLE D_auto_80075630
#include "sdk/division.h"

s64 __divdi3(s64 dividend, s64 divisor) {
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
        negative = ~negative;
        right.value = negatePair(right.value);
    }
    value = divideMagnitude(left.value, right.value, 0);
    if (negative) {
        value = negatePair(value);
    }
    return value;
}

INCLUDE_DATA("span_1000", D_8012493C);
