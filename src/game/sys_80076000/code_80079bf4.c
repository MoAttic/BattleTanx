#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_8007963c.h"


void musicSetVolume(s16 arg0) {
    sequenceSetVolume(D_80150350, (s32) arg0);
}

#ifdef NON_MATCHING
#include "game/cart_boot.h"
#include "game/mapped_data.h"
#include "sdk/audio_filters.h"

#include "game/music_data.h"
void audioPostEventType0B(s32, s32, s32, s32);
void audioPostEventType0D(s32, s32);
void audioPostEventType0E(s32, s32);
void audioPostEventType0F(u8 *);

void musicStartTrack(s32 track) {
    s32 start, length;

    if (track == D_80125710) {
        return;
    }
    if (D_80125710 != -1) {
        musicStop();
    }
    start = D_80125714[track];
    length = D_80125714[track + 1] - start;
    cartDmaRead(start, (s32)D_auto_80150384, length);
    sequenceInitMidi((SequenceCursor *)D_80150354, D_auto_80150384, length);
    sequenceMarkAtTick((SequenceCursor *)D_80150354, &D_auto_80150360, 0);
    sequenceMarkAtTick((SequenceCursor *)D_80150354, &D_auto_80150370, -1);
    audioPostEventType0B(D_80150350, (s32)&D_auto_80150360, (s32)&D_auto_80150370, -1);
    audioPostEventType0D(D_80150350, D_80150354);
    audioPostEventType0E(D_80150350, ((s32 *)D_auto_8015038C)[1]);
    audioPostEventType0F((u8 *)D_80150350);
    D_80125710 = track;
}
#else
INCLUDE_ASM("span_1000", musicStartTrack);
#endif
