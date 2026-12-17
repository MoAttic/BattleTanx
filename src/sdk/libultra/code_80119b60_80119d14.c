#include "sdk/sequence_events.h"

s16 func_80119D14(ALVoiceState *voice, ALSeqPlayer *player) {
    s32 gain, volume;

    gain = voice->tremelo * voice->velocity * voice->envGain;
    gain >>= 6;
    volume = player->chanState[voice->channel].vol * voice->sound->sampleVolume * player->vol;
    volume >>= 14;
    gain *= volume;
    gain = (u32)gain >> 15;
    return gain;
}
