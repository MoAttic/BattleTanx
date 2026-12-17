#include "sdk/device_state.h"

OSPiHandle D_auto_803C5FD0;

OSPiHandle *osLeoDiskInit(void) {
    u32 mask;

    D_auto_803C5FD0.type = 2;
    D_auto_803C5FD0.baseAddress = 0xA5000000;
    D_auto_803C5FD0.latency = 3;
    D_auto_803C5FD0.pulse = 6;
    D_auto_803C5FD0.pageSize = 6;
    D_auto_803C5FD0.relDuration = 2;
    D_auto_803C5FD0.domain = PI_DOMAIN2;
    IO_WRITE(PI_BSD_DOM2_LAT_REG, D_auto_803C5FD0.latency);
    IO_WRITE(PI_BSD_DOM2_PWD_REG, D_auto_803C5FD0.pulse);
    IO_WRITE(PI_BSD_DOM2_PGS_REG, D_auto_803C5FD0.pageSize);
    IO_WRITE(PI_BSD_DOM2_RLS_REG, D_auto_803C5FD0.relDuration);
    D_auto_803C5FD0.speed = 0;
    bzero(&D_auto_803C5FD0.transferInfo, sizeof(D_auto_803C5FD0.transferInfo));
    mask = __osDisableInt();
    D_auto_803C5FD0.next = D_auto_80145DDC;
    D_auto_80145DDC = &D_auto_803C5FD0;
    D_803C6044 = &D_auto_803C5FD0;
    __osRestoreInt(mask);
    return &D_auto_803C5FD0;
}
