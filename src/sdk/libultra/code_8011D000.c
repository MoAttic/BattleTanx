#include "include_asm.h"


#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 __osSpRawStartDma(s32 direction, u32 address, void *buffer, u32 size) {
    if (__osSpDeviceBusy()) {
        return -1;
    }
    IO_WRITE(SP_MEM_ADDR_REG, address);
    IO_WRITE(SP_DRAM_ADDR_REG, osVirtualToPhysical(buffer));
    if (direction == OS_READ) {
        IO_WRITE(SP_WR_LEN_REG, size - 1);
    } else {
        IO_WRITE(SP_RD_LEN_REG, size - 1);
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", __osSpRawStartDma);
#endif
