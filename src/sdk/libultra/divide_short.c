#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

void func_80113338(u64 *arg0, u64 *arg1, u64 arg2, s32 arg3, s16 arg4) {
    *arg0 = arg2 / (u64) arg4;
    *arg1 = arg2 % (u64) arg4;
}
#else
INCLUDE_ASM("span_1000", func_80113338);
#endif
