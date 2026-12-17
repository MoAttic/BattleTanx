#include "include_asm.h"


#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osSetThreadPri(OSThread *thread, OSPri priority) {
    u32 mask = __osDisableInt();

    if (!thread) {
        thread = D_80146100;
    }
    if (thread->priority != priority) {
        thread->priority = priority;
        if (thread != D_80146100 && thread->state != OS_STATE_STOPPED) {
            __osDequeueThread(thread->queue, thread);
            __osEnqueueThread(thread->queue, thread);
        }
        if (D_80146100->priority < D_801460F8->priority) {
            D_80146100->state = OS_STATE_RUNNABLE;
            __osEnqueueAndYield(&D_801460F8);
        }
    }
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", osSetThreadPri);
#endif


#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 osSetTimer(OSTimer *timer, OSTime delay, OSTime interval, OSMesgQueue *queue, OSMesg msg) {
    OSTime remaining;

    timer->next = NULL;
    timer->prev = NULL;
    timer->interval = interval;
    timer->value = delay ? delay : interval;
    timer->mq = queue;
    timer->msg = msg;
    remaining = __osInsertTimer(timer);
    if (D_80146110->next == timer) {
        __osSetTimerIntr(remaining);
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", osSetTimer);
#endif
