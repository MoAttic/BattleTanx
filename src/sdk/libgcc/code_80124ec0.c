#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"

#include "sdk/division.h"

u64 __udivdi3(u64 dividend, u64 divisor)
{
    u64 remainder;
    return divideMagnitude(dividend, divisor, &remainder);
}
#else
INCLUDE_ASM("span_1000", __udivdi3);
#endif
INCLUDE_DATA("span_1000", D_80125444);
