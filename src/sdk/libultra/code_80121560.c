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

#ifdef NON_MATCHING
void __osTimerInterrupt(void) {
    OSTimer *timer;
    u32 now;
    u32 elapsed;

    if (D_80146110->next == D_80146110) {
        return;
    }
    for (;;) {
        timer = D_80146110->next;
        if (timer == D_80146110) {
            __osSetCompare(0);
            D_auto_803C7650 = 0;
            return;
        }
        now = osGetCount();
        elapsed = now - D_auto_803C7650;
        D_auto_803C7650 = now;
        if (elapsed < timer->value) {
            timer->value -= elapsed;
            __osSetTimerIntr(timer->value);
            return;
        }
        timer->prev->next = timer->next;
        timer->next->prev = timer->prev;
        timer->next = NULL;
        timer->prev = NULL;
        if (timer->mq) {
            osSendMesg(timer->mq, timer->msg, OS_MESG_NOBLOCK);
        }
        if (timer->interval) {
            timer->value = timer->interval;
            __osInsertTimer(timer);
        }
    }
}
#else
INCLUDE_ASM("span_1000", __osTimerInterrupt);
#endif

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void __osSetTimerIntr(OSTime delay) {
    u32 mask = __osDisableInt();
    OSTime target;

    D_auto_803C7650 = osGetCount();
    target = D_auto_803C7650 + delay;
    __osSetCompare((u32)target);
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", __osSetTimerIntr);
#endif

#ifdef NON_MATCHING
#include "sdk/device_state.h"

OSTime __osInsertTimer(OSTimer *timer) {
    u32 mask = __osDisableInt();
    OSTimer *next = D_80146110->next;
    OSTime remaining = timer->value;

    while (next != D_80146110 && remaining > next->value) {
        remaining -= next->value;
        next = next->next;
    }
    timer->value = remaining;
    if (next != D_80146110) {
        next->value -= remaining;
    }
    timer->next = next;
    timer->prev = next->prev;
    next->prev->next = timer;
    next->prev = timer;
    __osRestoreInt(mask);
    return remaining;
}
#else
INCLUDE_ASM("span_1000", __osInsertTimer);
#endif
