#include "include_asm.h"

INCLUDE_ASM("span_1000", func_801207B0);
INCLUDE_ASM("span_1000", func_80120858);
INCLUDE_ASM("span_1000", func_80120910);
INCLUDE_ASM("span_1000", func_80120A98);
INCLUDE_ASM("span_1000", func_80120C24);
INCLUDE_ASM("span_1000", func_80120E48);
#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

s32 func_801210A4(FilterState *filter, s32 parameter, void *value) {
    if (parameter == 1) {
        filter->input = value;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_801210A4);
#endif
INCLUDE_ASM("span_1000", func_801210BC);
