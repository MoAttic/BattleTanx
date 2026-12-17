#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

void sequenceSavePosition(SequenceCursor *sequence, SequenceMark *mark) {
    mark->cursor = sequence->cursor;
    mark->status = sequence->status;
    mark->ticks = sequence->ticks;
}
#else
INCLUDE_ASM("span_1000", sequenceSavePosition);
#endif
