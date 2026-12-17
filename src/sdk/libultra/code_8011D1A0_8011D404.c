#include "sdk/device_state.h"

const u8 *func_8011D404(const u8 *string, s32 value) {
    u8 target = value;

    while (*string != target) {
        if (!*string) {
            return NULL;
        }
        string++;
    }
    return string;
}
