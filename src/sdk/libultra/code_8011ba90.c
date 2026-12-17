#include "sdk/os_calls.h"
#include "sdk/device_state.h"

void __osSetGlobalIntMask(u32 mask) {
    register u32 previous = __osDisableInt();

    D_80145DB0 |= mask;
    __osRestoreInt(previous);
}
