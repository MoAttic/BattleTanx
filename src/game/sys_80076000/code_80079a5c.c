#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/sys_8011c210.h"
#include "span_1000/code_8007963c.h"

#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007963c.h"
#include <ultra64.h>
#include "span_1000/code_8007963c.h"
#include "span_1000/code_80077930.h"
/* soundSetPitch -- unless the handle is -1, sets it and then the float value on the object D_80150380 holds. */

void soundSetPitch(int a, float b) {
    if (a != -1) {
        soundPlayerSelectSlot(D_80150380, a);
        soundPlayerSetPitch(D_80150380, b);
    }
}

s32 soundPlaySlotWithVolume(s32 arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = -1;
    if (arg0 != -1) {
        soundPlayerSelectSlot(D_80150380, (s16) arg0);
        var_v0 = soundPostPan(D_80150380, arg1 & 0xFF);
    }
    return var_v0;
}

void gameAudioInit(s32 input) {
    D_80125768 = 0;
    D_8012576C = 0;
    D_80125770 = 0;
    audioInitDriver(input);
    audioLoadBanksAndSequenceBuffer();
    audioInitBlockPool();
    audioAllocateFrames();
    audioDrainQueues();
    audioInitSynthDriver();
    audioInitSoundPlayer();
    osStartThread(&D_80152A38);
}


void audioResetEventAndKick(void) {
    D_80125710 = -1;
    audioPostEventType11(D_80150350);
}
