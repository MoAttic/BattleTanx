#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 osEPiRawStartDma(OSPiHandle *handle, s32 direction, u32 offset, void *buffer, u32 size) {
    OSPiHandle *previous;
    u32 domain;

    while (IO_READ(PI_STATUS_REG) & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    domain = handle->domain;
    previous = D_80145DE0[domain];
    if (previous != handle) {
        if (previous->latency != handle->latency) {
            IO_WRITE(domain ? PI_BSD_DOM2_LAT_REG : PI_BSD_DOM1_LAT_REG, handle->latency);
        }
        if (previous->pageSize != handle->pageSize) {
            IO_WRITE(domain ? PI_BSD_DOM2_PGS_REG : PI_BSD_DOM1_PGS_REG, handle->pageSize);
        }
        if (previous->relDuration != handle->relDuration) {
            IO_WRITE(domain ? PI_BSD_DOM2_RLS_REG : PI_BSD_DOM1_RLS_REG, handle->relDuration);
        }
        if (previous->pulse != handle->pulse) {
            IO_WRITE(domain ? PI_BSD_DOM2_PWD_REG : PI_BSD_DOM1_PWD_REG, handle->pulse);
        }
        D_80145DE0[domain] = handle;
    }

    IO_WRITE(PI_DRAM_ADDR_REG, osVirtualToPhysical(buffer));
    IO_WRITE(PI_CART_ADDR_REG, (handle->baseAddress | offset) & 0x1FFFFFFF);
    if (direction == OS_READ) {
        IO_WRITE(PI_WR_LEN_REG, size - 1);
    } else if (direction == OS_WRITE) {
        IO_WRITE(PI_RD_LEN_REG, size - 1);
    } else {
        return -1;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", osEPiRawStartDma);
#endif
