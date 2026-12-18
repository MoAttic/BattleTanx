#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"


void audioForwardCall80079C20(s32 arg0) {
    musicStartTrack(arg0);
}

int gameMusicStop(void) {
    return musicStop();
}

