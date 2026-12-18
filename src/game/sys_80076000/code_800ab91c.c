#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a9fc4.h"
#include <ultra64.h>
#include "span_1000/code_800aa098.h"

struct M;

void videoSetFeaturesGammaOn(void) {
    osViSetSpecialFeatures(0x41);
}

void videoSetFeaturesGammaOff(void) {
    osViSetSpecialFeatures(0x42);
}

/* tableSelectMode -- selects one of five modes, taking the mode's value from a five-entry table as the current value, and returns the mode that was set before. */


s32 tableSelectMode(u32 a) {
    int old = D_803275F0.mode;
    switch (a) {
    case 0: D_803275F0.mode = 0; D_803275F0.cur = D_803275F0.tbl[0]; break;
    case 1: D_803275F0.mode = 1; D_803275F0.cur = D_803275F0.tbl[1]; break;
    case 2: D_803275F0.mode = 2; D_803275F0.cur = D_803275F0.tbl[2]; break;
    case 3: D_803275F0.mode = 3; D_803275F0.cur = D_803275F0.tbl[3]; break;
    case 4: D_803275F0.mode = 4; D_803275F0.cur = D_803275F0.tbl[4]; break;
    }
    return old;
}

INCLUDE_DATA("span_1000", D_80073124);
