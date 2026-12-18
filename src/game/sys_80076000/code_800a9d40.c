#include "include_asm.h"

#include "game/sys_80076000.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_8007eba0.h"
void frameSetPrimColor(u8 *color)
{
    FrameState *frame = frameGetState();
    Gfx *command = frame->main;
    frame->main = command + 1;
    gDPSetPrimColor(command, 0, 0, color[0], color[1], color[2], color[3]);
}

