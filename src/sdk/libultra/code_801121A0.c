#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

void func_801121A0(AudioHeap *heap, u8 *memory, s32 size) {
    u32 misalignment = (u32)memory & 15;

    if (misalignment) {
        memory += 16 - misalignment;
    }
    heap->base = memory;
    heap->cursor = memory;
    heap->size = size;
    heap->count = 0;
}
#else
INCLUDE_ASM("span_1000", func_801121A0);
#endif
