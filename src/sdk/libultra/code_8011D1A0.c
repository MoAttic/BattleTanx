#include "include_asm.h"

INCLUDE_ASM("span_1000", osStartThread);
INCLUDE_ASM("span_1000", osStopThread);
#ifdef NON_MATCHING
#include "sdk/device_state.h"

u8 *func_8011D3B0(u8 *destination, const u8 *source, u32 size) {
    u8 *out = destination;

    while (size--) {
        *out++ = *source++;
    }
    return destination;
}
#else
INCLUDE_ASM("span_1000", func_8011D3B0);
#endif
