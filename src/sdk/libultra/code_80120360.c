#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

s32 func_80120360(AudioBufferList *list, s32 parameter, void *buffer) {
    if (parameter == 2) {
        list->buffers[list->count++] = buffer;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80120360);
#endif
INCLUDE_ASM("span_1000", func_80120390);
INCLUDE_ASM("span_1000", func_801204B0);
INCLUDE_ASM("span_1000", func_8012059C);
