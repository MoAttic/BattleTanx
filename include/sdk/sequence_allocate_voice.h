#ifndef SDK_SEQUENCE_ALLOCATE_VOICE_H
#define SDK_SEQUENCE_ALLOCATE_VOICE_H

#include <ultra64.h>

AlVoiceState *sequenceAllocateVoice(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel);

#endif
