#include "sdk/device_state.h"

void osContGetQuery(OSContStatus *status) {
    u8 pattern;

    __osContGetInitData(&pattern, status);
}
