#include "include_asm.h"

INCLUDE_ASM("span_1000", _VirtualToPhysicalTask);
INCLUDE_ASM("span_1000", osSpTaskLoad);
#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osSpTaskStartGo(OSTask *task) {
    while (__osSpDeviceBusy()) {
    }
    __osSpSetStatus(SP_CLR_HALT | SP_CLR_BROKE | SP_CLR_SSTEP | SP_SET_INTR_BREAK);
}
#else
INCLUDE_ASM("span_1000", osSpTaskStartGo);
#endif
