#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
int displayListEndAndCall(Gfx *arg0, Gfx *arg1) {
    gSPEndDisplayList(arg0);
    frameCallList0(arg1);
}

INCLUDE_DATA("span_1000", D_80106B54);
