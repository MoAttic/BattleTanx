#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void __osDequeueThread(OSThread **queue, OSThread *thread) {
    while (*queue) {
        if (*queue == thread) {
            *queue = thread->next;
            break;
        }
        queue = &(*queue)->next;
    }
}
#else
INCLUDE_ASM("span_1000", __osDequeueThread);
#endif
INCLUDE_ASM("span_1000", __osTimerServicesInit);
INCLUDE_ASM("span_1000", __osTimerInterrupt);
INCLUDE_ASM("span_1000", __osSetTimerIntr);
INCLUDE_ASM("span_1000", __osInsertTimer);
