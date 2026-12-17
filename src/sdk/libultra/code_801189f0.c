#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

OSPiHandle *osCartRomInit(void) {
    OSPiHandle *cart = &D_auto_803C74A0;
    u32 timing = 0;
    u32 mask;

    if (cart->baseAddress == 0xB0000000) {
        return cart;
    }
    cart->type = 0;
    cart->baseAddress = 0xB0000000;
    osPiRawReadIo(0, &timing);
    cart->latency = timing & 0xFF;
    cart->pulse = (timing >> 8) & 0xFF;
    cart->pageSize = (timing >> 16) & 0xF;
    cart->relDuration = (timing >> 20) & 0xF;
    cart->domain = 0;
    cart->speed = 0;
    bzero(&cart->transferInfo, sizeof(cart->transferInfo));
    mask = __osDisableInt();
    cart->next = D_auto_80145DDC;
    D_auto_80145DDC = cart;
    __osRestoreInt(mask);
    return cart;
}
#else
INCLUDE_ASM("span_1000", osCartRomInit);
#endif
