#include "sdk/voice_commands.h"
#include <ultra64.h>
#include "game/mapped_calls.h"

void seqPlayerInitChannels(ALSeqPlayer *player, ALBank *bank) {
    ALInstrument *instrument;
    s32 index = 0;

    do {
        instrument = bank->instArray[index++];
    } while (!instrument);
    for (index = 0; index < player->maxChannels; index++) {
        voiceEntryReset(player, index);
        voiceNodeInit(player, instrument, index);
    }
    if (bank->percussion) {
        voiceEntryReset(player, index);
        voiceNodeInit(player, bank->percussion, 9);
    }
}
