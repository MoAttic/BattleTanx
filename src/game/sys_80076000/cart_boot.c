#include "include_asm.h"

INCLUDE_ASM("span_1000", func_80077110);
/* The loop delay slot advances the index even on the last cache line. */
void cartFlushDataCache(void) {
    __asm__ volatile(
        ".set noreorder\n"
        "lui $8, 0x8000\n"
        "addiu $9, $8, 0x1ff0\n"
        "1: cache 1, 0($8)\n"
        "bne $8, $9, 1b\n"
        "addiu $8, $8, 16\n"
        ".set reorder" : : : "$8", "$9", "memory");
}

void cartInvalidateInstructionCache(void) {
    __asm__ volatile(
        ".set noreorder\n"
        "lui $8, 0x8000\n"
        "addiu $9, $8, 0x3fe0\n"
        "1: cache 0, 0($8)\n"
        "bne $8, $9, 1b\n"
        "addiu $8, $8, 32\n"
        ".set reorder" : : : "$8", "$9", "memory");
}

int cartReadStatus(void) {
    int status;

    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    return status;
}

void cartWriteStatus(int status) {
    __asm__ volatile("mtc0 %0, $12" : : "r"(status) : "memory");
}

INCLUDE_ASM("span_1000", func_8007720C);
INCLUDE_ASM("span_1000", func_80077620);
INCLUDE_ASM("span_1000", func_80077924);
#include "shared/bt_span_1000_code_80077930.h"
#include <ultra64.h>

struct InitArgs;




#include "span_1000/code_80077930.h"
#include "game/sys_80076000.h"


/* Wait for PI DMA completion before returning the buffer to the caller. */
void cartDmaRead(s32 arg0, s32 arg1, s32 arg2) {
    InitArgs args;
    s32 temp;

    if (arg2 != 0) {
        bzero(&args, 0x18);
        bzero(&temp, 4);
        osInvalDCache(arg1, arg2);
        osPiStartDma(&args, 0, 0, arg0, arg1, arg2, &D_8014C0B0);
        osRecvMesg(&D_8014C0B0, 0, 1);
    }
}

void bootStartIdleThread(s32 arg0) {
    osInitialize();
    osCreateThread(&D_8014B9F0, 1, bootIdleThread, arg0, &D_801499F0, 0xF);
    osStartThread(&D_8014B9F0);
}

#include "shared/bt_span_1000_code_80077930.h"
#include "span_1000/code_80077930.h"


 /* extern */
 /* extern */
            /* extern */
                   /* extern */


/* Start the PI manager and main thread, then yield to runnable threads. */
void bootIdleThread(s32 arg0) {
    osCreatePiManager(0x96, &D_8014C070, &D_8014BD50, 0xC8);
    osCreateThread(&D_8014BBA0, 2, &func_80077AD0, arg0, &D_8014B9F0, 0xA);
    osStartThread(&D_8014BBA0);
    osSetThreadPri(0, 0);
loop_1:
    goto loop_1;
}

#include "game/mapped_calls.h"

void func_80077AD0(void *arg) {
    osCreateMesgQueue(&D_8014C0B0, D_auto_8014C090, 8);
    func_8007AA70(2);
}

INCLUDE_DATA("span_1000", D_80077B08);
