#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/frame_lists.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
#include "game/mapped_data.h"
#include "game/video_fade.h"

void videoSetFadeColor(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp0;
    u8 sp1;
    u8 sp2;

    sp0 = arg0;
    sp1 = arg1;
    sp2 = arg2;
    D_801257C4 = sp0;
    D_801257C5 = sp1;
    D_801257C6 = sp2;
}
#else
INCLUDE_ASM("span_1000", videoSetFadeColor);
#endif

#ifdef NON_MATCHING
void videoGetFadeColor(u8 *red, u8 *green, u8 *blue) {
    *red = D_801257C4;
    *green = D_801257C5;
    *blue = D_801257C6;
}
#else
INCLUDE_ASM("span_1000", videoGetFadeColor);
#endif

#ifdef NON_MATCHING
#include "game/cart_boot.h"
#include "shared/bt_span_1000_code_8007C700.h"
#include "shared/bt_span_1000_code_80114520.h"

void func_8007D4E8(void) {
    u16 index;
    u32 size;
    void *slot;
    u8 *frame;
    void *temp_v0;

    frame = (u8 *)&D_auto_801B4AF0;
    bzero(&D_auto_80000400, 0x70800);
    D_auto_801B4BF9 = 1;
    D_801257C8 = &D_auto_801B4AF0;
    func_8007E140(frame);
    index = 0;
loop_1:
    if (index < 2U) {
        temp_v0 = frame + (index * 0x48);
        (*(s32 *)((u8 *)(temp_v0) + 0)) = 1;
        (*(s32 *)((u8 *)(temp_v0) + 4)) = 0;
        (*(s32 **)((u8 *)(temp_v0) + 8)) = &D_8010E160;
        (*(s32 *)((u8 *)(temp_v0) + 0xC)) = (s32) (((u8 *)&D_8010E230) - ((u8 *)&D_8010E160));
        (*(s32 **)((u8 *)(temp_v0) + 0x10)) = &D_8010E230;
        (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0x1000;
        (*(s32 **)((u8 *)(temp_v0) + 0x18)) = &D_auto_801452A0;
        (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = 0x800;
        (*(s32 **)((u8 *)(temp_v0) + 0x20)) = &D_auto_802E17F0;
        (*(s32 *)((u8 *)(temp_v0) + 0x24)) = 0x400;
        (*(s32 **)((u8 *)(temp_v0) + 0x28)) = &D_auto_802E27F0;
        (*(s32 **)((u8 *)(temp_v0) + 0x2C)) = &D_auto_802F27F0;
        (*(s32 **)((u8 *)(temp_v0) + 0x38)) = &D_auto_802E1BF0;
        (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
        slot = frame + ((index * 0x18) + 0x90);
        (*(void **)((u8 *)(slot) + 0x10)) = (void *) ((u8 *)&D_auto_803271F0 + ((u32) index << 9));
        (*(void **)((u8 *)(slot) + 0)) = (void *) ((u8 *)&D_auto_8031AFF0 + ((u32) index << 8));
        (*(void **)((u8 *)(slot) + 4)) = (void *) ((u8 *)&D_auto_8030AFF0 + ((u32) index << 0xF));
        (*(void **)((u8 *)(slot) + 8)) = (void *) ((u8 *)&D_auto_8031B1F0 + (index * 0x6000));
        (*(void **)((u8 *)(slot) + 0xC)) = (void *) ((u8 *)&D_auto_8030A7F0 + ((u32) index << 0xA));
        (*(void **)((u8 *)(slot) + 0x14)) = (void *) ((u8 *)&D_auto_802F27F0 + (index * 0xC000));
        func_80114828((*(void **)((u8 *)(slot) + 0x14)));
        index += 1;
        goto loop_1;
    }
    (*(s32 **)((u8 *)(frame) + 0xCC)) = &D_auto_80000400;
    (*(s32 *)((u8 *)(frame) + 0xC8)) = 0x12C00;
    (*(s16 *)((u8 *)(frame) + 0xC0)) = -1;
    (*(s16 *)((u8 *)(frame) + 0xC2)) = -1;
    (*(s16 *)((u8 *)(frame) + 0xC4)) = -1;
    (*(s16 *)((u8 *)(frame) + 0xC6)) = -1;
    (*(s16 *)((u8 *)(frame) + 0xD0)) = 0;
    (*(s32 *)((u8 *)(frame) + 0xD4)) = 0;
    size = (u32)&D_auto_B00D7360 - (u32)&D_auto_B00D7040;
    D_auto_801257C0 = &D_auto_803C8880;
    cartDmaRead((s32)&D_auto_B00D7040, (s32)D_auto_801257C0, size);
}
#else
INCLUDE_ASM("span_1000", func_8007D4E8);
#endif


#ifdef NON_MATCHING
typedef struct Record8007D850A {
    u8 reserved00[0xD4];
    s32 valueD4;
} Record8007D850A;

typedef struct Record8007D850B {
    u8 reserved00[0xD0];
    u16 valueD0;
} Record8007D850B;

typedef struct Record8007D850C {
    s32 value00;
    s32 value04;
    s32 value08;
    s32 value0C;
    s32 value10;
    s16 value14;
    s16 value16;
    s16 value18;
    s16 value1A;
    s16 value1C;
    s8 value1E;
    s8 value1F;
    s8 value20;
    s8 value21;
    u8 reserved22[0x2];
    s32 value24;
    s32 value28;
    s16 value2C;
} Record8007D850C;

typedef struct Record8007D850D {
    u8 reserved00[0x4];
    s32 value04;
    s32 value08;
    s32 value0C;
    s32 value10;
    s32 value14;
} Record8007D850D;

void func_8007D850(void) {
    void *sp0;
    Record8007D850C *sp4;
    void *sp8;
    Record8007D850D *temp_v1;

    sp0 = D_801257C8;
    sp4 = D_801257C8 + 0xD8;
loop_1:
    if (((Record8007D850A *)D_801257C8)->valueD4 != 0) {
        goto loop_1;
    }
    temp_v1 = sp0 + ((((Record8007D850B *)sp0)->valueD0 * 0x18) + 0x90);
    sp8 = temp_v1;
    sp4->value00 = (s32) temp_v1->value04;
    sp4->value04 = (s32) temp_v1->value08;
    sp4->value08 = (s32) temp_v1->value0C;
    sp4->value0C = (s32) temp_v1->value10;
    sp4->value10 = (s32) (temp_v1->value14 + 0x40);
    sp4->value14 = 0;
    sp4->value16 = 0;
    sp4->value18 = 0;
    sp4->value1A = 0;
    sp4->value1C = 0;
    sp4->value1E = 0xFF;
    sp4->value1F = 0xFF;
    sp4->value20 = 0xFF;
    sp4->value21 = 0xFF;
    sp4->value24 = 0;
    sp4->value28 = 0;
    sp4->value2C = 0;
}
#else
INCLUDE_ASM("span_1000", func_8007D850);
#endif

#ifdef NON_MATCHING
u16 *func_8007D998(void) {
    void *sp10;
    void *sp14;
    void *sp18;
    u16 *framebuffer;
    void *sp20;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;

    frameAcquireBuffer();
    framebuffer = func_8007E150((*(s16 *)((u8 *)(D_801257C8) + 0xC0)));
    temp_v1 = D_801257C8 + (((*(u16 *)((u8 *)(D_801257C8) + 0xD0)) * 0x18) + 0x90);
    sp10 = temp_v1;
    sp14 = D_801257C8 + 0xD8;
    sp18 = (*(void **)((u8 *)(sp10) + 0));
    sp18 = func_8007DC5C(sp10, sp18);
    temp_v1_2 = (*(void **)((u8 *)(sp14) + 0));
    (*(void **)((u8 *)(sp14) + 0)) = (void *) (temp_v1_2 + 8);
    sp20 = temp_v1_2;
    (*(s32 *)((u8 *)(sp20) + 0)) = 0xB8000000;
    (*(s32 *)((u8 *)(sp20) + 4)) = 0;
    temp_v1_3 = (*(void **)((u8 *)(sp14) + 4));
    (*(void **)((u8 *)(sp14) + 4)) = (void *) (temp_v1_3 + 8);
    sp20 = temp_v1_3;
    (*(s32 *)((u8 *)(sp20) + 0)) = 0xB8000000;
    (*(s32 *)((u8 *)(sp20) + 4)) = 0;
    temp_v1_4 = (*(void **)((u8 *)(sp14) + 8));
    (*(void **)((u8 *)(sp14) + 8)) = (void *) (temp_v1_4 + 8);
    sp20 = temp_v1_4;
    (*(s32 *)((u8 *)(sp20) + 0)) = 0xB8000000;
    (*(s32 *)((u8 *)(sp20) + 4)) = 0;
    if ((u32) ((*(s32 *)((u8 *)(temp_v1) + 4)) + 0x8000) < (u32) (*(void **)((u8 *)(sp14) + 0))) {

    }
    if ((u32) ((*(s32 *)((u8 *)(sp10) + 8)) + 0x6000) < (u32) (*(void **)((u8 *)(sp14) + 4))) {

    }
    if ((u32) ((*(s32 *)((u8 *)(sp10) + 0xC)) + 0x400) < (u32) (*(void **)((u8 *)(sp14) + 8))) {

    }
    temp_v0 = sp18;
    sp18 = temp_v0 + 8;
    sp20 = temp_v0;
    (*(s32 *)((u8 *)(temp_v0) + 0)) = 0x06000000;
    (*(s32 *)((u8 *)(temp_v0) + 4)) = (s32) (*(s32 *)((u8 *)(sp10) + 4));
    temp_v0_2 = sp18;
    sp18 = temp_v0_2 + 8;
    sp20 = temp_v0_2;
    (*(s32 *)((u8 *)(temp_v0_2) + 0)) = 0x06000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 4)) = (s32) (*(s32 *)((u8 *)(sp10) + 8));
    temp_v0_3 = sp18;
    sp18 = temp_v0_3 + 8;
    sp20 = temp_v0_3;
    (*(s32 *)((u8 *)(temp_v0_3) + 0)) = 0x06000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 4)) = (s32) (*(s32 *)((u8 *)(sp10) + 0xC));
    sp18 = func_8007E320(sp10, sp18);
    return framebuffer;
}
#else
INCLUDE_ASM("span_1000", func_8007D998);
#endif

