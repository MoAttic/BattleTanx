#ifndef SDK_SEQUENCE_EVENTS_H
#define SDK_SEQUENCE_EVENTS_H

#include <ultra64.h>

ALVoiceState *func_8011A17C(ALSeqPlayer *, u8, u8);
ALVoiceState *func_8011A1F0(ALSeqPlayer *, u8, u8, u8);
void func_8011B1A0(ALSeqPlayer *, ALVoiceState *);
s16 func_80119D14(ALVoiceState *, ALSeqPlayer *);
void func_80119D9C(ALSeqPlayer *, ALVoice *, s32);
s32 func_80119EC8(ALSeqPlayer *, ALVoice *, s32);
void func_80119FE0(ALSeqPlayer *);

#endif
