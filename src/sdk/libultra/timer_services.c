#include "sdk/device_state.h"

OSTime D_auto_803C7640;

void __osTimerServicesInit(void) {
    D_auto_803C7640 = 0;
    D_auto_803C7648 = 0;
    D_auto_803C764C = 0;
    D_80146110->next = D_80146110->prev = D_80146110;
    D_80146110->interval = D_80146110->value = 0;
    D_80146110->mq = NULL;
    D_80146110->msg = 0;
}
