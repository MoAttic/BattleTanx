#include "ultra64.h"
#include "sdk/sequence_find_sound.h"
#include "include_asm.h"

#ifdef NON_MATCHING
ALSound *sequenceFindSound(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel) {
    ALInstrument *instrument = player->chanState[channel].instrument;
    s32 low = 1;
    s32 high = instrument->soundCount;
    s32 mid;
    ALSound *sound;
    ALKeyMap *range;

    while (low <= high) {
        mid = (low + high) / 2;
        sound = instrument->soundArray[mid - 1];
        range = sound->keyMap;
        if (key >= range->keyMin && key <= range->keyMax &&
            velocity >= range->velocityMin && velocity <= range->velocityMax) {
            return sound;
        }
        if (key < range->keyMin || (velocity < range->velocityMin && key <= range->keyMax)) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", sequenceFindSound);
#endif
