#ifndef SDK_DEVICE_STATE_H
#define SDK_DEVICE_STATE_H

#include <ultra64.h>
#include <PR/rcp.h>

typedef struct VideoContext {
    u16 state;
    u16 reserved;
    void *framebuffer;
} VideoContext;

extern VideoContext *D_auto_80146180;
extern VideoContext *D_auto_80146184;
extern OSThread *D_801460F8;
extern u32 D_80145DB0;
extern s32 D_80145DF0;
extern s32 D_auto_80145E00;
extern OSMesgQueue D_803C7528;
extern OSMesgQueue D_803C75C8;
extern OSMesg D_auto_803C7520;
extern OSMesg D_auto_803C75C0;
extern OSThread *D_80146100;
extern OSThread D_auto_801460F0;
extern s32 D_auto_80145DC0;
extern OSMesgQueue *D_auto_80145DC8;

u32 __osDisableInt(void);
void __osRestoreInt(u32 mask);
void __osContGetInitData(u8 *pattern, OSContStatus *status);
s32 __osSpDeviceBusy(void);
s32 __osSiDeviceBusy(void);
void __osEnqueueAndYield(OSThread **queue);
#include "shared/bt_span_1000_code_8011D0D0.h"
u8 *func_8011D3B0(u8 *destination, const u8 *source, u32 size);

#endif
