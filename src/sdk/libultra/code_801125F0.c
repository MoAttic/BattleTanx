#include "include_asm.h"

INCLUDE_ASM("span_1000", __osLeoInterrupt);
#ifdef NON_MATCHING
#include "sdk/device_state.h"

void __osLeoResume(void);

void __osLeoAbnormalResume(void) {
    __OSTranxInfo *transfer = &D_803C6044->transferInfo;
    volatile u32 *status = (volatile u32 *)0xA4600010;
    volatile u32 *control = (volatile u32 *)0xA5000510;

    while (*status & 3) {}
    *control = transfer->bmCtlShadow | 0x10000000;
    while (*status & 3) {}
    *control = transfer->bmCtlShadow;
    __osLeoResume();
    *status = 2;
    D_80145DB0 |= 0x100401;
}
#else
INCLUDE_ASM("span_1000", __osLeoAbnormalResume);
#endif
#ifdef NON_MATCHING
void __osLeoResume(void) {
    EventBinding *binding = &D_auto_803C7540[OS_EVENT_PI];
    OSMesgQueue *queue = binding->queue;
    s32 slot;

    if (queue == NULL || queue->validCount >= queue->msgCount) {
        return;
    }
    slot = (queue->first + queue->validCount) % queue->msgCount;
    queue->msg[slot] = binding->message;
    queue->validCount++;
    if (queue->mtqueue->next != NULL) {
        __osEnqueueThread(&D_801460F8, __osPopThread(&queue->mtqueue));
    }
}
#else
INCLUDE_ASM("span_1000", __osLeoResume);
#endif
