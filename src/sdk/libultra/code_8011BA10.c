#include "include_asm.h"


#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osSetEventMesg(OSEvent event, OSMesgQueue *queue, OSMesg message) {
    u32 mask = __osDisableInt();
    EventBinding *binding = &D_auto_803C7540[event];

    binding->queue = queue;
    binding->message = message;
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", osSetEventMesg);
#endif
