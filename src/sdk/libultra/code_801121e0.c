#include "sdk/os_calls.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
s32 __osGetSR();
s32 __osSetFpcCsr(s32);
s32 __osSetSR(s32);
s32 __osSiRawReadIo(s32, s32 *);
s32 __osSiRawWriteIo(s32, s32);
s32 osPiRawReadIo(s32, u32 *);
#include "sdk/system_data.h"

void osInitialize(void) {
    s32 sp34;
    u32 sp30;
    u32 vector, word;
    sp30 = 0;
    D_auto_803C4E10 = 1;
    __osSetSR(__osGetSR() | 0x20000000);
    __osSetFpcCsr(0x01000800);
    if (__osSiRawReadIo(0x1FC007FC, &sp34) != 0) {
        do {

        } while (__osSiRawReadIo(0x1FC007FC, &sp34) != 0);
    }
    if (__osSiRawWriteIo(0x1FC007FC, sp34 | 8) != 0) {
        do {

        } while (__osSiRawWriteIo(0x1FC007FC, sp34 | 8) != 0);
    }
    for (vector = 0; vector < 0x200; vector += 0x80) {
        for (word = 0; word < 4; word++) {
            ((volatile u32 *)(0x80000000 + vector))[word] = __osException[word];
        }
    }
    osWritebackDCache(0x80000000, 0x190);
    osInvalICache(0x80000000, 0x190);
    osMapTLBRdb();
    osPiRawReadIo(4, &sp30);
    if (sp30 & ~15U) {
        D_80145DA0 = sp30 & ~15U;
    }
    D_80145DA0 = D_80145DA0 * 3 / 4;
    if (D_8000030C == 0) {
        bzero(&D_auto_8000031C, 0x40);
    }
    if (D_auto_80000300 == 0) {
        D_80145DA8 = 0x02F5B2D2;
        return;
    }
    if (D_auto_80000300 == 2) {
        D_80145DA8 = 0x02E6025C;
        return;
    }
    D_80145DA8 = 0x02E6D354;
}
#else
INCLUDE_ASM("span_1000", osInitialize);
#endif
