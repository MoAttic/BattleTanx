#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void __osSpSetStatus(int status) {
    IO_WRITE(SP_STATUS_REG, status);
}
#else
INCLUDE_ASM("span_1000", __osSpSetStatus);
#endif
INCLUDE_DATA("span_1000", D_8011D0DC);
