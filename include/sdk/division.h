#ifndef SDK_DIVISION_H
#define SDK_DIVISION_H

/* Keep the runtime helpers independent of the compiler's 64 bit division calls. */
static inline u64 divideMagnitude(u64 dividend, u64 divisor, u64 *remainder)
{
    u64 bit = 1;
    u64 quotient = 0;

    if (!divisor) {
        volatile u32 zero = 0;
        return 1U / zero;
    }
    while (divisor <= (dividend >> 1)) {
        divisor <<= 1;
        bit <<= 1;
    }
    do {
        if (dividend >= divisor) {
            dividend -= divisor;
            quotient |= bit;
        }
        divisor >>= 1;
        bit >>= 1;
    } while (bit);
    *remainder = dividend;
    return quotient;
}

static inline u64 magnitude64(s64 value)
{
    return value < 0 ? 0 - (u64)value : (u64)value;
}

#endif
