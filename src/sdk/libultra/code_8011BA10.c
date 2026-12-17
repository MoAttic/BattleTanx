#include "sdk/device_state.h"

void osSetEventMesg(OSEvent event, OSMesgQueue *queue, OSMesg message) {
    register u32 mask = __osDisableInt();
    EventBinding *binding = &D_auto_803C7540[event];

    binding->queue = queue;
    binding->message = message;
    __osRestoreInt(mask);
}
