#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osViSwapBuffer(void *buffer) {
    u32 mask = __osDisableInt();

    D_auto_80146184->framebuffer = buffer;
    D_auto_80146184->state |= 0x10;
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", osViSwapBuffer);
#endif
INCLUDE_ASM("span_1000", __osViSwapContext);
