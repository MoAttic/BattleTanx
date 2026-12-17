#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osYieldThread(void) {
    u32 mask = __osDisableInt();

    D_80146100->state = OS_STATE_RUNNABLE;
    __osEnqueueAndYield(&D_801460F8);
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", osYieldThread);
#endif
