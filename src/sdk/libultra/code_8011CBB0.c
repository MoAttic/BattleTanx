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
void func_8011CBB0(void *sound, s16 volume) {
    AudioQueueEvent event;

    event.type = 3;
    event.payload.sound.value.volume = volume;
    event.payload.sound.slot = ((*(s32 *)((u8 *)(sound) + 0x3C)) * 0x30) + (*(s32 *)((u8 *)(sound) + 0x40));
    func_8011B60C((u8 *)sound + 0x14, &event.type, 0);
}
#else
INCLUDE_ASM("span_1000", func_8011CBB0);
#endif
