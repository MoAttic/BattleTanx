#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/controller_io.h"

s32 pakCheckStatus(OSMesgQueue *queue, s32 channel) {
    OSContStatus status[4];
    u8 pattern;
    OSMesg reply;
    s32 result;

    pakPackStatusRequest(0);
    __osSiRawStartDma(OS_WRITE, D_auto_803C6290);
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
#else
INCLUDE_ASM("span_1000", pakCheckStatus);
#endif
