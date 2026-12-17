#include "include_asm.h"

INCLUDE_ASM("span_1000", __osDevMgrMain);
#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 osEPiRawReadIo(OSPiHandle *handle, u32 address, u32 *value) {
    while (IO_READ(PI_STATUS_REG) & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    *value = IO_READ(handle->baseAddress | address);
    return 0;
}
#else
INCLUDE_ASM("span_1000", osEPiRawReadIo);
#endif
#ifdef NON_MATCHING
s32 osEPiRawWriteIo(OSPiHandle *handle, u32 address, u32 value) {
    while (IO_READ(PI_STATUS_REG) & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    IO_WRITE(handle->baseAddress | address, value);
    return 0;
}
#else
INCLUDE_ASM("span_1000", osEPiRawWriteIo);
#endif
