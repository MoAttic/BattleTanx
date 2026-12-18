#include "shared/bt_records.h"
#ifndef BT_MENU_RENDER_H
#define BT_MENU_RENDER_H
#include <ultra64.h>
#include "shared/bt_gfx.h"

/* Menu drawing and timer interfaces reconstructed from the callee argument
 * reads. Existing scalar return contracts are retained when this caller
 * ignores their result. The timer returns its 64-bit O32 v0/v1 pair. */
s32 soundStopSlot(s32);
void screenTransitionSetup(s32 previous, s32 next);
s32 func_800AC070(void);
s32 introScreenRun(void);
s32 warningScreenRun(void);
s32 func_800C4AE0(void);
s32 func_800C5848(void);
s32 func_800C7D74(void);
s32 func_800CBDBC(void);
s32 func_800CDFFC(void);
s32 func_800D11B0(void);
s32 func_800D6060(void);
s32 menuRunPlayerSelect(void);
s32 func_800DA9B4(void);
void value801416F0SetFA(void);
void audioForwardCall80079C20(s32);
int gameMusicStop(void);
void musicSetVolume(int);
void func_800AD340(void);
void func_800AD5A0(void);
void func_800AD828(void);
void func_800ADD70(void);
void func_800AE2B8(void);
void func_800AE800(void);
void func_800AEA50(void);
void func_800AEF98(void);
void func_800AF534(void);
void func_800AFB08(void);
void func_800B0210(void);
void func_800B0440(void);
void func_800B098C(void);
void func_800B0D1C(void);
void func_800B1264(void);
s32 stringLength(const u8 *text);
int soundStartWithVolumeB9C34(int, s16);
void func_800F4DFC(Gfx **, int, int, int, int, int, int, int, int);
void tableSelectIndex(s32);
void textSetPosition(int, int);
void textSetColor(int, int, int, int);
void func_80105A50(Gfx **, char *, int, int);
extern void gfxSetTextRenderState(Unknown800AB128 **gfxp);

#endif
