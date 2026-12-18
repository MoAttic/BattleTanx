#include "ultra64.h"
#include "game/mapped_calls.h"

void channelsResetAll(void *arg0) {
    s32 var_s0;

    var_s0 = 0;
    if ((s32) (*(u8 *)((u8 *)(arg0) + 0x34)) > 0) {
        do {
            *(s32 *)((*(s32 *)((u8 *)(arg0) + 0x60)) + var_s0 * 16) = 0;
            voiceEntryReset(arg0, var_s0);
            var_s0 += 1;
        } while (var_s0 < (s32) (*(u8 *)((u8 *)(arg0) + 0x34)));
    }
}
