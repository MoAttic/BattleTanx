#include "sdk/voice_lists.h"
#include "sdk/libultra.h"
#include "sdk/sequence_events.h"

s32 func_80119EC8(ALSeqPlayer *player, ALVoice *voice, s32 delta) {
    ALEventListItem *item, *next;
    s32 deltaTime;
    s32 time = 0;
    u8 release = 1;

    for (item = (ALEventListItem *)player->evtq.allocList.next; item; item = next) {
        next = (ALEventListItem *)item->node.next;
        deltaTime = item->delta;
        time += deltaTime;
        if (item->evt.type == 5 && item->evt.msg.note.voice == voice) {
            if (delta < time) {
                if (next) {
                    next->delta += deltaTime;
                }
                func_8011C150((struct ListNode *)&item->node);
                func_8011C180((struct ListNode *)&item->node, (struct ListNode *)&player->evtq.freeList);
            } else {
                release = 0;
            }
            break;
        }
    }
    return release;
}
