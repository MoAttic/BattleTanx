#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80076000.h"
#include "shared/bt_span_1000_code_80076068.h"
void func_800768E4(void) {
    s32 saved;
    u32 size;
    saved = cartDisableInterrupts();
    func_80077110();
    cartWriteWord(0xB1FFFFF0, 0);
    cartWriteWord(0xB1FFFFFC, 0);
    size = D_80000318;
    D_80147370 = 1;
    D_80147372 = 0xFF;
    if (size > 0x3FFFFF) {
        if (!(size & 0x1FFFF) & (size <= 0x02000000)) {
            size--;
            D_80125558 = size - 0x80000000;
            D_80125568 = size + 0xA0000000;
        }
    }
    cartRestoreInterrupts(saved);
}

void func_800769B0(void) {
    u32 command;
    s32 keep;
    do {
        keep = 1;
        for (;;) {
            command = cartReadWord((void *)0xB1FFFFF0);
            if (command != 0) {
                break;
            }
            cartDelay(1000);
        }
        if (command == 2) {
            cartWriteWord(0xB1FFFFFC, 0);
            cartDelay(1000);
        } else {
            cartWriteWord(0xB1FFFFFC, 0x101);
            while (cartReadWord((void *)0xB1FFFFF0) == command) {
                cartDelay(500);
            }
            if (cartReadWord((void *)0xB1FFFFF0) == 2) {
                cartWriteWord(0xB1FFFFFC, 0);
            } else {
                switch (command) {
                case 16:
                    break;
                case 17:
                    keep = 0;
                    break;
                case 18:
                    D_80147370 = 0;
                    D_80147372 = 0;
                    D_801471C8 &= ~1;
                    cartWriteStatus(cartReadStatus() & ~1);
                    break;
                case 19:
                    D_80147372 = 0;
                    D_80147370 = 0;
                    break;
                case 20:
                    D_80147372 = 0xFF;
                    break;
                case 21:
                    D_80147372 = 0;
                    break;
                case 22:
                    cartWriteWord(0xB1FE0000, (D_80147372 << 24) | (D_80147370 << 16));
                    break;
                case 23:
                    cartTransferRanges(2);
                    break;
                case 24:
                    cartTransferRanges(1);
                    break;
                case 25:
                    cartCopyCartImage();
                    break;
                }
                cartWriteWord(0xB1FFFFFC, 0);
                while (cartReadWord((void *)0xB1FFFFF0) == 1) {
                    cartDelay(500);
                }
            }
        }
    } while (keep || D_80147372 == 0);
}

INCLUDE_DATA("span_1000", D_80071068);
s32 func_80076BF0(s32 command, s32 first, s32 second, s32 third) {
    cartWriteWord(0xB1FFFFE4U, first);
    cartWriteWord(0xB1FFFFE8U, second);
    cartWriteWord(0xB1FFFFECU, third);
    cartWriteWord(0xB1FFFFE0U, command);
    do {
        cartDelay(1000);
        if (cartReadWord((void *)0xB1FFFFF0) != 0) {
            __asm__ volatile("break 1");
        }
    } while (cartReadWord((void *)0xB1FFFFE0) != 0);
    return cartReadWord((void *)0xB1FFFFDC);
}

