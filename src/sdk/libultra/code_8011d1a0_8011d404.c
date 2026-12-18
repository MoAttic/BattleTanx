#include "sdk/device_state.h"

const u8 *stringFindChar(const u8 *string, s32 value) {
    u8 target = value;

    while (*string != target) {
        if (!*string) {
            return NULL;
        }
        string++;
    }
    return string;
}
