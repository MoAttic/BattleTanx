#include "sdk/voice_commands.h"
#include <ultra64.h>
#include "game/mapped_calls.h"

void func_80119C34(ALSeqPlayer *player, ALBank *bank) {
    ALInstrument *instrument;
    s32 index = 0;

    do {
        instrument = bank->instArray[index++];
    } while (!instrument);
    for (index = 0; index < player->maxChannels; index++) {
        func_80119BB4(player, index);
        func_80119B60(player, instrument, index);
    }
    if (bank->percussion) {
        func_80119BB4(player, index);
        func_80119B60(player, bank->percussion, 9);
    }
}
