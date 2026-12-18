#ifndef SDK_AUDIO_SETUP_H
#define SDK_AUDIO_SETUP_H

#include <ultra64.h>

struct B;
struct CallbackRecord;
struct Shape_func_8011A134;
struct Shape_func_8011E3F0;
struct func_8011E564_S1_Shared8011E564;

unsigned char voiceLevelClamped(struct Shape_func_8011A134 *a, struct B *b);
void audioCallbackRecordInit(struct Shape_func_8011E3F0 *obj);
void callbackSetupResampler(struct CallbackRecord *obj, s32 heap);
void callbackSetupSource0(struct func_8011E564_S1_Shared8011E564 *obj, s32 (*callback)(void *), s32 heap);

#endif
