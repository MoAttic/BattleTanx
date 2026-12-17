#include "sdk/audio_filters.h"
#include "game/mapped_data.h"

typedef struct {
    s16 type;
    u32 delta;
    u8 data[6];
} SequenceEvent;

static u32 sequenceReadVarLen(SequenceCursor *sequence) {
    u32 byte = *sequence->cursor++;
    u32 value = byte;

    if (byte & 0x80) {
        value = byte & 0x7F;
        do {
            byte = *sequence->cursor++;
            value = (value << 7) + (byte & 0x7F);
        } while (byte & 0x80);
    }
    return value;
}

s32 sequencePeekDelta(SequenceCursor *sequence, u32 *delta) {
    u8 *saved;
    if (sequence->cursor >= sequence->start + sequence->length) {
        return 0;
    }
    saved = sequence->cursor;
    *delta = sequenceReadVarLen(sequence);
    sequence->cursor = saved;
    return 1;
}

f32 func_8011994C(SequenceCursor *sequence, s32 ticks, u32 tempo) {
    return (f32)(((f32)ticks * tempo) / ((f32)sequence->ticksPerQuarter * D_80075A38));
}

u32 sequenceSecondsToTicks(SequenceCursor *sequence, f32 seconds, u32 tempo) {
    return (u32)(seconds * D_80075A30 * sequence->ticksPerQuarter / tempo);
}

/* IDO inlines this reader and leaves an empty entry in the text section. */
static u8 func_80119570(SequenceCursor *sequence) {
    return *sequence->cursor++;
}

void sequenceReadEvent(SequenceCursor *sequence, SequenceEvent *event) {
    u32 delta = sequenceReadVarLen(sequence);
    u8 status;
    u8 kind;

    sequence->ticks += delta;
    status = func_80119570(sequence);
    if (status == 0xFF) {
        kind = func_80119570(sequence);
        if (kind == 0x51) {
            event->type = 3;
            event->delta = delta;
            event->data[0] = status;
            event->data[1] = kind;
            event->data[2] = func_80119570(sequence);
            event->data[3] = func_80119570(sequence);
            event->data[4] = func_80119570(sequence);
            event->data[5] = func_80119570(sequence);
        } else if (kind == 0x2F) {
            event->type = 4;
            event->delta = delta;
            event->data[0] = status;
            event->data[1] = kind;
            event->data[2] = func_80119570(sequence);
        }
        sequence->status = 0;
    } else {
        event->type = 1;
        event->delta = delta;
        if (status & 0x80) {
            event->data[0] = status;
            event->data[1] = func_80119570(sequence);
            sequence->status = status;
        } else {
            event->data[0] = sequence->status;
            event->data[1] = status;
        }

        if ((event->data[0] & 0xF0) != 0xC0 && (event->data[0] & 0xF0) != 0xD0) {
            event->data[2] = func_80119570(sequence);
        } else {
            event->data[2] = 0;
        }
    }
}

void sequenceMarkAtTick(SequenceCursor *sequence, SequenceMark *mark, u32 target) {
    SequenceEvent event;
    u8 *savedCursor, *cursor;
    s32 savedTicks, ticks;
    s16 savedStatus, status;

    if (!target) {
        mark->cursor = sequence->track;
        mark->status = 0;
        mark->ticks = 0;
        mark->nextTicks = 0;
        return;
    }
    savedCursor = sequence->cursor;
    savedStatus = sequence->status;
    savedTicks = sequence->ticks;
    sequence->cursor = sequence->track;
    sequence->status = 0;
    sequence->ticks = 0;
    do {
        cursor = sequence->cursor;
        status = sequence->status;
        ticks = sequence->ticks;
        sequenceReadEvent(sequence, &event);
        if (event.type == 4) {
            cursor = sequence->cursor;
            status = sequence->status;
            ticks = sequence->ticks;
            break;
        }
    } while ((u32)sequence->ticks < target);
    mark->cursor = cursor;
    mark->status = status;
    mark->ticks = ticks;
    mark->nextTicks = sequence->ticks;
    sequence->cursor = savedCursor;
    sequence->status = savedStatus;
    sequence->ticks = savedTicks;
}
