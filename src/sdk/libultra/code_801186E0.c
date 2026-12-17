#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 osJamMesg(OSMesgQueue *queue, OSMesg message, s32 flags) {
    u32 mask = __osDisableInt();

    while (queue->validCount >= queue->msgCount) {
        if (flags != OS_MESG_BLOCK) {
            __osRestoreInt(mask);
            return -1;
        }
        D_80146100->state = OS_STATE_WAITING;
        __osEnqueueAndYield(&queue->fullqueue);
    }
    queue->first = (queue->first + queue->msgCount - 1) % queue->msgCount;
    queue->msg[queue->first] = message;
    queue->validCount++;
    if (queue->mtqueue->next) {
        osStartThread(__osPopThread(&queue->mtqueue));
    }
    __osRestoreInt(mask);
    return 0;
}
#else
INCLUDE_ASM("span_1000", osJamMesg);
#endif
#ifdef NON_MATCHING
#include "sdk/device_state.h"

OSMesgQueue *osPiGetCmdQueue(void) {
    return D_auto_80145DC0.active ? D_auto_80145DC0.cmdQueue : NULL;
}
#else
INCLUDE_ASM("span_1000", osPiGetCmdQueue);
#endif
