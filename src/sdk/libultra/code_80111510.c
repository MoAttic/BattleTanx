#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osCreateMesgQueue(OSMesgQueue *queue, OSMesg *messages, s32 count) {
    queue->mtqueue = &D_auto_801460F0;
    queue->fullqueue = &D_auto_801460F0;
    queue->validCount = 0;
    queue->first = 0;
    queue->msgCount = count;
    queue->msg = messages;
}
#else
INCLUDE_ASM("span_1000", osCreateMesgQueue);
#endif
