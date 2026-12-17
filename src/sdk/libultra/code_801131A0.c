#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

#include "sdk/device_state.h"

u64 func_801131A0(u64 value, u64 shift) {
    return value >> shift;
}
#else
INCLUDE_ASM("span_1000", func_801131A0);
#endif

#ifdef NON_MATCHING
u64 __ull_rem(u64 dividend, u64 divisor) {
    return dividend % divisor;
}
#else
INCLUDE_ASM("span_1000", __ull_rem);
#endif

#ifdef NON_MATCHING
u64 __ull_div(u64 dividend, u64 divisor) {
    return dividend / divisor;
}
#else
INCLUDE_ASM("span_1000", __ull_div);
#endif

#ifdef NON_MATCHING
u64 func_80113244(u64 value, u64 shift) {
    return value << shift;
}
#else
INCLUDE_ASM("span_1000", func_80113244);
#endif

#ifdef NON_MATCHING
u64 func_80113270(u64 dividend, u64 divisor) {
    return dividend % divisor;
}
#else
INCLUDE_ASM("span_1000", func_80113270);
#endif

#ifdef NON_MATCHING
s64 __ll_div(s64 dividend, s64 divisor) {
    return dividend / divisor;
}
#else
INCLUDE_ASM("span_1000", __ll_div);
#endif

#ifdef NON_MATCHING
u64 __ll_mul(u64 left, u64 right) {
    return left * right;
}
#else
INCLUDE_ASM("span_1000", __ll_mul);
#endif

#ifdef NON_MATCHING
void func_80113338(u64 *arg0, u64 *arg1, u64 arg2, s32 arg3, s16 arg4) {
    *arg0 = arg2 / (u64) arg4;
    *arg1 = arg2 % (u64) arg4;
}
#else
INCLUDE_ASM("span_1000", func_80113338);
#endif

#ifdef NON_MATCHING
s64 signedModulo64(s64 dividend, s64 divisor) {
    s64 remainder = dividend % divisor;

    if ((remainder < 0 && divisor > 0) || (remainder > 0 && divisor < 0)) {
        remainder += divisor;
    }
    return remainder;
}
#else
INCLUDE_ASM("span_1000", signedModulo64);
#endif

#ifdef NON_MATCHING
s64 func_80113434(s64 value, u64 shift) {
    return value >> shift;
}
#else
INCLUDE_ASM("span_1000", func_80113434);
#endif
