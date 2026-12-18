#include "sdk/format_calls.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "sdk/device_state.h"

#include "sdk/format_data.h"

void formatIntegerDigits(void *state, s32 conversion)
{
    u8 digits[24];
    u8 code = conversion;
    u8 *alphabet = code == 'X' ? D_80147024 : D_80147010;
    u64 value = *(u64 *)state;
    u32 radix = code == 'o' ? 8 : (code == 'x' || code == 'X') ? 16 : 10;
    s32 *fields = state;
    s32 precision = fields[9];
    s32 offset = sizeof(digits);
    s32 padding;

    if ((code == 'd' || code == 'i') && (s64)value < 0) {
        value = -value;
    }
    if (value || precision) {
        do {
            digits[--offset] = alphabet[value % radix];
            value /= radix;
        } while (value && offset);
    }
    *(u64 *)state = value;
    fields[5] = sizeof(digits) - offset;
    byteCopyForward((u8 *)fields[2], digits + offset, fields[5]);
    if (fields[5] < precision) {
        fields[4] = precision - fields[5];
    }
    if (precision < 0 && (fields[12] & 0x14) == 0x10) {
        padding = fields[10] - fields[3] - fields[4] - fields[5];
        if (padding > 0) {
            fields[4] += padding;
        }
    }
}
#else
INCLUDE_ASM("span_1000", formatIntegerDigits);
#endif
