#include "sdk/device_state.h"

void osViSetEvent(OSMesgQueue *queue, OSMesg message, u32 retraces) {
    register u32 mask = __osDisableInt();

    D_auto_80146184->queue = queue;
    D_auto_80146184->message = message;
    D_auto_80146184->retraceCount = retraces;
    __osRestoreInt(mask);
}
