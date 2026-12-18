#ifndef SHARED_BT_SPAN_1000_CODE_8011DC00_H
#define SHARED_BT_SPAN_1000_CODE_8011DC00_H
extern void noopStub8011DC00(void);




extern void noopStub8011DD40(void);


#include "sdk/audio_filters.h"
s32 audioAuxAddSource(AudioBufferList *list, s32 parameter, void *buffer);
Acmd *audioAuxPull(AudioBufferList *list, s32 offset, s32 samples, s32 time, Acmd *commands);



#endif
