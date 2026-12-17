#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_8007963c.h"


void func_80079BF4(s16 arg0) {
    func_8011B9A0(D_80150350, (s32) arg0);
}

#ifdef NON_MATCHING
#include "game/cart_boot.h"
#include "game/mapped_data.h"
#include "sdk/audio_filters.h"

extern s32 D_80125714[];
extern SequenceMark D_auto_80150360, D_auto_80150370;
void sequenceInitMidi(SequenceCursor *, u8 *, u32);
void sequenceMarkAtTick(SequenceCursor *, SequenceMark *, u32);
void func_8011B8B0(s32, s32, s32, s32);
void func_8011B960(s32, s32);
void func_8011B920(s32, s32);
void func_8011B8F0(u8 *);

void func_80079C20(s32 track) {
    s32 start, length;

    if (track == D_80125710) {
        return;
    }
    if (D_80125710 != -1) {
        func_80079D58();
    }
    start = D_80125714[track];
    length = D_80125714[track + 1] - start;
    cartDmaRead(start, (s32)D_auto_80150384, length);
    sequenceInitMidi((SequenceCursor *)D_80150354, D_auto_80150384, length);
    sequenceMarkAtTick((SequenceCursor *)D_80150354, &D_auto_80150360, 0);
    sequenceMarkAtTick((SequenceCursor *)D_80150354, &D_auto_80150370, -1);
    func_8011B8B0(D_80150350, (s32)&D_auto_80150360, (s32)&D_auto_80150370, -1);
    func_8011B960(D_80150350, D_80150354);
    func_8011B920(D_80150350, ((s32 *)D_auto_8015038C)[1]);
    func_8011B8F0((u8 *)D_80150350);
    D_80125710 = track;
}
#else
INCLUDE_ASM("span_1000", func_80079C20);
#endif
