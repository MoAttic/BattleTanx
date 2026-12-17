#include "sdk/device_state.h"

void __osSpSetStatus(int status) {
    IO_WRITE(SP_STATUS_REG, status);
}
