#include "include_asm.h"

#include <ultra64.h>
#include "shared/bt_gfx.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007EBA0.h"
void frameSetOverlayEnvColor(u8 color[4])
{
    FrameState *frame = frameGetState();
    Gfx *command = frame->overlay;
    frame->overlay = command + 1;
    gDPSetEnvColor(command, color[0], color[1], color[2], color[3]);
}


void frameSetVertexColor(const u8 color[4]) {
    FrameState *frame = frameGetState();
    typedef struct Color {
        u8 rgba[4];
    } Color;

    *(Color *)frame->color = *(const Color *)color;
}
