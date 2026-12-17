#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

f64 func_8011EB90(f64 value, s32 shift) {
    if (shift) {
        value *= (s32)(1U << shift);
    }
    return value;
}
#else
INCLUDE_ASM("span_1000", func_8011EB90);
#endif
