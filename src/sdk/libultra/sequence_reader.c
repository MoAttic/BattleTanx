#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"
#include "game/mapped_data.h"
u32 sequenceReadVarLen(SequenceCursor *sequence);
#endif

#ifdef NON_MATCHING
s32 sequencePeekDelta(SequenceCursor *sequence, u32 *delta) {
    u8 *saved = sequence->cursor;

    if (saved >= sequence->start + sequence->length) {
        return 0;
    }
    *delta = sequenceReadVarLen(sequence);
    sequence->cursor = saved;
    return 1;
}
#else
INCLUDE_ASM("span_1000", sequencePeekDelta);
#endif

#ifdef NON_MATCHING
u32 sequenceReadWord(SequenceCursor *sequence) {
    u32 value = (u32)*sequence->cursor++ << 24;

    value |= (u32)*sequence->cursor++ << 16;
    value |= (u32)*sequence->cursor++ << 8;
    return value | *sequence->cursor++;
}
#else
INCLUDE_ASM("span_1000", sequenceReadWord);
#endif

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

s16 sequenceReadHalfword(SequenceCursor *sequence) {
    u16 high = *sequence->cursor++;

    return (high << 8) | *sequence->cursor++;
}
#else
INCLUDE_ASM("span_1000", sequenceReadHalfword);
#endif

#ifdef NON_MATCHING
void sequenceInitMidi(SequenceCursor *sequence, u8 *data, u32 length) {
    sequence->start = data;
    sequence->length = length;
    sequence->status = 0;
    sequence->ticks = 0;
    sequence->cursor = data;
    if (sequenceReadWord(sequence) != 0x4D546864) {
        return;
    }
    sequenceReadWord(sequence);
    if (sequenceReadHalfword(sequence) != 0 || sequenceReadHalfword(sequence) != 1) {
        return;
    }
    sequence->ticksPerQuarter = sequenceReadHalfword(sequence);
    if (sequence->ticksPerQuarter < 0) {
        return;
    }
    sequence->quartersPerTick = 1.0 / sequence->ticksPerQuarter;
    if (sequenceReadWord(sequence) != 0x4D54726B) {
        return;
    }
    sequenceReadWord(sequence);
    sequence->track = sequence->cursor;
}
#else
INCLUDE_ASM("span_1000", sequenceInitMidi);
#endif
