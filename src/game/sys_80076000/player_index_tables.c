#include "game/effect_calls.h"
#include "include_asm.h"

#include "game/sys_80076000.h"

void playerIndexTablesInit(void) {
    s32 i;
    u8 value;

    for (i = 0; i < 4; i++) {
        value = i;
        D_801260A4[i] = value;
        D_801260A0[i] = value;
    }
}
