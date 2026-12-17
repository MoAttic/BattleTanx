#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

OSTime osGetTime(void) {
    u32 mask = __osDisableInt();
    u32 count = osGetCount();
    u32 elapsed = count - D_auto_803C7648;
    OSTime base = D_auto_803C7640;

    __osRestoreInt(mask);
    return base + elapsed;
}
#else
INCLUDE_ASM("span_1000", osGetTime);
#endif
