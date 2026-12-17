#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_801106A0.h"
#include <ultra64.h>

/* Canonical first argument is the O32 source-address word. Fast paths use
 * measured byte/halfword/word buffer elements only after alignment checks;
 * these are memory-copy arrays, not views of an unknown object layout. */
void bcopy(const void *source, void *destination, int length)
{
    u32 source_word = (u32)source;
    const s8 *src = source;
    s8 *dst = (s8 *)destination;
    const s8 *end;
    s32 alignment;
    s32 *words;
    s16 *halfwords;
    s8 byte;
    s16 half;
    s32 w0, w1, w2, w3, w4, w5, w6, w7;

    if (length == 0 || source == destination) return;
    if ((u32)destination < source_word ||
        (u32)destination >= source_word + length) {
        if (length < 16 || ((u32)src & 3) != ((u32)dst & 3))
            goto forward_bytes;
        alignment = (u32)src & 3;
        if (alignment != 0) {
            if (alignment == 1) {
                byte = src[0];
                src++;
                half = *(s16 *)src;
                src += 2;
                dst++;
                halfwords = (s16 *)dst;
                dst += 2;
                length -= 3;
                dst[-3] = byte;
                halfwords[0] = half;
            } else if (alignment == 2) {
                half = *(s16 *)src;
                src += 2;
                halfwords = (s16 *)dst;
                dst += 2;
                length -= 2;
                halfwords[0] = half;
            } else {
                byte = src[0];
                src++;
                dst++;
                length--;
                dst[-1] = byte;
            }
        }
        while (length >= 32) {
            words = (s32 *)src;
            w0 = words[0]; w1 = words[1]; w2 = words[2]; w3 = words[3];
            w4 = words[4]; w5 = words[5]; w6 = words[6]; w7 = words[7];
            src += 32;
            dst += 32;
            length -= 32;
            words = (s32 *)dst;
            words[-8] = w0; words[-7] = w1; words[-6] = w2; words[-5] = w3;
            words[-4] = w4; words[-3] = w5; words[-2] = w6; words[-1] = w7;
        }
        while (length >= 16) {
            words = (s32 *)src;
            w0 = words[0]; w1 = words[1]; w2 = words[2]; w3 = words[3];
            src += 16;
            dst += 16;
            length -= 16;
            words = (s32 *)dst;
            words[-4] = w0; words[-3] = w1; words[-2] = w2; words[-1] = w3;
        }
        while (length >= 4) {
            w0 = *(s32 *)src;
            src += 4;
            dst += 4;
            length -= 4;
            words = (s32 *)dst;
            words[-1] = w0;
        }
forward_bytes:
        if (length != 0) {
            end = src + length;
            do {
                byte = src[0];
                src++;
                dst++;
                dst[-1] = byte;
            } while (src != end);
        }
        return;
    }

    src += length;
    dst += length;
    if (length < 16 || ((u32)src & 3) != ((u32)dst & 3))
        goto backward_bytes;
    alignment = (u32)src & 3;
    if (alignment != 0) {
        if (alignment == 3) {
            byte = src[-1];
            src -= 3;
            half = *(s16 *)src;
            dst -= 3;
            length -= 3;
            dst[2] = byte;
            *(s16 *)dst = half;
        } else if (alignment == 2) {
            src -= 2;
            half = *(s16 *)src;
            dst -= 2;
            length -= 2;
            *(s16 *)dst = half;
        } else {
            byte = src[-1];
            src--;
            dst--;
            length--;
            dst[0] = byte;
        }
    }
    while (length >= 32) {
        words = (s32 *)src;
        w0 = words[-1]; w1 = words[-2]; w2 = words[-3]; w3 = words[-4];
        w4 = words[-5]; w5 = words[-6]; w6 = words[-7]; w7 = words[-8];
        src -= 32;
        dst -= 32;
        length -= 32;
        words = (s32 *)dst;
        words[7] = w0; words[6] = w1; words[5] = w2; words[4] = w3;
        words[3] = w4; words[2] = w5; words[1] = w6; words[0] = w7;
    }
    while (length >= 16) {
        words = (s32 *)src;
        w0 = words[-1]; w1 = words[-2]; w2 = words[-3]; w3 = words[-4];
        src -= 16;
        dst -= 16;
        length -= 16;
        words = (s32 *)dst;
        words[3] = w0; words[2] = w1; words[1] = w2; words[0] = w3;
    }
    while (length >= 4) {
        words = (s32 *)src;
        w0 = words[-1];
        src -= 4;
        dst -= 4;
        length -= 4;
        *(s32 *)dst = w0;
    }
backward_bytes:
    if (length != 0) {
        src--;
        dst--;
        end = src - length;
        do {
            byte = src[0];
            src--;
            dst--;
            dst[1] = byte;
        } while (src != end);
    }
}
#else
#endif
#include "shared/bt_span_1000_code_801106A0.h"

              /* size 0x0 */