#ifdef NON_MATCHING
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

s32 func_8007DBC4(void) {
    void *sp0;
    Record8007DBC4C *sp4;
    s32 sp8;
    Record8007DBC4B *temp_v1;

    sp8 = 0;
    temp_v1 = D_801257C8 + ((((Record8007DBC4A *)D_801257C8)->valueD0 * 0x18) + 0x90);
    sp0 = temp_v1;
    sp4 = D_801257C8 + 0xD8;
    if ((u32) (temp_v1->value08 + 0x5C00) < (u32) sp4->value04) {
        sp8 = 1;
    }
    return sp8;
}
#else
INCLUDE_ASM("span_1000", func_8007DBC4);
#endif

#ifdef NON_MATCHING
extern u8 D_auto_801257C7;
s32 func_80081A30(void);

void *func_8007DC5C(s32 frame, u32 *cmd) {
    u32 color;

    *cmd++ = 0xBC000006;
    *cmd++ = 0;
    *cmd++ = 0xBC000406;
    *cmd++ = (u32)D_auto_801257C0 + 0x80000000;
    *cmd++ = 0xBC000806;
    *cmd++ = frame + 0x80000000;
    *cmd++ = 0xED000000;
    *cmd++ = 0x5003C0;
    *cmd++ = 0xB900031D;
    *cmd++ = 0;
    *cmd++ = 0xFE000000;
    *cmd++ = 0x3DA800;
    *cmd++ = 0xE7000000;
    *cmd++ = 0;
    *cmd++ = 0xBA001402;
    *cmd++ = 0x300000;
    *cmd++ = 0xFF10013F;
    *cmd++ = 0x3DA800;
    *cmd++ = 0xF7000000;
    *cmd++ = 0xFFFCFFFC;
    if (D_auto_801B4BF9) {
        *cmd++ = 0xF64FC3BC;
        *cmd++ = 0;
    }
    *cmd++ = 0xE7000000;
    *cmd++ = 0;
    *cmd++ = 0xFF10013F;
    *cmd++ = (u32)func_8007E150(*(s16 *)((u8 *)D_801257C8 + 0xC0)) + 0x80000000;
    *cmd++ = 0xF7000000;
    color = ((D_801257C4 << 8) & 0xF800) | ((D_801257C5 << 3) & 0x7C0) |
            ((D_801257C6 >> 2) & 0x3E) | 1;
    *cmd++ = (color << 16) | color;
    if (!D_auto_801B4BF8) {
        *cmd++ = 0xF64FC3BC;
        *cmd++ = 0;
        *cmd++ = 0xE7000000;
        *cmd++ = 0;
    }
    if ((u8)func_80081A30() && !D_auto_801B4BF8) {
        *cmd++ = 0xB7000000;
        *cmd++ = 0x10000;
        *cmd++ = 0xF8000000;
        *cmd++ = ((u32)D_801257C4 << 24) | (D_801257C5 << 16) | (D_801257C6 << 8) | D_auto_801257C7;
        *cmd++ = 0xBC000008;
        *cmd++ = 0x64009D00;
    }
    *cmd++ = 0xBA001402;
    *cmd++ = 0;
    *cmd++ = 0x06000000;
    *cmd++ = 0x01000080;
    return cmd;
}
#else
INCLUDE_ASM("span_1000", func_8007DC5C);
#endif
INCLUDE_DATA("span_1000", D_8007E138);
