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

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void __osTimerServicesInit(void) {
    D_auto_803C7640 = 0;
    D_auto_803C7648 = 0;
    D_auto_803C764C = 0;
    D_80146110->next = D_80146110->prev = D_80146110;
    D_80146110->interval = D_80146110->value = 0;
    D_80146110->mq = NULL;
    D_80146110->msg = 0;
}
#else
INCLUDE_ASM("span_1000", __osTimerServicesInit);
#endif
