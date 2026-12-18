#include <ultra64.h>
#include "game/mapped_data.h"

typedef struct Record8007DBC4A {
    u8 reserved00[0xD0];
    u16 valueD0;
} Record8007DBC4A;

typedef struct Record8007DBC4B {
    u8 reserved00[0x8];
    s32 value08;
} Record8007DBC4B;

typedef struct Record8007DBC4C {
    u8 reserved00[0x4];
    u32 value04;
} Record8007DBC4C;

s32 frameListsIsFull(void) {
    Record8007DBC4B *slot;
    Record8007DBC4C *lists;
    s32 full;

    full = 0;
    slot = D_801257C8 + ((((Record8007DBC4A *)D_801257C8)->valueD0 * 0x18) + 0x90);
    lists = D_801257C8 + 0xD8;
    if ((u32) lists->value04 > (u32) (slot->value08 + 0x5C00)) {
        full = 1;
    }
    return full;
}
