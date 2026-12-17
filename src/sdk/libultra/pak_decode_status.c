#include "sdk/controller_io.h"
void pakDecodeStatus(u8 *pattern, OSContStatus *status) {
    u8 *packet;
    StatusPacket reply;
    int i;
    u8 connected = 0;

    packet = (u8 *)D_auto_803C6290;
    for (i = 0; i < D_auto_803C4DC1; i++, packet += sizeof(reply), status++) {
        reply = *(StatusPacket *)packet;
        status->errno = (reply.rx & 0xC0) >> 4;
        if (!status->errno) {
            status->type = (reply.typeHigh << 8) | reply.typeLow;
            status->status = reply.status;
            connected |= 1 << i;
        }
    }
    *pattern = connected;
}
