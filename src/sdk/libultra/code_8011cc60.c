#include "sdk/device_state.h"

u8 *formatAppendBytes(u8 *destination, const u8 *source, u32 size) {
    return byteCopyForward(destination, source, size) + size;
}

s32 func_80122DC0(u8 *(*append)(u8 *, const u8 *, u32), u8 *out, const char *format, void *args);

s32 formatString(char *out, const char *format, ...) {
    s32 length;

    /* The o32 argument area continues after the format pointer. */
    length = func_80122DC0(formatAppendBytes, (u8 *)out, format, &format + 1);
    if (length >= 0) {
        out[length] = 0;
    }
    return length;
}
