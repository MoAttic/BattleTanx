#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 __osSiRawReadIo(u32 address, u32 *value) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    *value = IO_READ(address);
    return 0;
}
#else
INCLUDE_ASM("span_1000", __osSiRawReadIo);
#endif
#ifdef NON_MATCHING
s32 __osSiRawWriteIo(u32 address, u32 value) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    IO_WRITE(address, value);
    return 0;
}
#else
INCLUDE_ASM("span_1000", __osSiRawWriteIo);
#endif
