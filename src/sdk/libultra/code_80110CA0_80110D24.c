#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osContGetQuery(OSContStatus *status) {
    u8 pattern;

    __osContGetInitData(&pattern, status);
}
#else
INCLUDE_ASM("span_1000", osContGetQuery);
#endif
