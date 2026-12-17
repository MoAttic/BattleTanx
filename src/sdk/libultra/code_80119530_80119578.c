#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/mapped_data.h"

#include "sdk/audio_filters.h"

u32 sequenceReadVarLen(SequenceCursor *sequence) {
    u32 value = 0;
    u8 byte;

    do {
        byte = *sequence->cursor++;
        value = (value << 7) + (byte & 0x7F);
    } while (byte & 0x80);
    return value;
}
#else
INCLUDE_ASM("span_1000", sequenceReadVarLen);
#endif
#ifdef NON_MATCHING
typedef struct {
    s16 type;
    u32 delta;
    u8 data[6];
} SequenceEvent;

void sequenceReadEvent(SequenceCursor *sequence, SequenceEvent *event) {
    u32 delta = sequenceReadVarLen(sequence);
    u8 status;
    u8 kind;
    int i;

    sequence->ticks += delta;
    status = *sequence->cursor++;
    if (status == 0xFF) {
        kind = *sequence->cursor++;
        if (kind == 0x51 || kind == 0x2F) {
            event->type = kind == 0x51 ? 3 : 4;
            event->delta = delta;
            event->data[0] = status;
            event->data[1] = kind;
            for (i = 2; i < (kind == 0x51 ? 6 : 3); i++) {
                event->data[i] = *sequence->cursor++;
            }
        }
        sequence->status = 0;
        return;
    }

    event->type = 1;
    event->delta = delta;
    if (status & 0x80) {
        sequence->status = status;
        event->data[1] = *sequence->cursor++;
    } else {
        event->data[1] = status;
    }
    event->data[0] = sequence->status;
    kind = event->data[0] & 0xF0;
    event->data[2] = (kind == 0xC0 || kind == 0xD0) ? 0 : *sequence->cursor++;
}
#else
INCLUDE_ASM("span_1000", sequenceReadEvent);
#endif
#ifdef NON_MATCHING
void sequenceMarkAtTick(SequenceCursor *sequence, SequenceMark *mark, u32 target) {
    SequenceEvent event;
    u8 *savedCursor = sequence->cursor;
    s16 savedStatus = sequence->status;
    s32 savedTicks = sequence->ticks;

    if (!target) {
        mark->cursor = sequence->track;
        mark->ticks = mark->nextTicks = 0;
        mark->status = 0;
        return;
    }
    sequence->cursor = sequence->track;
    sequence->ticks = 0;
    sequence->status = 0;
    do {
        mark->cursor = sequence->cursor;
        mark->ticks = sequence->ticks;
        mark->status = sequence->status;
        sequenceReadEvent(sequence, &event);
        if (event.type == 4) {
            mark->cursor = sequence->cursor;
            mark->ticks = sequence->ticks;
            mark->status = sequence->status;
            break;
        }
    } while ((u32)sequence->ticks < target);
    mark->nextTicks = sequence->ticks;
    sequence->cursor = savedCursor;
    sequence->status = savedStatus;
    sequence->ticks = savedTicks;
}
#else
INCLUDE_ASM("span_1000", sequenceMarkAtTick);
#endif
#ifdef NON_MATCHING
u32 sequenceSecondsToTicks(SequenceCursor *sequence, f32 seconds, u32 tempo) {
    return (u32)(seconds * 1000000.0 * sequence->ticksPerQuarter / tempo);
}
#else
INCLUDE_ASM("span_1000", sequenceSecondsToTicks);
#endif

#ifdef NON_MATCHING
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
#ifdef NON_MATCHING
s32 func_80119B50(SequenceCursor *sequence) {
    return sequence->division;
}
#else
INCLUDE_ASM("span_1000", func_80119B50);
#endif
