#include "sdk/device_state.h"

void __osSetTimerIntr(OSTime delay) {
    OSTime target;
    u32 mask = __osDisableInt();

    D_auto_803C7650 = osGetCount();
    target = D_auto_803C7650 + delay;
    __osSetCompare((u32)target);
    __osRestoreInt(mask);
}
