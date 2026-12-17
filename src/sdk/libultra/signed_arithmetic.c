#include <ultra64.h>

s64 signedModulo64(s64 dividend, s64 divisor) {
    s64 remainder = dividend % divisor;

    if ((remainder < 0 && divisor > 0) || (remainder > 0 && divisor < 0)) {
        remainder += divisor;
    }
    return remainder;
}

s64 func_80113434(s64 value, u64 shift) {
    return value >> shift;
}
