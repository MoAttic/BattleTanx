#ifndef GAME_MODEL_CALLS_H
#define GAME_MODEL_CALLS_H

#include <ultra64.h>

/* code_8007e140 */
s32 func_8007F2A0(void);
void frameDrawSceneLayers(void);
void frameResetScratchBuffers(void);
int scratchPoolReset(void);
void func_80081AD0(s32 arg0, s32 *arg1);
void sceneQueueBillboardParts(void *arg0, s32 arg1, void *arg2, f32 arg3, f32 arg4, u16 arg5, Gfx *arg6, s32 arg7, s32 arg8, u8 arg9);
s32 pointInsideRadius(s32 base, s32 index, f32 x, f32 z);

#endif
