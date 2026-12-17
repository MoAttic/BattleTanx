#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

#include "game/mapped_data.h"

u32 sequenceReadVarLen(SequenceCursor *sequence);

typedef struct Record8011994CA {
    u8 reserved00[0x18];
    s16 value18;
} Record8011994CA;

f32 func_8011994C(void *arg0, s32 arg1, s32 arg2) {
    Record8011994CA *arg0Record = arg0;
    f32 var_f10;

    var_f10 = (f32) arg2;
    if (arg2 < 0) {
        var_f10 += 4294967296.0f;
    }
    return (f32) ((f64) ((f32) arg1 * var_f10) / ((f64) (f32) arg0Record->value18 * D_80075A38));
}
#else
INCLUDE_ASM("span_1000", func_8011994C);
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
