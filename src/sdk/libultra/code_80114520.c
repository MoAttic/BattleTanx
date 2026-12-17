#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

u8 __osContAddressCrc(u16 address) {
    u8 crc = 0;
    u8 feedback;
    int i;

    /* Shift in eleven address bits followed by five zero bits. */
    for (i = 0; i < 16; i++) {
        feedback = (crc & 0x10) ? 0x15 : 0;
        crc <<= 1;
        crc |= (address & 0x400) ? 1 : 0;
        address <<= 1;
        crc ^= feedback;
    }
    return crc & 0x1F;
}
#else
INCLUDE_ASM("span_1000", __osContAddressCrc);
#endif
