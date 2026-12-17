#include "include_asm.h"

INCLUDE_ASM("span_1000", func_80115D7C);

#ifdef NON_MATCHING
#include "sdk/libultra.h"

int pakSelectBank(Ctx *ctx) {
    unsigned char block[32];
    int i;

    for (i = 0; i < 32; i++) {
        block[i] = ctx->unk_65;
    }
    return __osContRamRead(ctx->unk_4, ctx->unk_8, 1024, block, 0);
}
#else
INCLUDE_ASM("span_1000", pakSelectBank);
#endif
