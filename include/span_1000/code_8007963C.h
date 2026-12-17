#include <ultra64.h>
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_80091A60.h"
#pragma once

extern u16 D_80125774;

extern int D_80150380;
extern void soundPlayerSelectSlot(int, short);
extern void soundPlayerSetPitch(int, float);

s32 audioHeapAllocate();
s32 func_8011B314();
extern s32 D_80150340;
extern s32 D_80150350;
extern s32 D_80150354;

