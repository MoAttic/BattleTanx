#include "sdk/device_state.h"

void osStartThread(OSThread *thread) {
    register u32 mask = __osDisableInt();

    switch (thread->state) {
    case OS_STATE_WAITING:
        thread->state = OS_STATE_RUNNABLE;
        __osEnqueueThread(&D_801460F8, thread);
        break;
    case OS_STATE_STOPPED:
        if (!thread->queue || thread->queue == &D_801460F8) {
            thread->state = OS_STATE_RUNNABLE;
            __osEnqueueThread(&D_801460F8, thread);
        } else {
            thread->state = OS_STATE_WAITING;
            __osEnqueueThread(thread->queue, thread);
            __osEnqueueThread(&D_801460F8, __osPopThread(thread->queue));
        }
        break;
    }
    if (!D_80146100) {
        __osDispatchThread();
    } else if (D_80146100->priority < D_801460F8->priority) {
        D_80146100->state = OS_STATE_RUNNABLE;
        __osEnqueueAndYield(&D_801460F8);
    }
    __osRestoreInt(mask);
}

void osStopThread(OSThread *thread) {
    register u32 mask = __osDisableInt();
    register s32 state;

    if (thread == NULL) {
        state = OS_STATE_RUNNING;
    } else {
        state = thread->state;
    }
    switch (state) {
    case OS_STATE_RUNNING:
        D_80146100->state = OS_STATE_STOPPED;
        __osEnqueueAndYield(NULL);
        break;
    case OS_STATE_RUNNABLE:
    case OS_STATE_WAITING:
        thread->state = OS_STATE_STOPPED;
        __osDequeueThread(thread->queue, thread);
        break;
    }
    __osRestoreInt(mask);
}
