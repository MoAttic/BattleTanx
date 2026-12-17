#include "sdk/device_state.h"

void osViSetMode(OSViMode *mode) {
    register u32 mask = __osDisableInt();

    D_auto_80146184->mode = mode;
    D_auto_80146184->state = 1;
    D_auto_80146184->control = D_auto_80146184->mode->comRegs.ctrl;
    __osRestoreInt(mask);
}
