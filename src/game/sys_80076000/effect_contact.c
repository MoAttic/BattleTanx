#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "shared/bt_span_1000_code_8008B1F0.h"

void func_80090B1C(u8 *effect, EffectContact *sender, u8 *hit, s32 *result) {
    switch (sender->header.kind) {
    case 34:
        if ((effect[0x1D] & 4) && !hit[0x18]) {
            break;
        }
        /* fall through */
    case 2:
    case 12:
    case 22:
        func_8008B89C(effect);
        *result = 0;
        break;
    case 0:
        func_80099CD8(sender->unit, 0x23);
        effect[0x1C] = 1;
        *(u16 *)(effect + 0x1E) = *(u16 *)(hit + 0xC);
        func_8008B89C(effect);
        *result = 4;
        break;
    case 5:
    case 18:
        func_8008B89C(effect);
        break;
    }
}
