#include "include_asm.h"


#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osViSetEvent(OSMesgQueue *queue, OSMesg message, u32 retraces) {
    u32 mask = __osDisableInt();

    D_auto_80146184->queue = queue;
    D_auto_80146184->message = message;
    D_auto_80146184->retraceCount = retraces;
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", osViSetEvent);
#endif
