#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/cart_boot.h"
#endif
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8007963c.h"

#include "include_asm.h"

#include "shared/bt_span_1000_code_8007963c.h"
#include <ultra64.h>








#include "span_1000/code_8007963c.h"



 /* extern */
                  /* extern */



void func_80079EFC(void) {
    Func79EFCArg_Shared80079EFC arg;
    s32 temp_v0;

    arg.unk0 = 0x30;
    arg.unk4 = 0x40;
    arg.unk8 = 0x10;
    arg.tail.values[0] = &D_80150340;
    arg.tail.values[1] = 0;
    arg.tail.values[2] = 0;
    arg.tail.values[3] = 0;
    arg.unk9 = 0;
    temp_v0 = audioHeapAllocate(0, 0, &D_80150340, 1, 0x88);
    D_80150350 = temp_v0;
    func_8011B314(temp_v0, &arg);
    D_80150354 = audioHeapAllocate(0, 0, &D_80150340, 1, 0x1C);
}


void audioInitSoundPlayer(void) {
    struct {
        s32 slots;
        s32 events;
        void *heap;
    } config;

    config.slots = 32;
    config.events = 64;
    config.heap = &D_80150340;
    D_80150380 = audioHeapAllocate(0, 0, &D_80150340, 1, 84);
    soundPlayerInit((void *)D_80150380, &config);
}
#ifdef NON_MATCHING
s32 func_8007A004(void) {
    s32 *var_a0;
    s32 *var_a1;
    s32 var_a2;
    u32 temp_s0;
    u32 temp_s0_2;
    u32 var_t0;
    u32 var_v1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    temp_s0 = &D_auto_B0217EC0 - &D_auto_B0215620;
    temp_v0_2 = audioHeapAllocate(0, 0, &D_80150340, 1, temp_s0);
    D_auto_80150388 = temp_v0_2;
    cartDmaRead(&D_auto_B0215620, temp_v0_2, temp_s0);
    func_80110AB4(D_auto_80150388, &D_auto_B0100000);
    temp_s0_2 = &D_auto_B029A710 - &D_auto_B0298D60;
    D_auto_80150390 = (*(s32 *)((u8 *)((*(void **)((u8 *)(D_auto_80150388) + 4))) + 0xC));
    temp_v0_3 = audioHeapAllocate(0, 0, &D_80150340, 1, temp_s0_2);
    D_auto_8015038C = temp_v0_3;
    cartDmaRead(&D_auto_B0298D60, temp_v0_3, temp_s0_2);
    func_80110AB4(D_auto_8015038C, &D_auto_B0217EC0);
    var_t0 = 0;
    var_a2 = 0;
    var_a1 = &D_auto_80125718 - 4;
    var_a0 = &D_auto_80125718;
    do {
        var_v1 = *var_a0 - *var_a1;
        if (var_v1 < var_t0) {
            var_v1 = var_t0;
        }
        var_t0 = var_v1;
        var_a1 += 1;
        var_a2 += 1;
        var_a0 += 1;
    } while (var_a2 < 0x13);
    temp_v0 = audioHeapAllocate(0, 0, &D_80150340, 1, var_t0);
    D_auto_80150384 = temp_v0;
    return (s32) temp_v0;
}
#else
INCLUDE_ASM("span_1000", func_8007A004);
#endif
#ifdef NON_MATCHING
s32 func_8007A178(void) {
    s32 *var_s2;
    s32 *var_s3;
    s32 temp_v0;
    s32 var_s1;
    u32 var_s0;

    var_s0 = 0;
    var_s3 = &D_8015039C - 4;
    var_s2 = &D_8015039C + 0x10;
    var_s1 = 0;
    D_8015039C = 0;
    D_80150398 = 0;
    do {
        func_8011C180((ListNode *) var_s2, (ListNode *) var_s3);
        var_s3 += 5;
        var_s2 += 5;
        *(&D_801503A8 + var_s1) = audioHeapAllocate(0, 0, &D_80150340, 1, 0xA00);
        var_s0 += 1;
        var_s1 += 0x14;
    } while (var_s0 < 0x4FU);
    temp_v0 = audioHeapAllocate(0, 0, &D_80150340, 1, 0xA00);
    *(&D_801503A8 + (var_s0 * 0x14)) = temp_v0;
    D_80152F80 = 0;
    return temp_v0;
}
#else
INCLUDE_ASM("span_1000", func_8007A178);
#endif

#ifdef NON_MATCHING
int audioAllocateFrames(void) {
    AudioFrameInfo *frame;
    u32 i;

    for (i = 0; i < 2; i++) {
        D_80152EF0[i] = (u64 *)audioHeapAllocate(0, 0, &D_80150340, 1, 0x8000);
    }
    for (i = 0; i < 3; i++) {
        frame = (AudioFrameInfo *)audioHeapAllocate(0, 0, &D_80150340, 1, 0x50);
        D_801B4A48[i] = frame;
        frame->message.type = 2;
        frame->message.frame = frame;
        frame->outputBuffer = (s16 *)audioHeapAllocate(0, 0, &D_80150340, 1, D_auto_80152EF8 * 4);
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", audioAllocateFrames);
#endif

void audioDrainQueues(void) {
    while (osRecvMesg((OSMesgQueue *)&D_801B4A28, NULL, OS_MESG_NOBLOCK) == 0) {
    }
    while (osRecvMesg((OSMesgQueue *)&D_80152F90, NULL, OS_MESG_NOBLOCK) == 0) {
    }
    while (osRecvMesg((OSMesgQueue *)&D_801529D8, NULL, OS_MESG_NOBLOCK) == 0) {
    }
}

#ifdef NON_MATCHING
void audioCreateThread(s32 priority) {
    osCreateMesgQueue((OSMesgQueue *)&D_801B4A28, D_80152A18, 8);
    osCreateMesgQueue((OSMesgQueue *)&D_80152F90, D_801529F0, 8);
    osCreateMesgQueue((OSMesgQueue *)&D_801529D8, D_80152F00, 0x20);
    osCreateThread((OSThread *)&D_80152A38, 4, func_8007A470, NULL, &D_801529D8, priority);
}
#else
INCLUDE_ASM("span_1000", audioCreateThread);
#endif
