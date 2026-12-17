#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 __osSpSetPc(u32 address) {
    if (!(IO_READ(SP_STATUS_REG) & SP_STATUS_HALT)) {
        return -1;
    }
    IO_WRITE(SP_PC_REG, address);
    return 0;
}
#else
INCLUDE_ASM("span_1000", __osSpSetPc);
#endif
