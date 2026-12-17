#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

void func_8011D950(void *context, AudioParameter *parameter, s16 value) {
    parameter->value = value;
}
#else
INCLUDE_ASM("span_1000", func_8011D950);
#endif
INCLUDE_ASM("span_1000", func_8011D960);
