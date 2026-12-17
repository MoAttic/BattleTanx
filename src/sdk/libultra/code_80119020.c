#include "sdk/device_state.h"

OSPri osGetThreadPri(OSThread *thread) {
    if (!thread) {
        thread = D_80146100;
    }
    return thread->priority;
}
