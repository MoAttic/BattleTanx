#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 __osSpDeviceBusy(void) {
    u32 busy = SP_STATUS_DMA_BUSY | SP_STATUS_DMA_FULL | SP_STATUS_IO_FULL;

    return (IO_READ(SP_STATUS_REG) & busy) != 0;
}
#else
INCLUDE_ASM("span_1000", __osSpDeviceBusy);
#endif
