#include <ultra64.h>
#include "sdk/device_state.h"
#include "sdk/io_registers.h"

s32 osAiSetNextBuffer(void *buffer, u32 length) {
    u8 *start = buffer;

    if (D_80145D60) {
        start -= 0x2000;
    }
    if ((((u32)buffer + length) & 0x3FFF) == 0x2000) {
        D_80145D60 = 1;
    } else {
        D_80145D60 = 0;
    }
    if (__osAiDeviceBusy()) {
        return -1;
    }
    IO_WRITE(AI_DRAM_ADDR_REG, osVirtualToPhysical(start));
    IO_WRITE(AI_LEN_REG, length);
    return 0;
}
