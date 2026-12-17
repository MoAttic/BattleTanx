#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/sys_8011C210.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
void func_8011B8B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    AudioQueueEvent event;

    event.payload.words[0] = arg1;
    event.payload.words[1] = arg2;
    event.type = 0xB;
    event.payload.words[2] = arg3;
    func_8011B60C((u8 *)arg0 + 0x48, &event.type, 0);
}
#else
INCLUDE_ASM("span_1000", func_8011B8B0);
#endif
