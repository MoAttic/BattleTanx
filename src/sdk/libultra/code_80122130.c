#include "sdk/device_state.h"

void osViSetSpecialFeatures(u32 features) {
    register u32 mask = __osDisableInt();

    if (features & OS_VI_GAMMA_ON) {
        D_auto_80146184->control |= VI_CTRL_GAMMA_ON;
    }
    if (features & OS_VI_GAMMA_OFF) {
        D_auto_80146184->control &= ~VI_CTRL_GAMMA_ON;
    }
    if (features & OS_VI_GAMMA_DITHER_ON) {
        D_auto_80146184->control |= VI_CTRL_GAMMA_DITHER_ON;
    }
    if (features & OS_VI_GAMMA_DITHER_OFF) {
        D_auto_80146184->control &= ~VI_CTRL_GAMMA_DITHER_ON;
    }
    if (features & OS_VI_DIVOT_ON) {
        D_auto_80146184->control |= VI_CTRL_DIVOT_ON;
    }
    if (features & OS_VI_DIVOT_OFF) {
        D_auto_80146184->control &= ~VI_CTRL_DIVOT_ON;
    }
    if (features & OS_VI_DITHER_FILTER_ON) {
        D_auto_80146184->control |= VI_CTRL_DITHER_FILTER_ON;
        D_auto_80146184->control &= ~VI_CTRL_ANTIALIAS_MASK;
    }
    if (features & OS_VI_DITHER_FILTER_OFF) {
        D_auto_80146184->control &= ~VI_CTRL_DITHER_FILTER_ON;
        D_auto_80146184->control |= D_auto_80146184->mode->comRegs.ctrl & VI_CTRL_ANTIALIAS_MASK;
    }
    D_auto_80146184->state |= 8;
    __osRestoreInt(mask);
}
