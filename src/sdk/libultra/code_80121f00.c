#include "sdk/device_state.h"

VideoContext *D_auto_80146180 = &D_auto_80146120[0];
VideoContext *D_auto_80146184 = &D_auto_80146120[1];

VideoContext *__osViGetCurrentContext(void) {
    return D_auto_80146180;
}
