#ifndef GAME_CAMERA_TABLES_H
#define GAME_CAMERA_TABLES_H

#include <ultra64.h>

extern f32 D_80071098;
extern f32 D_auto_8007109C;
extern f32 D_auto_800710A0;
extern f32 D_auto_800710A4;
extern f32 D_auto_800710A8;
extern f32 D_auto_800710AC;
extern f32 D_auto_800710B0;
extern s32 D_8007108C;

s32 value80137908Get();
void matrixRotateVectorArray(f32 [4][4], f32 *, f32 *);

#endif
