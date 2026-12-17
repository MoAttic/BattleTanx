#include "sdk/device_state.h"

OSPiHandle D_auto_803C74A0;

OSPiHandle *osCartRomInit(void) {
    u32 timing = 0;
    u32 mask;

    if (D_auto_803C74A0.baseAddress == 0xB0000000) {
        return &D_auto_803C74A0;
    }
    D_auto_803C74A0.type = 0;
    D_auto_803C74A0.baseAddress = 0xB0000000;
    osPiRawReadIo(0, &timing);
    D_auto_803C74A0.latency = timing & 0xFF;
    D_auto_803C74A0.pulse = (timing >> 8) & 0xFF;
    D_auto_803C74A0.pageSize = (timing >> 16) & 0xF;
    D_auto_803C74A0.relDuration = (timing >> 20) & 0xF;
    D_auto_803C74A0.domain = 0;
    D_auto_803C74A0.speed = 0;
    bzero(&D_auto_803C74A0.transferInfo, sizeof(D_auto_803C74A0.transferInfo));
    mask = __osDisableInt();
    D_auto_803C74A0.next = D_auto_80145DDC;
    D_auto_80145DDC = &D_auto_803C74A0;
    __osRestoreInt(mask);
    return &D_auto_803C74A0;
}
