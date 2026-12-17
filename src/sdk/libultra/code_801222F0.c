#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osViSwapBuffer(void *buffer) {
    u32 mask = __osDisableInt();

    D_auto_80146184->framebuffer = buffer;
    D_auto_80146184->state |= 0x10;
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", osViSwapBuffer);
#endif
#ifdef NON_MATCHING
void __osViSwapContext(void) {
    VideoContext *next = D_auto_80146184;
    OSViCommonRegs *common = &next->mode->comRegs;
    OSViFieldRegs *field = &next->mode->fldRegs[IO_READ(VI_CURRENT_REG) & 1];
    u32 base = osVirtualToPhysical(next->framebuffer);
    u32 origin = base + field->origin;
    u32 hStart;

    if (next->state & 2) {
        next->xScale |= common->xScale & ~0xFFFU;
    } else {
        next->xScale = common->xScale;
    }
    if (next->state & 4) {
        next->yScale = (u32)(next->yFactor * (field->yScale & 0xFFF));
        next->yScale |= field->yScale & ~0xFFFU;
    } else {
        next->yScale = field->yScale;
    }
    hStart = (next->state & 0x20) ? 0 : common->hStart;
    if (next->state & 0x40) {
        next->yScale = 0;
        origin = base;
    }
    if (next->state & 0x80) {
        next->yScale = (u32)(next->yOffset & 0x3FF) << 16;
        origin = base;
    }

    IO_WRITE(VI_ORIGIN_REG, origin);
    IO_WRITE(VI_WIDTH_REG, common->width);
    IO_WRITE(VI_BURST_REG, common->burst);
    IO_WRITE(VI_V_SYNC_REG, common->vSync);
    IO_WRITE(VI_H_SYNC_REG, common->hSync);
    IO_WRITE(VI_LEAP_REG, common->leap);
    IO_WRITE(VI_H_START_REG, hStart);
    IO_WRITE(VI_V_START_REG, field->vStart);
    IO_WRITE(VI_V_BURST_REG, field->vBurst);
    IO_WRITE(VI_INTR_REG, field->vIntr);
    IO_WRITE(VI_X_SCALE_REG, next->xScale);
    IO_WRITE(VI_Y_SCALE_REG, next->yScale);
    IO_WRITE(VI_CONTROL_REG, next->control);

    D_auto_80146184 = D_auto_80146180;
    D_auto_80146180 = next;
    *D_auto_80146184 = *D_auto_80146180;
}
#else
INCLUDE_ASM("span_1000", __osViSwapContext);
#endif
