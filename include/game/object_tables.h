#ifndef GAME_OBJECT_TABLES_H
#define GAME_OBJECT_TABLES_H

#include <ultra64.h>

extern f32 D_80071894;
extern s16 D_auto_802D5A30;
extern s32 D_80071864;
extern s32 D_80125A68;
extern s32 D_auto_8012596C;
extern s32 D_auto_801259DC;
extern s32 D_auto_801259DD;
extern s32 D_auto_801259DE;
extern s32 D_auto_80125A6C;
extern s32 D_auto_80125C30;
extern s32 D_auto_B03EA970;
extern u8 D_auto_8013576B;
extern u8 D_auto_80135771;

s16 sceneCopyGroupSet(void *, u8 *, s16);
s32 func_8007D1F8(S *, u8);
s32 value80125854Get(void);
s32 value80125854Set(s32);
s32 func_80086DC0(s32, s32);
s32 func_8008785C(void *, s32);
s32 sceneSwapPlayerTextures(void *, s32, s32);
s32 effectWalkLists();
s32 effectSpawnKind12(s32, s32, s32, u16);
s32 effectSpawnKind09(s32, s32, s32, s16, s32, s32, s32, s32, s32);
s32 matrixSetYRotationScaled(f32 *, f32, f32, u16);
s32 matrixTransformPoint(f32 *, f32 *, s32 *);
s32 effectSpawnKind10(s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_800EF984(f32, f32, s32, u16, s32, s32);
s32 effectSpawnKind21Gate(f32, f32, u8 *, s32, u16, s32, s32, s32, s32);
s32 func_80106D18(s32, s32, s32, s32, s32);
void *effectSpawnKind05Sprite(s32, s32, s32, s16, s32, s32, s32, s32, s32, s32);

#endif
