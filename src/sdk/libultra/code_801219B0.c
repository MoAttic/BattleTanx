#include "include_asm.h"


#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osViBlack(u8 enabled) {
    u32 mask = __osDisableInt();

    if (enabled) {
        D_auto_80146184->state |= 0x20;
    } else {
        D_auto_80146184->state &= ~0x20;
    }
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", osViBlack);
#endif
INCLUDE_ASM("span_1000", __osViInit);
