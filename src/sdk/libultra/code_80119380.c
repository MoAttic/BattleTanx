#include "sdk/device_state.h"

void __osResetGlobalIntMask(u32 bits) {
    register u32 mask = __osDisableInt();

    D_80145DB0 &= ~(bits & ~0x401);
    __osRestoreInt(mask);
}
