#include "sdk/audio_filters.h"

static u32 sequenceReadWord(SequenceCursor *sequence) {
    u32 value;

    value = (u32)*sequence->cursor++ << 24;
    value |= *sequence->cursor++ << 16;
    value |= *sequence->cursor++ << 8;
    value |= *sequence->cursor++;
    return value;
}

static s16 sequenceReadHalfword(SequenceCursor *sequence) {
    s16 value;

    value = *sequence->cursor++ << 8;
    value |= *sequence->cursor++;
    return value;
}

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
    if (sequence->ticksPerQuarter & 0x8000) {
        return;
    }
    sequence->quartersPerTick = 1.0 / (f32)sequence->ticksPerQuarter;
    if (sequenceReadWord(sequence) != 0x4D54726B) {
        return;
    }
    sequenceReadWord(sequence);
    sequence->track = sequence->cursor;
}
