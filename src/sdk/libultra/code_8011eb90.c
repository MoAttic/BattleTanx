#include "sdk/device_state.h"

f64 scaleByPowerOfTwo(f64 value, s32 shift) {
    if (shift) {
        value *= (s32)(1U << shift);
    }
    return value;
}
