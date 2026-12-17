#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"

#include "sdk/division.h"

s64 __divdi3(s64 dividend, s64 divisor)
{
    u64 remainder;
    u64 quotient = divideMagnitude(magnitude64(dividend), magnitude64(divisor), &remainder);
    return (dividend < 0) != (divisor < 0) ? -quotient : quotient;
}
#else
INCLUDE_ASM("span_1000", __divdi3);
#endif
INCLUDE_DATA("span_1000", D_8012493C);
