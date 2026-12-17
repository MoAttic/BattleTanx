#include "sdk/controller_io.h"

s32 osContStartReadData(OSMesgQueue *queue) {
    s32 result = 0;
    int i;

    __osSiGetAccess();
    if (D_803C4DC0 != 1) {
        __osPackReadData();
        result = __osSiRawStartDma(OS_WRITE, D_803C4D80);
        osRecvMesg(queue, NULL, OS_MESG_BLOCK);
    }
    for (i = 0; i < 16; i++) {
        D_803C4D80[i] = 0xFF;
    }
    D_auto_803C4DBC = 0;
    result = __osSiRawStartDma(OS_READ, D_803C4D80);
    D_803C4DC0 = 1;
    __osSiRelAccess();
    return result;
}
