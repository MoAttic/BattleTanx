#include "sdk/device_state.h"

s32 osRecvMesg(OSMesgQueue *queue, OSMesg *out, s32 flags) {
    register u32 mask = __osDisableInt();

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
        register OSThread *thread = __osPopThread(&queue->fullqueue);

        osStartThread(thread);
    }
    __osRestoreInt(mask);
    return 0;
}
