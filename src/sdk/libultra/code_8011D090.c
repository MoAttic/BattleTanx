#include "sdk/device_state.h"

s32 __osSpSetPc(u32 address) {
    register u32 status = IO_READ(SP_STATUS_REG);
    if (!(status & SP_STATUS_HALT)) {
        return -1;
    }
    IO_WRITE(SP_PC_REG, address);
    return 0;
}
