#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void __osEnqueueThread(OSThread **queue, OSThread *thread) {
    OSThread **position = queue;

    while ((*position)->priority >= thread->priority) {
        position = &(*position)->next;
    }
    thread->next = *position;
    *position = thread;
    thread->queue = queue;
}
#else
INCLUDE_ASM("span_1000", __osEnqueueThread);
#endif

#ifdef NON_MATCHING
#include "sdk/device_state.h"

OSThread *__osPopThread(OSThread **queue) {
    OSThread *head = *queue;

    *queue = head->next;
    return head;
}
#else
INCLUDE_ASM("span_1000", __osPopThread);
#endif

INCLUDE_ASM("span_1000", __osDispatchThread);

INCLUDE_ASM("span_1000", __osCleanupThread);
