#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

void bzero(void *buffer, int length) {
    u8 *bytes = buffer;
    u32 *words;

    if (length >= 12) {
        while ((u32)bytes & 3) {
            *bytes++ = 0;
            length--;
        }
        words = (u32 *)bytes;
        while (length >= 32) {
            words[0] = words[1] = words[2] = words[3] = 0;
            words[4] = words[5] = words[6] = words[7] = 0;
            words += 8;
            length -= 32;
        }
        while (length >= 4) {
            *words++ = 0;
            length -= 4;
        }
        bytes = (u8 *)words;
    }
    while (length > 0) {
        *bytes++ = 0;
        length--;
    }
}
#else
INCLUDE_ASM("span_1000", bzero);
#endif
