#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void *osViGetCurrentFramebuffer(void) {
    u32 mask = __osDisableInt();
    void *buffer = D_auto_80146180->framebuffer;

    __osRestoreInt(mask);
    return buffer;
}
#else
INCLUDE_ASM("span_1000", osViGetCurrentFramebuffer);
#endif
INCLUDE_ASM("span_1000", osCreateViManager);
INCLUDE_ASM("span_1000", viMgrMain);
