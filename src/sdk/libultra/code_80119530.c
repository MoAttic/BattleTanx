#include "sdk/audio_filters.h"

void sequenceSavePosition(SequenceCursor *sequence, SequenceMark *mark) {
    mark->cursor = sequence->cursor;
    mark->status = sequence->status;
    mark->ticks = sequence->ticks;
}
