#include "sdk/device_state.h"

int __osSpGetStatus(void) {
    return IO_READ(SP_STATUS_REG);
}
