#ifndef SDK_SERIAL_CALLS_H
#define SDK_SERIAL_CALLS_H

#include <ultra64.h>

/* code_8011c0b0 */
s32 __osSiRawReadIo(u32 address, u32 *value);
s32 __osSiRawWriteIo(u32 address, u32 value);

#endif
