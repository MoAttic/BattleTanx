#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

const u8 *func_8011D404(const u8 *string, u8 value) {
    while (*string != value) {
        if (!*string) {
            return NULL;
        }
        string++;
    }
    return string;
}
#else
INCLUDE_ASM("span_1000", func_8011D404);
#endif
