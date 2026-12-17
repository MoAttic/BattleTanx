#include "sdk/device_state.h"

void osViBlack(u8 enabled) {
    register u32 mask = __osDisableInt();

    if (enabled) {
        D_auto_80146184->state |= 0x20;
    } else {
        D_auto_80146184->state &= ~0x20;
    }
    __osRestoreInt(mask);
}