void func_801109B8(void) {

}

#ifdef NON_MATCHING
void func_801109C0(void *arg0, s32 arg1, s32 unused2, s32 arg3) {
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 var_v0;
    u8 temp_a2;
    void *temp_t8;
    void *temp_t9;
    void *var_v1;

    if ((*(u8 *)((u8 *)(arg0) + 3)) == 0) {
        (*(u8 *)((u8 *)(arg0) + 3)) = 1U;
        var_v0 = 0;
        if ((*(s16 *)((u8 *)(arg0) + 0xE)) > 0) {
            var_v1 = arg0;
            do {
                temp_t9 = (*(void **)((u8 *)(var_v1) + 0x10)) + arg1;
                (*(void **)((u8 *)(var_v1) + 0x10)) = temp_t9;
                if ((*(u8 *)((u8 *)(temp_t9) + 0xE)) == 0) {
                    (*(u8 *)((u8 *)(temp_t9) + 0xE)) = 1U;
                    (*(s32 *)((u8 *)(temp_t9) + 0)) = (s32) ((*(s32 *)((u8 *)(temp_t9) + 0)) + arg1);
                    temp_t8 = (*(void **)((u8 *)(temp_t9) + 8)) + arg1;
                    (*(s32 *)((u8 *)(temp_t9) + 4)) = (s32) ((*(s32 *)((u8 *)(temp_t9) + 4)) + arg1);
                    (*(void **)((u8 *)(temp_t9) + 8)) = temp_t8;
                    if ((*(u8 *)((u8 *)(temp_t8) + 9)) == 0) {
                        temp_a2 = (*(u8 *)((u8 *)(temp_t8) + 8));
                        (*(u8 *)((u8 *)(temp_t8) + 9)) = 1U;
                        (*(s32 *)((u8 *)(temp_t8) + 0)) = (s32) ((*(s32 *)((u8 *)(temp_t8) + 0)) + arg3);
                        if (temp_a2 == 0) {
                            temp_a2_2 = (*(s32 *)((u8 *)(temp_t8) + 0xC));
                            (*(s32 *)((u8 *)(temp_t8) + 0x10)) = (s32) ((*(s32 *)((u8 *)(temp_t8) + 0x10)) + arg1);
                            if (temp_a2_2 != 0) {
                                (*(s32 *)((u8 *)(temp_t8) + 0xC)) = (s32) (temp_a2_2 + arg1);
                            }
                        } else if (temp_a2 == 1) {
                            temp_a2_3 = (*(s32 *)((u8 *)(temp_t8) + 0xC));
                            if (temp_a2_3 != 0) {
                                (*(s32 *)((u8 *)(temp_t8) + 0xC)) = (s32) (temp_a2_3 + arg1);
                            }
                        }
                    }
                }
                var_v0 += 1;
                var_v1 += 4;
            } while (var_v0 < (*(s16 *)((u8 *)(arg0) + 0xE)));
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_801109C0);
#endif
#include "shared/bt_span_1000_code_801106A0.h"

              /* size 0x0 */

void func_80110AAC(void) {

}

#ifdef NON_MATCHING
void func_80110AB4(ALBankFile *file, u8 *table) {
    ALBank *bank;
    ALInstrument *instrument;
    s32 i, j;

    if (file->revision != 0x4231) {
        return;
    }
    for (i = 0; i < file->bankCount; i++) {
        bank = (ALBank *)((u8 *)file + (u32)file->bankArray[i]);
        file->bankArray[i] = bank;
        if (!bank || bank->flags) {
            continue;
        }
        bank->flags = 1;
        if (bank->percussion) {
            bank->percussion = (ALInstrument *)((u8 *)file + (u32)bank->percussion);
            func_801109C0(bank->percussion, (s32)file, 0, (s32)table);
        }
        for (j = 0; j < bank->instCount; j++) {
            instrument = (ALInstrument *)((u8 *)file + (u32)bank->instArray[j]);
            bank->instArray[j] = instrument;
            if (instrument) {
                func_801109C0(instrument, (s32)file, 0, (s32)table);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_80110AB4);
#endif
#ifdef NON_MATCHING
void func_80110BB8(void *arg0, s32 arg1) {
    s32 temp_t7;
    s32 var_v0;
    void *var_v1;

    var_v0 = 0;
    var_v1 = arg0;
    if ((*(s16 *)((u8 *)(arg0) + 2)) > 0) {
        do {
            temp_t7 = (*(s32 *)((u8 *)(var_v1) + 4));
            var_v0 += 1;
            var_v1 += 8;
            (*(s32 *)((u8 *)(var_v1) + -4)) = (s32) (temp_t7 + arg1);
        } while (var_v0 < (*(s16 *)((u8 *)(arg0) + 2)));
    }
}
#else
INCLUDE_ASM("span_1000", func_80110BB8);
#endif
