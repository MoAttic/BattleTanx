#include "sdk/device_state.h"

s32 osPiRawReadIo(u32 offset, u32 *value) {
    register u32 status = IO_READ(PI_STATUS_REG);

    while (status & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        status = IO_READ(PI_STATUS_REG);
    }
    *value = IO_READ(D_80000308 | offset);
    return 0;
}
