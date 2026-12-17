#include "sdk/device_state.h"

void *osViGetCurrentFramebuffer(void) {
    register u32 mask = __osDisableInt();
    void *buffer = D_auto_80146180->framebuffer;

    __osRestoreInt(mask);
    return buffer;
}
