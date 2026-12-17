#include "game/frame_lists.h"

void frameSetLists(void *lists) {
    activeFrameLists = lists;
}

u16 *frameBufferPixels(s16 index) {
    if (index != -1) {
        FrameLists *frame = activeFrameLists;
        return frame->pixels + index * frame->stride;
    }
    return NULL;
}

s16 frameFindPixelBuffer(u16 *pixels) {
    FrameLists *frame;
    u16 *current;
    s16 i;

    if (pixels == NULL) {
        return -1;
    }
    frame = activeFrameLists;
    current = frame->pixels;
    for (i = 0; i < 3; i++) {
        if (current == pixels) {
            break;
        }
        current += ((FrameLists *)activeFrameLists)->stride;
    }
    return i;
}

/* Acquisition uses the narrow result of the inline search. */
static __inline__ s16 frameFreeIndex(FrameLists *frame) {
    s16 i;
    s16 displayed;

    i = 0;
    displayed = frame->displayed;
    for (; i < 3; i++) {
        if (i != displayed && i != frame->queued && i != frame->rendering) {
            return i;
        }
    }
    return -1;
}

s32 frameFindFreeBuffer(void) {
    FrameLists *frame = activeFrameLists;
    s16 i;
    s16 displayed;

    i = 0;
    displayed = frame->displayed;
    for (; i < 3; i++) {
        if (i != displayed && i != frame->queued && i != frame->rendering) {
            return i;
        }
    }
    return -1;
}

void frameAcquireBuffer(void) {
    FrameLists *frame = activeFrameLists;
    s16 available = frame->available;

    while (available != -1 || frameFreeIndex(frame) == -1) {
    }
    ((FrameLists *)activeFrameLists)->available = frameFreeIndex(activeFrameLists);
}
