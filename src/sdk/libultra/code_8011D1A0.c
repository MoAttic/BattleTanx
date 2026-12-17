#include "include_asm.h"


#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osStartThread(OSThread *thread) {
    u32 mask = __osDisableInt();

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
#else
INCLUDE_ASM("span_1000", osStartThread);
#endif

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osStopThread(OSThread *thread) {
    u32 mask = __osDisableInt();

    switch (thread ? thread->state : OS_STATE_RUNNING) {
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
#else
INCLUDE_ASM("span_1000", osStopThread);
#endif
#ifdef NON_MATCHING
#include "sdk/device_state.h"

u8 *func_8011D3B0(u8 *destination, const u8 *source, u32 size) {
    u8 *out = destination;

    while (size--) {
        *out++ = *source++;
    }
    return destination;
}
#else
INCLUDE_ASM("span_1000", func_8011D3B0);
#endif
