#include "sdk/device_state.h"

void osSpTaskStartGo(OSTask *task) {
    while (__osSpDeviceBusy()) {
    }
    __osSpSetStatus(SP_CLR_HALT | SP_CLR_BROKE | SP_CLR_SSTEP | SP_SET_INTR_BREAK);
}
