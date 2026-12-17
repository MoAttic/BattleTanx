#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void __osSetGlobalIntMask(u32 mask) {
    u32 previous = __osDisableInt();

    D_80145DB0 |= mask;
    __osRestoreInt(previous);
}
#else
INCLUDE_ASM("span_1000", __osSetGlobalIntMask);
#endif