#ifdef NON_MATCHING
int func_80076CA8(u8 *arg0) {
    u8 *var_v1;

    var_v1 = arg0 + 1;
    if (*arg0 != 0) {
        do {
            var_v1 += 1;
        } while (*var_v1 != 0);
    }
    return var_v1 - arg0;
}
#else
INCLUDE_ASM("span_1000", func_80076CA8);
#endif
#include "shared/bt_span_1000_code_80076000.h"
#include "game/sys_80076000.h"
int func_80076CC8(void) {
    s32 temp_s0;
    s32 temp_s0_2;

    temp_s0_2 = cartDisableInterrupts();
    temp_s0 = func_80076BF0(0x101, 0, 0, 0);
    cartRestoreInterrupts(temp_s0_2);
    return temp_s0;
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 func_80076D14(u8 *arg0, s32 arg1) {
    s32 temp_s2;
    s32 temp_v0;
    s32 var_s0;

    temp_s2 = cartDisableInterrupts();
    temp_v0 = func_80076CA8(arg0);
    cartWriteBlock(0xB1FF0000, arg0, temp_v0);
    var_s0 = func_80076BF0(0x202, temp_v0, arg1, 0);
    if (var_s0 & 0x8000) {
        var_s0 |= 0xFFFF0000;
    }
    cartRestoreInterrupts(temp_s2);
    return var_s0;
}
s32 func_80076DA4(u8 *arg0, s32 arg1) {
    s32 temp_s2;
    s32 temp_v0;
    s32 var_s0;

    temp_s2 = cartDisableInterrupts();
    temp_v0 = func_80076CA8(arg0);
    cartWriteBlock(0xB1FF0000, arg0, temp_v0);
    var_s0 = func_80076BF0(0x303, temp_v0, arg1, 0);
    if (var_s0 & 0x8000) {
        var_s0 |= 0xFFFF0000;
    }
    cartRestoreInterrupts(temp_s2);
    return var_s0;
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80076000.h"
s32 func_80076E34(s32 arg0) {
    s32 temp_s1;
    s32 var_s0;

    temp_s1 = cartDisableInterrupts();
    var_s0 = func_80076BF0(0x404, arg0, 0, 0);
    if (var_s0 & 0x8000) {
        var_s0 |= 0xFFFF0000;
    }
    cartRestoreInterrupts(temp_s1);
    return var_s0;
}

#ifdef NON_MATCHING
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80076000.h"
s32 func_80076E9C(s32 arg0, u32 arg1, u32 arg2) {
    s32 temp_s4;
    s32 temp_v0;
    s32 var_s2;
    u32 var_a2;
    u32 var_s1;
    u32 var_s3;

    var_s3 = arg1;
    var_s1 = arg2;
    var_s2 = 0;
    temp_s4 = cartDisableInterrupts();
    if (var_s1 != 0) {
loop_2:
        var_a2 = var_s1;
        if (var_s1 > 0x8000U) {
            var_a2 = 0x8000;
        }
        temp_v0 = func_80076BF0(0x505, arg0, (s32) var_a2, 0);
        if (temp_v0 != 0) {
            cartReadBlock(0xB1FF0000U, (u8 *)var_s3, (u32) temp_v0);
            var_s3 += temp_v0;
            var_s1 -= temp_v0;
            var_s2 += temp_v0;
            if (var_s1 != 0) {
                goto loop_2;
            }
        }
    }
    cartRestoreInterrupts(temp_s4);
    return var_s2;
}
#else
INCLUDE_ASM("span_1000", func_80076E9C);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80076000.h"
s32 func_80076F60(s32 port, u32 source, u32 length) {
    s32 total;
    s32 savedStatus;
    u32 request;
    u32 sent;
    savedStatus = cartDisableInterrupts();
    total = 0;
    while (length != 0) {
        request = length;
        if (request > 0x8000) {
            request = 0x8000;
        }
        cartWriteBlock(0xB1FF0000, (u8 *)source, request);
        sent = func_80076BF0(0x606, port, request, 0);
        if (sent == 0) {
            cartRestoreInterrupts(savedStatus);
            return total;
        }
        source += sent;
        length -= sent;
        total += sent;
    }
    cartRestoreInterrupts(savedStatus);
    return total;
}

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80076000.h"
int func_80077028(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;

    temp_s0_2 = cartDisableInterrupts();
    temp_s0 = func_80076BF0(0x707, arg0, arg1, arg2);
    cartRestoreInterrupts(temp_s0_2);
    return temp_s0;
}

