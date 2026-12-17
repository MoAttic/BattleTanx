#include "include_asm.h"

#ifdef NON_MATCHING
#include "game/sys_80076000.h"

void func_800A3070(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_801260A4[i] = i;
        D_801260A0[i] = i;
    }
}
#else
INCLUDE_ASM("span_1000", func_800A3070);
#endif
