#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

extern OSPiHandle D_auto_803C5FD0;

OSPiHandle *osLeoDiskInit(void) {
    OSPiHandle *disk = &D_auto_803C5FD0;
    u32 mask;

    disk->type = 2;
    disk->baseAddress = 0xA5000000;
    disk->latency = 3;
    disk->pulse = 6;
    disk->pageSize = 6;
    disk->relDuration = 2;
    disk->domain = PI_DOMAIN2;
    IO_WRITE(PI_BSD_DOM2_LAT_REG, disk->latency);
    IO_WRITE(PI_BSD_DOM2_PWD_REG, disk->pulse);
    IO_WRITE(PI_BSD_DOM2_PGS_REG, disk->pageSize);
    IO_WRITE(PI_BSD_DOM2_RLS_REG, disk->relDuration);
    disk->speed = 0;
    bzero(&disk->transferInfo, sizeof(disk->transferInfo));
    mask = __osDisableInt();
    disk->next = D_auto_80145DDC;
    D_auto_80145DDC = disk;
    D_803C6044 = disk;
    __osRestoreInt(mask);
    return disk;
}
#else
INCLUDE_ASM("span_1000", osLeoDiskInit);
#endif
