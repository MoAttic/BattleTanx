#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

OSPri osGetThreadPri(OSThread *thread) {
    if (!thread) {
        thread = D_80146100;
    }
    return thread->priority;
}
#else
INCLUDE_ASM("span_1000", osGetThreadPri);
#endif
