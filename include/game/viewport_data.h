#ifndef GAME_VIEWPORT_DATA_H
#define GAME_VIEWPORT_DATA_H

#include <ultra64.h>

extern f32 D_80072DA0;
extern f32 D_auto_80072DA4;
extern f32 D_auto_80072DA8;
extern f32 D_auto_80072DAC;
extern f32 D_auto_80072DB0;
extern f32 D_auto_80072DB4;
extern f32 D_auto_80072DB8;
extern f32 D_auto_80072DBC;
extern f32 D_auto_80072DC0;
extern f32 D_auto_80072DC4;
extern f32 D_auto_80072DC8;
extern f32 D_auto_80072DCC;
extern s16 D_80126114;
extern s32 D_801260F8;
extern s32 D_auto_010001E0;
extern u8 D_auto_80126116;
extern u8 D_auto_80135772;

s16 offsetForKind(u16, s32);
s32 queryObjectInit(void *, Vec3f *, s32, s32);
s32 cameraEffectCreate(s32, s32, s32, s32, s32);
s32 sceneGet();
s32 viewObjectIsSelectable(void *, s32);
s32 unitSpawnDeathEffectSlot(s16, s32 *);
s32 slotClear(void *);

#endif
