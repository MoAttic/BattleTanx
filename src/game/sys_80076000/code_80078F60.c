#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80078E30.h"
#include "span_1000/code_80078E30.h"

#include "include_asm.h"

#include "shared/bt_span_1000_code_80078E30.h"
#include <ultra64.h>
#include "span_1000/code_80078E30.h"
#include "game/sys_80076000.h"

/* This entry returns the address without reading the object. */

unsigned char *func_80078F60(void) {
    return &D_8014E0D0;
}

void func_800793D0(Scheduler *scheduler);
void func_80078F70(Scheduler *scheduler) {
    void *message;
    while (1) {
        osRecvMesg(scheduler, &message, 1);
        switch ((s32) message) {
            case 0x29A:
                func_800790EC(scheduler);
                break;
            case 0x29B:
                func_800792C8(scheduler);
                break;
            case 0x29C:
                func_800793D0(scheduler);
                break;
            case 0x29D:
                schedulerRequestGraphics(scheduler);
                break;
            case 0x29E:
                func_800794B4(scheduler);
                break;
        }
    }
}

INCLUDE_DATA("span_1000", D_800710D4);
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8007902C(Unknown8007902C *record)
{
    record->value1E8 = 0;
    record->value1EE = 0;
    record->value1F0 = 0;
    record->value1F2 = 1;
    record->value1F4 = 0;
    record->value1F8 = 0;
    record->value1FC = 0;
    record->value200 = 0;
    record->value204 = 0;
    D_801502E0 = 0;
}
#ifdef NON_MATCHING
void func_80079064(void) {
    typedef struct {
        u8 prefix[496];
        u16 state;
        u16 reserved;
        u16 busy;
        u8 padding[6];
        u32 pending;
        u8 tail[8];
    } Snapshot;
    Snapshot current;

    do {
        current = *(volatile Snapshot *)D_8014E0D0;
    } while (current.busy || current.pending || current.state < 5);
}
#else
INCLUDE_ASM("span_1000", func_80079064);
#endif

