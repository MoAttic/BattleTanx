#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/sys_8011c210.h"
#include "span_1000/code_8007963c.h"
s32 musicStop(void)
{
    sequenceSetVolume(D_80150350, 0);
    audioPostEventType11(D_80150350);
    D_80125710 = -1;
    return -1;
}

