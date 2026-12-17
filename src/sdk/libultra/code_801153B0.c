#include "include_asm.h"


#ifdef NON_MATCHING
#include "ultra64.h"

s32 pakSumBytes(const u8 *bytes, s32 count) {
    u32 sum = 0;
    s32 i;

    for (i = 0; i < count; i++) {
        sum += *bytes++;
        sum &= 0xFFFF;
    }
    return (u16)sum;
}
#else
INCLUDE_ASM("span_1000", pakSumBytes);
#endif

#ifdef NON_MATCHING
#include "sdk/libultra.h"

void pakChecksumId(Header *header, unsigned short *sum, unsigned short *inverse) {
    unsigned short word;
    unsigned int i;
    const unsigned char *bytes = (const unsigned char *)header;

    *sum = *inverse = 0;
    for (i = 0; i < 28; i += 2) {
        word = (bytes[i] << 8) | bytes[i + 1];
        *sum += word;
        *inverse += ~word;
    }
}
#else
INCLUDE_ASM("span_1000", pakChecksumId);
#endif
