#include "sdk/device_state.h"

s32 osSendMesg(OSMesgQueue *queue, OSMesg message, s32 flags) {
    register u32 mask = __osDisableInt();
    register s32 index;

    while (queue->validCount >= queue->msgCount) {
        if (flags == OS_MESG_BLOCK) {
            D_80146100->state = OS_STATE_WAITING;
            __osEnqueueAndYield(&queue->fullqueue);
        } else {
            __osRestoreInt(mask);
            return -1;
        }
    }
    index = (queue->first + queue->validCount) % queue->msgCount;
    queue->msg[index] = message;
    queue->validCount++;
    if (queue->mtqueue->next) {
        register OSThread *thread = __osPopThread(&queue->mtqueue);

        osStartThread(thread);
    }
    __osRestoreInt(mask);
    return 0;
}
