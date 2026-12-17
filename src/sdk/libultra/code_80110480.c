#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "sdk/io_registers.h"

u32 osAiGetLength(void) {
    return D_A4500004;
}
#else
INCLUDE_ASM("span_1000", osAiGetLength);
#endif
INCLUDE_DATA("span_1000", D_8011048C);
