#include "sdk/device_state.h"

OSTime osGetTime(void) {
    u32 count;
    u32 elapsed;
    OSTime base;
    register u32 mask = __osDisableInt();

    count = osGetCount();
    elapsed = count - D_auto_803C7648;
    base = D_auto_803C7640;
    __osRestoreInt(mask);
    return base + elapsed;
}
