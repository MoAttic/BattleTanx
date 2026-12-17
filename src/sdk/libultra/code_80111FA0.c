#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osDestroyThread(OSThread *thread) {
    u32 mask = __osDisableInt();
    OSThread **link;

    if (!thread) {
        thread = D_80146100;
    } else if (thread->state != OS_STATE_STOPPED) {
        __osDequeueThread(thread->queue, thread);
    }
    for (link = &D_auto_801460FC; *link; link = &(*link)->tlnext) {
        if (*link == thread) {
            *link = thread->tlnext;
            break;
        }
    }
    if (thread == D_80146100) {
        __osDispatchThread();
    }
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", osDestroyThread);
#endif
