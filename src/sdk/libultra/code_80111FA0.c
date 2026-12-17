#include "sdk/device_state.h"

void osDestroyThread(OSThread *thread) {
    register u32 mask = __osDisableInt();
    register OSThread *previous;
    register OSThread *next;

    if (!thread) {
        thread = D_80146100;
    } else if (thread->state != OS_STATE_STOPPED) {
        __osDequeueThread(thread->queue, thread);
    }
    if (D_auto_801460FC == thread) {
        D_auto_801460FC = D_auto_801460FC->tlnext;
    } else {
        previous = D_auto_801460FC;
        while ((next = previous->tlnext) != NULL) {
            if (next == thread) {
                previous->tlnext = thread->tlnext;
                break;
            }
            previous = next;
        }
    }
    if (thread == D_80146100) {
        __osDispatchThread();
    }
    __osRestoreInt(mask);
}
