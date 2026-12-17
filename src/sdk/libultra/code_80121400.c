#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

s32 func_80121400(FilterState *filter, s32 parameter, void *value) {
    if (parameter == 1) {
        filter->input = value;
        filter->output = value;
    } else if (parameter == 6) {
        filter->output = value;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80121400);
#endif
INCLUDE_ASM("span_1000", func_80121434);
INCLUDE_ASM("span_1000", func_801214C0);
