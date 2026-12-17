#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 __osAiDeviceBusy(void) {
    return (IO_READ(AI_STATUS_REG) & 0x80000000U) != 0;
}
#else
INCLUDE_ASM("span_1000", __osAiDeviceBusy);
#endif
INCLUDE_ASM("span_1000", osContStartReadData);
INCLUDE_ASM("span_1000", osContGetReadData);
INCLUDE_ASM("span_1000", __osPackReadData);
