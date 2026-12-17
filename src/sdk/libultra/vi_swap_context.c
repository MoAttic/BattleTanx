#include "sdk/device_state.h"

void __osViSwapContext(void) {
    register OSViMode *mode;
    u32 reserved;
    u32 origin, hStart, scale;
    u32 field = 0;
    register VideoContext *next;
    register u32 base;

    next = D_auto_80146184;
    mode = next->mode;
    field = IO_READ(VI_CURRENT_REG) & 1;
    base = osVirtualToPhysical(next->framebuffer);
    origin = base + mode->fldRegs[field].origin;

    if (next->state & 2) {
        next->xScale |= mode->comRegs.xScale & ~0xFFFU;
    } else {
        next->xScale = mode->comRegs.xScale;
    }
    if (next->state & 4) {
        scale = mode->fldRegs[field].yScale & 0xFFF;
        next->yScale = (u32)(next->yFactor * scale);
        next->yScale |= mode->fldRegs[field].yScale & ~0xFFFU;
    } else {
        next->yScale = mode->fldRegs[field].yScale;
    }
    hStart = mode->comRegs.hStart;
    if (next->state & 0x20) {
        hStart = 0;
    }
    if (next->state & 0x40) {
        next->yScale = 0;
        origin = osVirtualToPhysical(next->framebuffer);
    }
    if (next->state & 0x80) {
        next->yScale = ((u32)next->yOffset << 16) & 0x3FF0000;
        origin = osVirtualToPhysical(next->framebuffer);
    }

    IO_WRITE(VI_ORIGIN_REG, origin);
    IO_WRITE(VI_WIDTH_REG, mode->comRegs.width);
    IO_WRITE(VI_BURST_REG, mode->comRegs.burst);
    IO_WRITE(VI_V_SYNC_REG, mode->comRegs.vSync);
    IO_WRITE(VI_H_SYNC_REG, mode->comRegs.hSync);
    IO_WRITE(VI_LEAP_REG, mode->comRegs.leap);
    IO_WRITE(VI_H_START_REG, hStart);
    IO_WRITE(VI_V_START_REG, mode->fldRegs[field].vStart);
    IO_WRITE(VI_V_BURST_REG, mode->fldRegs[field].vBurst);
    IO_WRITE(VI_INTR_REG, mode->fldRegs[field].vIntr);
    IO_WRITE(VI_X_SCALE_REG, next->xScale);
    IO_WRITE(VI_Y_SCALE_REG, next->yScale);
    IO_WRITE(VI_CONTROL_REG, next->control);

    D_auto_80146184 = D_auto_80146180;
    D_auto_80146180 = next;
    *D_auto_80146184 = *D_auto_80146180;
}
