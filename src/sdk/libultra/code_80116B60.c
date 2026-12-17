#include "sdk/controller_io.h"

s32 pakCheckStatus(OSMesgQueue *queue, s32 channel) {
    s32 result = 0;
    OSMesg reply;
    u8 pattern;
    OSContStatus status[4];

    pakPackStatusRequest(0);
    result = __osSiRawStartDma(OS_WRITE, D_auto_803C6290);
    osRecvMesg(queue, &reply, OS_MESG_BLOCK);
    result = __osSiRawStartDma(OS_READ, D_auto_803C6290);
    osRecvMesg(queue, &reply, OS_MESG_BLOCK);
    pakDecodeStatus(&pattern, status);
    if ((status[channel].status & CONT_CARD_ON) && (status[channel].status & CONT_CARD_PULL)) {
        return PFS_ERR_NEW_PACK;
    }
    if (status[channel].errno || !(status[channel].status & CONT_CARD_ON)) {
        return PFS_ERR_NOPACK;
    }
    if (status[channel].status & CONT_ADDR_CRC_ER) {
        return PFS_ERR_CONTRFAIL;
    }
    return result;
}
