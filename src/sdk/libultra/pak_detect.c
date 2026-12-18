#include "sdk/controller_io.h"

s32 pakDetectPattern(OSMesgQueue *queue, u8 *pattern) {
    s32 result = 0;
    OSMesg message;
    u8 connected;
    OSContStatus status[4];
    s32 i;
    u8 mask = 0;
    s32 retries = 3;

    __osSiGetAccess();
    do {
        pakPackStatusRequest(0);
        result = __osSiRawStartDma(1, D_auto_803C6290);
        osRecvMesg(queue, &message, 1);
        result = __osSiRawStartDma(0, D_auto_803C6290);
        osRecvMesg(queue, &message, 1);
        pakDecodeStatus(&connected, status);
        for (i = 0; i < D_auto_803C4DC1; i++) {
            if (!(status[i].status & 4)) {
                retries--;
                break;
            }
        }
        if (D_auto_803C4DC1 == i) {
            retries = 0;
        }
    } while (retries > 0);
    for (i = 0; i < D_auto_803C4DC1; i++) {
        if (!status[i].errno && (status[i].status & 1)) {
            mask |= 1U << i;
        }
    }
    __osSiRelAccess();
    *pattern = mask;
    return result;
}
