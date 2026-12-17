#ifndef GAME_VIDEO_FADE_H
#define GAME_VIDEO_FADE_H

#include <ultra64.h>

extern u8 D_801257C4;
extern u8 D_801257C5;
extern u8 D_801257C6;

void videoSetFadeColor(s32 red, s32 green, s32 blue);
void videoGetFadeColor(u8 *red, u8 *green, u8 *blue);

#endif
