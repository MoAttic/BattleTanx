#include <ultra64.h>

u64 func_801131A0(u64 value, u64 shift) {
    return value >> shift;
}

u64 __ull_rem(u64 dividend, u64 divisor) {
    return dividend % divisor;
}

u64 __ull_div(u64 dividend, u64 divisor) {
    return dividend / divisor;
}

u64 func_80113244(u64 value, u64 shift) {
    return value << shift;
}

u64 func_80113270(u64 dividend, u64 divisor) {
    return dividend % divisor;
}

s64 __ll_div(s64 dividend, s64 divisor) {
    return dividend / divisor;
}

u64 __ll_mul(u64 left, u64 right) {
    return left * right;
}
