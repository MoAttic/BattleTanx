#ifndef GAME_EFFECT_TABLES_H
#define GAME_EFFECT_TABLES_H

#include <ultra64.h>

extern f32 D_80072C94;
extern f32 D_auto_80072C98;
extern f32 D_auto_80072C9C;
extern f32 D_auto_80072CA0;
extern f32 D_auto_80072CA4;
extern f32 D_auto_80072CA8;
extern f32 D_auto_80072CAC;
extern f32 D_auto_80072CB0;
extern f32 D_auto_80072CB4;
extern f32 D_auto_80072CB8;
extern f32 D_auto_80072CBC;
extern f32 D_auto_80072CC0;
extern f32 D_auto_80072CC4;
extern f32 D_auto_80072CC8;
extern s32 D_80125FD8;
extern s32 D_80126080;
extern s32 D_801B4AA8;
extern s32 D_auto_80072C24;
extern s32 D_auto_80125FC0;
extern s32 D_auto_80125FC8;
extern s32 D_auto_80125FD0;
extern s32 D_auto_80125FD4;
extern s32 D_auto_80126028;
extern s32 D_auto_80126048;
extern s32 D_auto_80126058;
extern s32 D_auto_80126068;

s32 effectSpawnRay(AreaBox *, s16 *, f32, u16, void *, s32);
s32 refCountGet(u8);
s32 objectSetLinkIfEmpty(void *, void *);

#endif
