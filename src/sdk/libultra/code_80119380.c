#include "sdk/os_calls.h"
#include "sdk/device_state.h"

u32 D_80145DB0 = OS_IM_ALL;

void __osResetGlobalIntMask(u32 bits) {
    register u32 mask = __osDisableInt();

    D_80145DB0 &= ~(bits & ~0x401);
    __osRestoreInt(mask);
}
