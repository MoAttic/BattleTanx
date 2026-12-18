#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void *audioDriverStateInit(u8 **state)
{
    u8 *initialized;
    initialized = &D_80152F80;
    if (*initialized == 0) {
        D_80152F88 = (u8 *)&D_80150398;
        D_80152F84.firstUsed = 0;
        *initialized = 1;
    }
    *state = initialized;
    return audioDmaGetBuffer;
}

#ifdef NON_MATCHING
#include "game/music_data.h"
#include "sdk/voice_lists.h"

u32 audioDmaGetBuffer(u32 address, u32 length) {
    AudioDmaBuffer *buffer = D_80152F84.firstUsed;
    AudioDmaBuffer *before = NULL;
    u32 odd;

    while (buffer && buffer->startAddr <= address) {
        before = buffer;
        if (address + length <= buffer->startAddr + 0xA00) {
            buffer->lastFrame = D_80125768;
            return osVirtualToPhysical(buffer->ptr + (address - buffer->startAddr));
        }
        buffer = (AudioDmaBuffer *)buffer->link.prev;
    }

    buffer = D_80152F84.firstFree;
    D_80152F84.firstFree = (AudioDmaBuffer *)buffer->link.prev;
    audioUnlinkNode(&buffer->link);
    if (before) {
        audioLinkNode(&buffer->link, &before->link);
    } else {
        buffer->link.prev = (ListNode *)D_80152F84.firstUsed;
        buffer->link.next = NULL;
        if (D_80152F84.firstUsed) {
            D_80152F84.firstUsed->link.next = &buffer->link;
        }
        D_80152F84.firstUsed = buffer;
    }

    odd = address & 1;
    buffer->startAddr = address - odd;
    buffer->lastFrame = D_80125768;
    osPiStartDma(&D_auto_80152BE8[D_8012576C++], 0, 0, buffer->startAddr,
                 buffer->ptr, 0xA00, (OSMesgQueue *)&D_801529D8);
    return osVirtualToPhysical(buffer->ptr) + odd;
}
#else
INCLUDE_ASM("span_1000", audioDmaGetBuffer);
#endif
