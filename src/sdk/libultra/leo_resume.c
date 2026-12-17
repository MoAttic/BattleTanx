#include "sdk/os_calls.h"
#include "sdk/device_state.h"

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
