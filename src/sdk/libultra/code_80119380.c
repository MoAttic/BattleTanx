#include "include_asm.h"


#ifdef NON_MATCHING
#include "sdk/device_state.h"

void __osResetGlobalIntMask(u32 bits) {
    u32 mask = __osDisableInt();

    D_80145DB0 &= ~(bits & ~0x401);
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", __osResetGlobalIntMask);
#endif
