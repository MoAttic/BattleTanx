#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

VideoContext *__osViGetCurrentContext(void) {
    return D_auto_80146180;
}
#else
INCLUDE_ASM("span_1000", __osViGetCurrentContext);
#endif
