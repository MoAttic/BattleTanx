#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osViSetSpecialFeatures(u32 features) {
    u32 mask = __osDisableInt();
    VideoContext *next = D_auto_80146184;

    if (features & OS_VI_GAMMA_ON) {
        next->control |= VI_CTRL_GAMMA_ON;
    }
    if (features & OS_VI_GAMMA_OFF) {
        next->control &= ~VI_CTRL_GAMMA_ON;
    }
    if (features & OS_VI_GAMMA_DITHER_ON) {
        next->control |= VI_CTRL_GAMMA_DITHER_ON;
    }
    if (features & OS_VI_GAMMA_DITHER_OFF) {
        next->control &= ~VI_CTRL_GAMMA_DITHER_ON;
    }
    if (features & OS_VI_DIVOT_ON) {
        next->control |= VI_CTRL_DIVOT_ON;
    }
    if (features & OS_VI_DIVOT_OFF) {
        next->control &= ~VI_CTRL_DIVOT_ON;
    }
    if (features & OS_VI_DITHER_FILTER_ON) {
        next->control |= VI_CTRL_DITHER_FILTER_ON;
        next->control &= ~VI_CTRL_ANTIALIAS_MASK;
    }
    if (features & OS_VI_DITHER_FILTER_OFF) {
        next->control &= ~VI_CTRL_DITHER_FILTER_ON;
        next->control |= next->mode->comRegs.ctrl & VI_CTRL_ANTIALIAS_MASK;
    }
    next->state |= 8;
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", osViSetSpecialFeatures);
#endif
