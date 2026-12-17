#include "sdk/sequence_events.h"
#include "game/mapped_calls.h"
#include "game/sys_8011C210.h"
#include "shared/bt_span_1000_code_80119530.h"

void func_80119FE0(ALSeqPlayer *player) {
    ALEvent event;
    s32 delta;
    ALSeq *sequence = player->target;

    if (player->state == 1 && sequence) {
        if (sequencePeekDelta(sequence, &delta)) {
            if (player->loopCount && sequenceGetTicks((s32)sequence) + delta >= player->loopEnd->curTicks) {
                sequenceRestorePosition(sequence, player->loopStart);
                if (player->loopCount != -1) {
                    player->loopCount--;
                }
            }
            event.type = 0;
            func_8011B60C((u8 *)&player->evtq, &event.type, player->uspt * delta);
        }
    }
}
