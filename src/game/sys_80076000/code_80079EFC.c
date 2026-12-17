#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8007963C.h"

#include "include_asm.h"

#include "shared/bt_span_1000_code_8007963C.h"
#include <ultra64.h>








#include "span_1000/code_8007963C.h"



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
    temp_v0 = func_80112140(0, 0, &D_80150340, 1, 0x88);
    D_80150350 = temp_v0;
    func_8011B314(temp_v0, &arg);
    D_80150354 = func_80112140(0, 0, &D_80150340, 1, 0x1C);
}

INCLUDE_ASM("span_1000", func_80079FA4);
INCLUDE_ASM("span_1000", func_8007A004);
INCLUDE_ASM("span_1000", func_8007A178);

#ifdef NON_MATCHING
int audioAllocateFrames(void) {
    AudioFrameInfo *frame;
    u32 i;

    for (i = 0; i < 2; i++) {
        D_80152EF0[i] = (u64 *)func_80112140(0, 0, &D_80150340, 1, 0x8000);
    }
    for (i = 0; i < 3; i++) {
        frame = (AudioFrameInfo *)func_80112140(0, 0, &D_80150340, 1, 0x50);
        D_801B4A48[i] = frame;
        frame->message.type = 2;
        frame->message.frame = frame;
        frame->outputBuffer = (s16 *)func_80112140(0, 0, &D_80150340, 1, D_auto_80152EF8 * 4);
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
