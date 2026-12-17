#ifndef GAME_MENU_CALLBACKS_H
#define GAME_MENU_CALLBACKS_H

#include <ultra64.h>
#include "span_1000/code_800AA098.h"

typedef void (*MenuCallback)();
extern MenuCallback D_auto_80327620[21], D_auto_80327678[21];
extern u8 *D_auto_801B4AA4, *D_auto_80327618, *D_auto_8032761C;
extern s32 D_auto_80327610, D_auto_80327674, D_auto_803276CC;
extern u8 D_auto_B02E2CD0;

s32 cartDmaRead(u8 *, u8 *, u32);
void func_800C5B90(void);
void func_800C5C60(f32);
void func_800CAA04(s32);
void func_800CC470(void);
void func_800CC4E4(s32);
void func_800CE4B0(void);
void func_800CE554(void);
void func_800D44CC(void);
void func_800D455C(s32);
void func_800D9080(void);
void func_800D9134(f32);

#endif
