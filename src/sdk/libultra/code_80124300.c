#include "sdk/device_state.h"

void osYieldThread(void) {
    register u32 mask = __osDisableInt();

    D_80146100->state = OS_STATE_RUNNABLE;
    __osEnqueueAndYield(&D_801460F8);
    __osRestoreInt(mask);
}
