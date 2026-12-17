#include "include_asm.h"


#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 osSendMesg(OSMesgQueue *queue, OSMesg message, s32 flags) {
    u32 mask = __osDisableInt();
    s32 index;

    while (queue->validCount >= queue->msgCount) {
        if (flags != OS_MESG_BLOCK) {
            __osRestoreInt(mask);
            return -1;
        }
        D_80146100->state = OS_STATE_WAITING;
        __osEnqueueAndYield(&queue->fullqueue);
    }
    index = (queue->first + queue->validCount) % queue->msgCount;
    queue->msg[index] = message;
    queue->validCount++;
    if (queue->mtqueue->next) {
        osStartThread(__osPopThread(&queue->mtqueue));
    }
    __osRestoreInt(mask);
    return 0;
}
#else
INCLUDE_ASM("span_1000", osSendMesg);
#endif
