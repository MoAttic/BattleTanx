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


#ifdef NON_MATCHING
void frameSetVertexColor(const u8 color[4]) {
    FrameState *frame = frameGetState();
    s32 i;

    for (i = 0; i < 4; i++) {
        frame->color[i] = color[i];
    }
}
#else
INCLUDE_ASM("span_1000", frameSetVertexColor);
#endif
