#include <ultra64.h>
#pragma once

extern u8 D_8014E0D0[];

void schedulerSwapBuffer(void *scheduler);
void frameSetBuffer(s32 slot, void *pixels);
void *frameGetBuffer(s32 slot);

