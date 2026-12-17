#include "sdk/device_state.h"

int __osSiRawStartDma(s32 direction, s32 *buffer) {
    if (__osSiDeviceBusy() != 0) {
        return -1;
    }
    if (direction == OS_WRITE) {
        osWritebackDCache(buffer, 0x40);
    }
    IO_WRITE(SI_DRAM_ADDR_REG, osVirtualToPhysical(buffer));
    if (direction == OS_READ) {
        IO_WRITE(SI_PIF_ADDR_RD64B_REG, 0x1FC007C0);
    } else {
        IO_WRITE(SI_PIF_ADDR_WR64B_REG, 0x1FC007C0);
    }
    if (direction == OS_READ) {
        osInvalDCache(buffer, 0x40);
    }
    return 0;
}
