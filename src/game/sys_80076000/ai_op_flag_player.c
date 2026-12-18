#include "include_asm.h"

#include "game/sys_80076000.h"
#include <ultra64.h>
#include "span_1000/code_800e9538.h"
s32 aiOpFlagPlayer(struct ResetState *arg0) {
    aiFlagPlayer((s32) arg0->unk1A);
    return -1;
}

