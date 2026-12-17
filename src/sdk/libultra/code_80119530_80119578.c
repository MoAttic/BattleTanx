#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

u32 func_80119578(SequenceCursor *sequence) {
    u32 value = 0;
    u8 byte;

    do {
        byte = *sequence->cursor++;
        value = (value << 7) + (byte & 0x7F);
    } while (byte & 0x80);
    return value;
}
#else
INCLUDE_ASM("span_1000", func_80119578);
#endif
INCLUDE_ASM("span_1000", func_801195C4);
INCLUDE_ASM("span_1000", func_80119748);
INCLUDE_ASM("span_1000", func_80119868);
INCLUDE_ASM("span_1000", func_8011994C);
INCLUDE_ASM("span_1000", func_801199A0);
#ifdef NON_MATCHING
u32 func_801199F8(SequenceCursor *sequence) {
    u32 value = (u32)*sequence->cursor++ << 24;

    value |= (u32)*sequence->cursor++ << 16;
    value |= (u32)*sequence->cursor++ << 8;
    return value | *sequence->cursor++;
}
#else
INCLUDE_ASM("span_1000", func_801199F8);
#endif
#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

s16 func_80119A48(SequenceCursor *sequence) {
    u16 high = *sequence->cursor++;

    return (high << 8) | *sequence->cursor++;
}
#else
INCLUDE_ASM("span_1000", func_80119A48);
#endif
INCLUDE_ASM("span_1000", func_80119A78);
#ifdef NON_MATCHING
s32 func_80119B50(SequenceCursor *sequence) {
    return sequence->division;
}
#else
INCLUDE_ASM("span_1000", func_80119B50);
#endif
