#include "include_asm.h"

#include "shared/bt_span_1000_code_8011c150.h"
#include <ultra64.h>
#include "sdk/libultra.h"
#include "shared/bt_span_1000_code_8011d6d0.h"

void audioSynthDriverDetach(s32 arg0) {
    if (audioSynthDriver != 0) {
        slotClearD6D0(arg0);
        audioSynthDriver = 0;
    }
}

void audioSynthDriverAttach(s32 arg0, s32 arg1) {
    if (audioSynthDriver == 0) {
        audioSynthDriver = arg0;
        synthDriverInitClient(arg0, arg1);
    }
}

