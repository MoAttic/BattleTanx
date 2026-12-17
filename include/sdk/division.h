#ifndef SDK_DIVISION_H
#define SDK_DIVISION_H

#include <ultra64.h>

typedef union {
    struct {
        s32 high, low;
    } words;
    s64 value;
} DoubleWord;

/* Number of significant bits in each possible byte. */
extern const u8 BIT_LENGTH_TABLE[];

static inline s64 negatePair(s64 value) {
    DoubleWord input, result;
    input.value = value;
    result.words.low = 0U - input.words.low;
    result.words.high = 0U - input.words.high - (result.words.low != 0);
    return result.value;
}

#define NORMALIZE(count, word) do { \
    u32 value = (word); \
    u32 bits = value < 0x10000 ? (value < 0x100 ? 0 : 8) : (value < 0x1000000 ? 16 : 24); \
    (count) = 32 - (BIT_LENGTH_TABLE[value >> bits] + bits); \
} while (0)

/* Estimate two quotient digits in base 65536. Each estimate can exceed
 * the true digit by at most two. Carry ends the correction early. */
#define DIVIDE_WORD(output, remainder, dividendHigh, dividendLow, divisor) do { \
    u32 highDigit = (divisor) >> 16; \
    u32 lowDigit = (divisor) & 0xffff; \
    u32 first, second, rest, product; \
    rest = (dividendHigh) % highDigit; \
    first = (dividendHigh) / highDigit; \
    product = first * lowDigit; \
    rest = (rest << 16) | ((dividendLow) >> 16); \
    if (rest < product) { \
        first--; \
        rest += (divisor); \
        if (rest >= (divisor) && rest < product) { \
            first--; \
            rest += (divisor); \
        } \
    } \
    rest -= product; \
    second = rest / highDigit; \
    rest = rest % highDigit; \
    product = second * lowDigit; \
    rest = (rest << 16) | ((dividendLow) & 0xffff); \
    if (rest < product) { \
        second--; \
        rest += (divisor); \
        if (rest >= (divisor) && rest < product) { \
            second--; \
            rest += (divisor); \
        } \
    } \
    (output) = (first << 16) | second; \
    (remainder) = rest - product; \
} while (0)

static inline u64 divideMagnitude(u64 dividend, u64 divisor, u64 *remainder) {
    DoubleWord n, d, result, rest;
    u32 low, high, top, den, upper, qLow, qHigh, shift, back;

    n.value = dividend;
    d.value = divisor;
    den = d.words.low;
    upper = d.words.high;
    low = n.words.low;
    high = n.words.high;
    if (!upper) {
        if (den > high) {
            NORMALIZE(shift, den);
            if (shift) {
                den <<= shift;
                high = (high << shift) | (low >> (32 - shift));
                low <<= shift;
            }
            DIVIDE_WORD(qLow, low, high, low, den);
            qHigh = 0;
        } else {
            /* Preserve the runtime division trap on a zero divisor. */
            if (!den) {
                den = 1U / den;
            }
            NORMALIZE(shift, den);
            if (!shift) {
                high -= den;
                qHigh = 1;
            } else {
                back = 32 - shift;
                den <<= shift;
                top = high >> back;
                high = (high << shift) | (low >> back);
                low <<= shift;
                DIVIDE_WORD(qHigh, high, top, high, den);
            }
            DIVIDE_WORD(qLow, low, high, low, den);
        }
        if (remainder) {
            rest.words.low = low >> shift;
            rest.words.high = 0;
            *remainder = rest.value;
        }
    } else if (upper > high) {
        qLow = 0;
        qHigh = 0;
        if (remainder) {
            rest.words.low = low;
            rest.words.high = high;
            *remainder = rest.value;
        }
    } else {
        NORMALIZE(shift, upper);
        if (!shift) {
            if (high > upper || low >= den) {
                u32 diff = low - den;
                qLow = 1;
                high = high - upper - (diff > low);
                low = diff;
            } else {
                qLow = 0;
            }
            qHigh = 0;
            if (remainder) {
                rest.words.low = low;
                rest.words.high = high;
                *remainder = rest.value;
            }
        } else {
            u32 prodHigh, prodLow;

            back = 32 - shift;
            upper = (upper << shift) | (den >> back);
            den <<= shift;
            top = high >> back;
            high = (high << shift) | (low >> back);
            low <<= shift;
            DIVIDE_WORD(qLow, high, top, high, upper);
            __asm__("multu %2,%3" : "=l"(prodLow), "=h"(prodHigh) : "d"(qLow), "d"(den));
            if (prodHigh > high || (prodHigh == high && prodLow > low)) {
                u32 diff = prodLow - den;
                qLow--;
                prodHigh = prodHigh - upper - (diff > prodLow);
                prodLow = diff;
            }
            qHigh = 0;
            if (remainder) {
                u32 diff = low - prodLow;
                high = high - prodHigh - (diff > low);
                low = diff;
                rest.words.low = (high << back) | (low >> shift);
                rest.words.high = high >> shift;
                *remainder = rest.value;
            }
        }
    }
    result.words.low = qLow;
    result.words.high = qHigh;
    return result.value;
}

#endif
