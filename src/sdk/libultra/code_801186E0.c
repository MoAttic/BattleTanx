#include "include_asm.h"

INCLUDE_ASM("span_1000", osJamMesg);
#ifdef NON_MATCHING
#include "sdk/device_state.h"

OSMesgQueue *osPiGetCmdQueue(void) {
    return D_auto_80145DC0 ? D_auto_80145DC8 : NULL;
}
#else
INCLUDE_ASM("span_1000", osPiGetCmdQueue);
#endif
