#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"


void func_80079BB4(s32 arg0) {
    func_80079C20(arg0);
}

int gameMusicStop(void) {
    return musicStop();
}

