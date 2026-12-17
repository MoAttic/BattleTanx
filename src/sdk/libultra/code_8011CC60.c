#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

u8 *formatAppendBytes(u8 *destination, const u8 *source, u32 size) {
    return func_8011D3B0(destination, source, size) + size;
}
#else
INCLUDE_ASM("span_1000", formatAppendBytes);
#endif
INCLUDE_ASM("span_1000", formatString);
