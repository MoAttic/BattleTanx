#include "sdk/device_state.h"

void __osDequeueThread(OSThread **queue, OSThread *thread) {
    register OSThread **position = queue;
    register OSThread *current;

    while ((current = *position) != NULL) {
        if (current == thread) {
            *position = thread->next;
            break;
        }
        position = &current->next;
    }
}
