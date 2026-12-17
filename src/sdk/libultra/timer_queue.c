#include "include_asm.h"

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
