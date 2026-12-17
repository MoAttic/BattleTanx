#ifndef GAME_FRAME_LISTS_H
#define GAME_FRAME_LISTS_H

#include <ultra64.h>

typedef struct FrameSlot {
    u32 words[6];
} FrameSlot;

typedef struct FrameLists {
    u8 reserved00[0x90];
    FrameSlot slots[2];
    volatile s16 available;
    volatile s16 rendering;
    volatile s16 queued;
    volatile s16 displayed;
    s32 stride;
    u16 *pixels;
    u16 index;
    u16 reservedD2;
    s32 count;
    Gfx *lists[3];
} FrameLists;

void frameAcquireBuffer(void);

#endif
