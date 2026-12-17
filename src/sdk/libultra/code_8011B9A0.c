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
void func_8011B9A0(void *seqp, s16 volume) {
    AudioQueueEvent event;

    event.type = 0xA;
    event.payload.volume = volume;
    func_8011B60C((u8 *)seqp + 0x48, &event.type, 0);
}
#else
INCLUDE_ASM("span_1000", func_8011B9A0);
#endif
