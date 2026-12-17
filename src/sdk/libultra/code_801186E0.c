#include "sdk/device_state.h"

s32 osJamMesg(OSMesgQueue *queue, OSMesg message, s32 flags) {
    register u32 mask = __osDisableInt();

    while (queue->validCount >= queue->msgCount) {
        if (flags == OS_MESG_BLOCK) {
            D_80146100->state = OS_STATE_WAITING;
            __osEnqueueAndYield(&queue->fullqueue);
        } else {
            __osRestoreInt(mask);
            return -1;
        }
    }
    queue->first = (queue->first + queue->msgCount - 1) % queue->msgCount;
    queue->msg[queue->first] = message;
    queue->validCount++;
    if (queue->mtqueue->next) {
        register OSThread *thread = __osPopThread(&queue->mtqueue);

        osStartThread(thread);
    }
    __osRestoreInt(mask);
    return 0;
}

OSMesgQueue *osPiGetCmdQueue(void) {
    if (!D_auto_80145DC0.active) {
        return NULL;
    }
    return D_auto_80145DC0.cmdQueue;
}
