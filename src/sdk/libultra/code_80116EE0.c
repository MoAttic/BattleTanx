#include "include_asm.h"

INCLUDE_ASM("span_1000", func_80116EE0);
INCLUDE_ASM("span_1000", func_801175A4);
INCLUDE_ASM("span_1000", func_80117758);
INCLUDE_ASM("span_1000", func_80117940);
#ifdef NON_MATCHING
#include "sdk/controller_io.h"

void pakPackStatusRequest(u8 command) {
    u8 *packet = (u8 *)D_auto_803C6290;
    int i;

    D_803C4DC0 = command;
    for (i = 0; i < 16; i++) {
        D_auto_803C6290[i] = 0;
    }
    D_auto_803C6290[15] = 1;
    for (i = 0; i < D_auto_803C4DC1; i++, packet += 8) {
        packet[0] = 0xFF;
        packet[1] = 1;
        packet[2] = 3;
        packet[3] = command;
        packet[4] = packet[5] = packet[6] = packet[7] = 0xFF;
    }
    *packet = 0xFE;
}
#else
INCLUDE_ASM("span_1000", pakPackStatusRequest);
#endif
#ifdef NON_MATCHING
void pakDecodeStatus(u8 *pattern, OSContStatus *status) {
    u8 *packet = (u8 *)D_auto_803C6290;
    u8 connected = 0;
    int i;

    for (i = 0; i < D_auto_803C4DC1; i++, packet += 8, status++) {
        status->errno = (packet[2] & 0xC0) >> 4;
        if (!status->errno) {
            status->type = (packet[5] << 8) | packet[4];
            status->status = packet[6];
            connected |= 1 << i;
        }
    }
    *pattern = connected;
}
#else
INCLUDE_ASM("span_1000", pakDecodeStatus);
#endif
