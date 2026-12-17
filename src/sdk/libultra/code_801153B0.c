#include "ultra64.h"
#include "sdk/libultra.h"

s32 pakSumBytes(const u8 *bytes, s32 count) {
    s32 i;
    u32 sum = 0;
    const u8 *cursor = bytes;

    for (i = 0; i < count; i++) {
        sum += *cursor++;
        sum &= 0xFFFF;
    }
    return (u16)sum;
}

int pakChecksumId(Header *header, unsigned short *sum, unsigned short *inverse) {
    unsigned short word = 0;
    unsigned int i;

    *sum = *inverse = 0;
    for (i = 0; i < 28; i += 2) {
        word = *(const unsigned short *)((const unsigned char *)header + i);
        *sum += word;
        *inverse += ~word;
    }
    return 0;
}
