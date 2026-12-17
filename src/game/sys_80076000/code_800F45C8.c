#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800F29F0.h"
void func_800F45C8(void)
{
    u8 first;
    first = func_800F38F4() % (u32)D_80141050;
    D_8035BC72 = 0;
    D_8035BC70 = first;
    D_8035BC71 = (u32)(first + 1) % (u32)D_80141050;
    D_8035BC74 = func_800F38F4();
    D_8035BC75 = func_800F38F4();
    D_8035BC76 = 0;
    D_8035BC78 = 0x80;
    D_8035BC68 = D_80074F78;
    D_8035BC6C = D_80074F78;
    func_80114970(&D_8035BC80, &D_8035BCC4, 37.0f, 4.0f / 3.0f, D_80074F7C, D_80074F80, D_80074F84);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800F46C8(Unknown800F46C8 *extents, Vec3f *center, Vec3f *corners) {
    f32 cosine = func_800F3B40(0);
    f32 offsetZ = extents->value28 * -func_800F3AE0(0);
    f32 halfHeight = extents->value2C;
    f32 offsetX = extents->value28 * cosine;

    corners[0].z = corners[3].z = center->z + offsetZ;
    corners[0].x = corners[3].x = center->x + offsetX;
    corners[1].z = corners[2].z = center->z - offsetZ;
    corners[1].x = corners[2].x = center->x - offsetX;
    corners[0].y = corners[1].y = center->y - halfHeight;
    corners[2].y = corners[3].y = center->y + halfHeight;
}
INCLUDE_ASM("span_1000", func_800F4794);

#ifdef NON_MATCHING
typedef struct Record800F4DFCA {
    s32 value00;
    s32 value04;
    s32 value08;
} Record800F4DFCA;

typedef struct Record800F4DFCB {
    u8 reserved00[0x4];
    s32 value04;
    s32 value08;
} Record800F4DFCB;

typedef struct Record800F4DFCC {
    u8 reserved00[0x4];
    s32 value04;
} Record800F4DFCC;

void func_800F4DFC(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    void *temp_t1;
    void *temp_t1_2;
    void *temp_t1_3;
    void *temp_t1_4;
    void *temp_t1_5;
    void *temp_t1_6;
    void *temp_t1_7;

    temp_t1 = *arg0;
    temp_t1_2 = temp_t1 + 8;
    temp_t1_3 = temp_t1_2 + 8;
    temp_t1_4 = temp_t1_3 + 8;
    temp_t1_5 = temp_t1_4 + 8;
    temp_t1_6 = temp_t1_5 + 8;
    temp_t1_7 = temp_t1_6 + 8;
    ((Record800F4DFCA *)temp_t1)->value00 = 0xE7000000;
    ((Record800F4DFCA *)temp_t1)->value04 = 0;
    ((Record800F4DFCA *)temp_t1)->value08 = 0xFCFFFFFF;
    ((Record800F4DFCB *)temp_t1_2)->value04 = 0xFFFDF6FB;
    ((Record800F4DFCB *)temp_t1_2)->value08 = 0xB900031D;
    ((Record800F4DFCB *)temp_t1_3)->value04 = 0x504240;
    ((Record800F4DFCB *)temp_t1_3)->value08 = 0xFA000101;
    ((Record800F4DFCB *)temp_t1_4)->value04 = (s32) ((arg5 << 0x18) | ((arg6 & 0xFF) << 0x10) | ((arg7 & 0xFF) << 8) | (arg8 & 0xFF));
    ((Record800F4DFCB *)temp_t1_4)->value08 = (s32) (((((arg1 + arg3) * 4) & 0xFFF) << 0xC) | ((((arg2 + arg4) * 4) & 0xFFF) | 0xE4000000));
    ((Record800F4DFCB *)temp_t1_5)->value04 = (s32) ((((arg1 * 4) & 0xFFF) << 0xC) | ((arg2 * 4) & 0xFFF));
    ((Record800F4DFCB *)temp_t1_5)->value08 = 0xB4000000;
    ((Record800F4DFCB *)temp_t1_6)->value04 = 0;
    ((Record800F4DFCB *)temp_t1_6)->value08 = 0xB3000000;
    ((Record800F4DFCC *)temp_t1_7)->value04 = 0x04000400;
    *arg0 = temp_t1_7 + 8;
}
#else
INCLUDE_ASM("span_1000", func_800F4DFC);
#endif

#ifdef NON_MATCHING
#include "game/frame_state.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800F45C8.h"


s32 func_800F4F60(u32 sourceSize, u8 *source, u32 destinationSize, u8 *destination) {
    s32 i, symbol, offset, length;
    s32 cursor;
    u32 written;
    u8 value;

    D_auto_8035CD1C = 0;
    D_auto_8035CD20 = 0x20000;
    D_8035CD24 = 0;
    D_80362104 = 0;
    D_80362108 = 0;
    D_auto_803620F4 = sourceSize;
    D_803620FC = source;
    D_auto_803620F8 = destinationSize;
    D_auto_80362100 = destination;
    D_auto_8035BCD0 = ((u32)source[0] << 24) | ((u32)source[1] << 16) |
                     ((u32)source[2] << 8) | source[3];
    D_803620FC += 4;
    if (D_auto_8035BCD0 == 0 || destinationSize < D_auto_8035BCD0) {
        return -1;
    }
    func_800F5128();
    func_800F5178();
    for (i = 4096 - 60 - 1; i >= 0; i--) {
        D_auto_8035BCE0[i] = ' ';
    }
    cursor = 4096 - 60;
    written = 0;
    while (written < D_auto_8035BCD0) {
        symbol = func_800F53B8();
        if (symbol < 256) {
            *D_auto_80362100++ = symbol;
            D_auto_8035BCE0[cursor] = symbol;
            cursor = (cursor + 1) & 0xFFF;
            written++;
        } else {
            offset = (cursor - func_800F5610() - 1) & 0xFFF;
            length = symbol - 253;
            for (i = 0; i < length; i++) {
                value = D_auto_8035BCE0[(offset + i) & 0xFFF];
                *D_auto_80362100++ = value;
                D_auto_8035BCE0[cursor] = value;
                cursor = (cursor + 1) & 0xFFF;
                written++;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_800F4F60);
#endif