#ifdef NON_MATCHING
void func_800790EC(void *state) {
    Scheduler *scheduler = state;
    s32 temp_s1;
    s32 temp_v0_2;
    s32 temp_v1;
    u16 *var_v1;
    u16 temp_v0;
    u16 var_v0;
    u32 var_a0;
    void *temp_v0_3;
    void *temp_v0_4;

    func_800A8E9C();
    temp_v1 = D_801502E0;
    if (temp_v1 != 0) {
        D_801502E0 = temp_v1 + 1;
        if (temp_v1 & 0x10) {
            var_a0 = 0;
            var_v1 = &D_auto_80000400;
            do {
                var_a0 += 1;
                *var_v1 = ((u16) *var_v1 >> 1) & 0x7BDE;
                var_v1++;
            } while (var_a0 <= 0x383FFU);
        }
        if ((D_801502E0 & 0xF) == 0xF) {
            func_800A9010();
        }
    } else {
        temp_v0 = scheduler->value1EE + 1;
        scheduler->value1EE = temp_v0;
        scheduler->value1E8 = (s32) (scheduler->value1E8 + 1);
        if (((u32) (temp_v0 & 0xFFFF) >= (u16) scheduler->value1EC) && (scheduler->value200 == 0)) {
            temp_v0_2 = func_800795B0();
            scheduler->value200 = temp_v0_2;
            if (temp_v0_2 != 0) {
                if (scheduler->flags != 0) {
                    osSpTaskYield();
                    var_v0 = scheduler->flags | 2;
                } else {
                    osWritebackDCacheAll();
                    osSpTaskLoad((OSTask *)scheduler->value200);
                    osSpTaskStartGo((OSTask *)scheduler->value200);
                    var_v0 = 1;
                }
                scheduler->flags = var_v0;
                scheduler->value1EE = 0U;
            }
        }
        scheduler->value1F0 = (u16) (scheduler->value1F0 + 1);
        schedulerSwapBuffer(scheduler);
        temp_v0_3 = frameGetBuffer(1);
        if ((temp_v0_3 != NULL) && (temp_v0_4 = osViGetCurrentFramebuffer(), (temp_v0_4 == temp_v0_3))) {
            frameSetBuffer(0, temp_v0_4);
            temp_s1 = scheduler->pending;
            if (temp_s1 == 1) {
                frameSetBuffer(1, frameGetBuffer(2));
                if (scheduler->flags != 0) {
                    scheduler->task = 0;
                    goto block_23;
                }
                if (scheduler->value1FC != temp_s1) {
                    scheduler->task = 0;
block_23:
                    scheduler->pending = 0;
                    return;
                }
                schedulerStartGraphics(scheduler);
                scheduler->pending = 0;
                return;
            }
            frameSetBuffer(1, NULL);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800790EC);
#endif

#ifdef NON_MATCHING
void func_800792C8(void *state) {
    Scheduler *scheduler = state;
    SchedulerTask *temp_a0;
    u16 temp_v1;

    temp_v1 = scheduler->flags;
    if (temp_v1 & 2) {
        scheduler->flags = (u16) (temp_v1 & 0xFFFD);
        if (osSpTaskYielded((OSTask *)scheduler->task) != 0) {
            scheduler->flags = (u16) (scheduler->flags | 4);
        }
        osWritebackDCacheAll();
        osSpTaskLoad((OSTask *)scheduler->value200);
        osSpTaskStartGo((OSTask *)scheduler->value200);
        scheduler->flags = (u16) (scheduler->flags | 1);
        return;
    }
    if (scheduler->value200 == 0) {
        scheduler->flags = 0U;
        return;
    }
    func_800795E4();
    scheduler->value200 = 0;
    if (scheduler->flags & 4) {
        temp_a0 = scheduler->task;
        if (temp_a0 == 0) {
            scheduler->flags = 0U;
            return;
        }
        osSpTaskLoad((OSTask *)temp_a0);
        osSpTaskStartGo((OSTask *)scheduler->task);
        if (scheduler->flags & 8) {
            scheduler->task = 0;
        }
        scheduler->flags = 1U;
        return;
    }
    if (scheduler->task != 0) {
        scheduler->flags = 0U;
        return;
    }
    if (scheduler->value1FC != 1) {
        scheduler->flags = 0U;
        return;
    }
    schedulerStartGraphics(scheduler);
}
#else
INCLUDE_ASM("span_1000", func_800792C8);
#endif

#include "shared/bt_span_1000_code_80078E30.h"














#include "span_1000/code_80078E30.h"


                      /* extern */
                      /* extern */
                /* extern */





/* extern */

void func_800793D0(Scheduler *scheduler) {
    u16 flags;
    if (frameGetBuffer(1) == 0) {
        frameSetBuffer(1, scheduler->task->value40);
        frameSetBuffer(2, 0);
        if ((scheduler->flags == 0) && (scheduler->value1FC == 1)) {
            schedulerStartGraphics(scheduler);
        } else {
            flags = scheduler->flags;
            if (flags & 4) {
                scheduler->flags = (u16) (flags | 8);
            } else {
                scheduler->task = 0;
            }
        }
    } else {
        scheduler->pending = 1;
    }
    schedulerSwapBuffer(scheduler);
}

#ifdef NON_MATCHING
void schedulerRequestGraphics(void *state) {
    Scheduler *scheduler = state;
    if ((scheduler->task != 0) || (scheduler->flags != 0)) {
        scheduler->value1FC = 1;
        return;
    }
    schedulerStartGraphics(scheduler);
}
#else
INCLUDE_ASM("span_1000", schedulerRequestGraphics);
#endif

#include "game/sys_80076000.h"


void func_800794B4(void) {
    D_801502E0 = 1;
}


void schedulerStartGraphics(void *state) {
    Scheduler *scheduler = state;
    SchedulerTask *temp_v0;

    temp_v0 = (SchedulerTask *)func_8007F040();
    scheduler->task = temp_v0;
    frameSetBuffer(2, (void *)temp_v0->value40);
    frameSetBuffer(3, 0);
    osSpTaskLoad((OSTask *)scheduler->task);
    osSpTaskStartGo((OSTask *)scheduler->task);
    scheduler->value1FC = 0;
    scheduler->flags = 1;
}

#ifdef NON_MATCHING
void schedulerSwapBuffer(void *state) {
    Scheduler *scheduler = state;
    SchedulerTask *temp_v0;

    if ((u16) scheduler->value1F0 >= (u16) scheduler->value1EC) {
        temp_v0 = frameGetBuffer(1);
        if (temp_v0 != NULL) {
            if (scheduler->value1F2 != 0) {
                osViBlack(0);
                scheduler->value1F2 = 0U;
            }
            osViSwapBuffer(temp_v0);
            scheduler->value1F0 = 0U;
        }
    }
}
#else
INCLUDE_ASM("span_1000", schedulerSwapBuffer);
#endif
