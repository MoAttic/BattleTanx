#include "sdk/device_state.h"
s32 __osAiDeviceBusy(void) {
    register u32 status = IO_READ(AI_STATUS_REG);

    if (status & (0x80000000U)) {
        return 1;
    }
    return 0;
}
