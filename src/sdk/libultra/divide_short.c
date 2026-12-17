#include <ultra64.h>

void func_80113338(u64 *quotient, u64 *remainder, u64 dividend, u16 divisor) {
    *quotient = dividend / divisor;
    *remainder = dividend % divisor;
}
