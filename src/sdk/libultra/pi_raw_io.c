#include "sdk/os_calls.h"
#include "sdk/device_state.h"

s32 osEPiRawReadIo(OSPiHandle *handle, u32 address, u32 *value) {
    register u32 status = IO_READ(PI_STATUS_REG);

    while (status & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        status = IO_READ(PI_STATUS_REG);
    }
    *value = IO_READ(handle->baseAddress | address);
    return 0;
}

s32 osEPiRawWriteIo(OSPiHandle *handle, u32 address, u32 value) {
    register u32 status = IO_READ(PI_STATUS_REG);

    while (status & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        status = IO_READ(PI_STATUS_REG);
    }
    IO_WRITE(handle->baseAddress | address, value);
    return 0;
}
