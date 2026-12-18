#ifndef SDK_VOICE_COMMANDS_H
#define SDK_VOICE_COMMANDS_H

#include <ultra64.h>

#include "sdk/audio_bus.h"
FilterState *audioBusInitFilter(AudioBusOwner *owner, s16 index, void *config, void *heap);

struct AudioClock;
struct AudioParameter;
struct FilterState;
struct Heap;

void func_8011D790(struct AudioClock *clock, struct AudioParameter *parameter, u8 value);
void func_8011D830(struct AudioClock *clock, struct AudioParameter *parameter, u8 value);
void func_8011D8C0(struct AudioClock *clock, struct AudioParameter *parameter, f32 value);
void func_8011DA00(struct AudioClock *clock, struct AudioParameter *parameter, s32 value);
void func_8011DB80(struct AudioClock *clock, struct AudioParameter *parameter);
void func_80119C34(ALSeqPlayer *player, ALBank *bank);
void func_80119F70(struct Heap *heap, void *payload);

#endif
