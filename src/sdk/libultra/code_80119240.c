#include "include_asm.h"


#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 osRecvMesg(OSMesgQueue *queue, OSMesg *out, s32 flags) {
    u32 mask = __osDisableInt();

    while (queue->validCount == 0) {
        if (flags == OS_MESG_NOBLOCK) {
            __osRestoreInt(mask);
            return -1;
        }
        D_80146100->state = OS_STATE_WAITING;
        __osEnqueueAndYield(&queue->mtqueue);
    }
    if (out) {
        *out = queue->msg[queue->first];
    }
    queue->first = (queue->first + 1) % queue->msgCount;
    queue->validCount--;
    if (queue->fullqueue->next) {
        osStartThread(__osPopThread(&queue->fullqueue));
    }
    __osRestoreInt(mask);
    return 0;
}
#else
INCLUDE_ASM("span_1000", osRecvMesg);
#endif
