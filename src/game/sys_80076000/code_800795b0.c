#include "include_asm.h"

#include "game/sys_801121e0.h"
#include <ultra64.h>
#include "game/sys_80076000.h"

int audioSendStartMessage(void) {
    osSendMesg(&D_80152F90, 1, 0);
    return D_80125764;
}

int audioSendReplyMessage(void) {
    osSendMesg(&D_801B4A28, D_80152A10, 1);
    D_80125764 = 0;
}

