#include <ultra64.h>

u8 *func_8011D3B0(u8 *destination, const u8 *source, u32 size) {
    u8 *out = destination;
    const u8 *in = source;

    while (size > 0) {
        *out++ = *in++;
        size--;
    }
    return destination;
}
