#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

int __osSpGetStatus(void) {
    return IO_READ(SP_STATUS_REG);
}
#else
INCLUDE_ASM("span_1000", __osSpGetStatus);
#endif
