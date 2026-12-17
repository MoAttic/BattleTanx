#include "sdk/serial_calls.h"
#include "sdk/device_state.h"

s32 __osSiRawReadIo(u32 address, u32 *value) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    *value = IO_READ(address);
    return 0;
}

s32 __osSiRawWriteIo(u32 address, u32 value) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    IO_WRITE(address, value);
    return 0;
}
