#include "include_asm.h"

#include "shared/bt_span_1000_code_80094704.h"
#include <ultra64.h>
#include "game/sys_80076000.h"
/* returnZero80096760 -- returns 0. The cartridge keeps the entry point; its caller takes the zero. */

int returnZero80096760(void) {
    return 0;
}

void *controllerGetPreset(s32 index)
{
    return D_80125D50 + index * 68;
}

