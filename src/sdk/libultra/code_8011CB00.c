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
void soundPlayerSetPitch(void *arg0, f32 arg1) {
    AudioQueueEvent event;

    event.type = 4;
    event.payload.sound.slot = ((*(s32 *)((u8 *)(arg0) + 0x3C)) * 0x30) + (*(s32 *)((u8 *)(arg0) + 0x40));
    event.payload.sound.value.pitch = arg1;
    func_8011B60C((u8 *)arg0 + 0x14, &event.type, 0);
}
#else
INCLUDE_ASM("span_1000", soundPlayerSetPitch);
#endif
