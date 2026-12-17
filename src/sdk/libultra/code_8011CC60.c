#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

u8 *func_8011CC60(u8 *destination, const u8 *source, u32 size) {
    return func_8011D3B0(destination, source, size) + size;
}
#else
INCLUDE_ASM("span_1000", func_8011CC60);
#endif
INCLUDE_ASM("span_1000", func_8011CC84);
