#include "include_asm.h"

#include "shared/bt_span_1000_code_8011c150.h"
#include <ultra64.h>
#include "sdk/libultra.h"
#include "shared/bt_span_1000_code_8011d6d0.h"

void func_8011C1A4(s32 arg0) {
    if (audioSynthDriver != 0) {
        func_8011D6D0(arg0);
        audioSynthDriver = 0;
    }
}

void func_8011C1DC(s32 arg0, s32 arg1) {
    if (audioSynthDriver == 0) {
        audioSynthDriver = arg0;
        func_8011DFE0(arg0, arg1);
    }
}

