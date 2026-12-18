#include <ultra64.h>

void u64DivideByU16(u64 *quotient, u64 *remainder, u64 dividend, u16 divisor) {
    *quotient = dividend / divisor;
    *remainder = dividend % divisor;
}
