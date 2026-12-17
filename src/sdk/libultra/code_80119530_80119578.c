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
