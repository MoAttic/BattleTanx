#include "game/mapped_data.h"
#include "sdk/audio_filters.h"

u32 sequenceSecondsToTicks(SequenceCursor *sequence, f32 seconds, u32 tempo) {
    return (u32)(seconds * D_80075A30 * sequence->ticksPerQuarter / tempo);
}
