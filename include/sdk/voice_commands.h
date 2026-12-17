#ifndef SDK_VOICE_COMMANDS_H
#define SDK_VOICE_COMMANDS_H

#include <ultra64.h>

struct AudioBusOwner;
struct AudioClock;
struct AudioParameter;
struct FilterState;
struct Heap;

void func_8011D790(struct AudioClock *clock, struct AudioParameter *parameter, u8 value);
void func_8011D830(struct AudioClock *clock, struct AudioParameter *parameter, u8 value);
void func_8011D8C0(struct AudioClock *clock, struct AudioParameter *parameter, f32 value);
void func_8011DA00(struct AudioClock *clock, struct AudioParameter *parameter, s32 value);
void func_8011DB80(struct AudioClock *clock, struct AudioParameter *parameter);
struct FilterState *func_801214C0(struct AudioBusOwner *owner, s16 index, void *config, void *heap);
void func_80119C34(ALSeqPlayer *player, ALBank *bank);
void func_80119F70(struct Heap *heap, void *payload);

#endif
