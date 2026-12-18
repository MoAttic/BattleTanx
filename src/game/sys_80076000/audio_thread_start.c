#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void gameAudioThreadStart(void) {
    audioCreateThread(0x14);
}

void audioInitAfterSlotsEnable(s32 input)
{
    s16 *flag;
    s32 i;
    s16 value;

    value = 1;
    i = 31;
    flag = &D_801B4A96;
    do {
        *flag = value;
        i--;
        flag--;
    } while (i >= 0);
    gameAudioInit(input);
}
