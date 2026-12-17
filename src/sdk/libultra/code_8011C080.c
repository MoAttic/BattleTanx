#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 __osSiDeviceBusy(void) {
    return (IO_READ(SI_STATUS_REG) & (SI_STATUS_DMA_BUSY | SI_STATUS_RD_BUSY)) != 0;
}
#else
INCLUDE_ASM("span_1000", __osSiDeviceBusy);
#endif
