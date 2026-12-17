#ifndef GAME_VIDEO_FADE_H
#define GAME_VIDEO_FADE_H

#include <ultra64.h>

extern u8 D_801257C4;
extern u8 D_801257C5;
extern u8 D_801257C6;
extern u8 D_auto_801257C7;

void videoSetFadeColor(u8 red, u8 green, u8 blue);
void videoGetFadeColor(u8 *red, u8 *green, u8 *blue);

#endif
