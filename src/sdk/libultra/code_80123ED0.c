#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

typedef struct {
    s64 quotient;
    s64 remainder;
} Division64;

Division64 divideWithRemainder64(s64 numerator, s64 denominator) {
    Division64 result;

    result.quotient = numerator / denominator;
    result.remainder = numerator - denominator * result.quotient;
    if (result.quotient < 0 && result.remainder > 0) {
        result.quotient++;
        result.remainder -= denominator;
    }
    return result;
}
#else
INCLUDE_ASM("span_1000", divideWithRemainder64);
#endif
#ifdef NON_MATCHING
typedef struct {
    s32 quotient;
    s32 remainder;
} Division32;

Division32 divideWithRemainder32(s32 numerator, s32 denominator) {
    Division32 result;

    result.quotient = numerator / denominator;
    result.remainder = numerator - denominator * result.quotient;
    if (result.quotient < 0 && result.remainder > 0) {
        result.quotient++;
        result.remainder -= denominator;
    }
    return result;
}
#else
INCLUDE_ASM("span_1000", divideWithRemainder32);
#endif
