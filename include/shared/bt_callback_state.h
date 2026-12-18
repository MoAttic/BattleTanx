#ifndef CALLBACK_STATE_H
#define CALLBACK_STATE_H
#include <ultra64.h>
/* callbackStateClear stores a word at offset 0x18. */
typedef struct CallbackState {
    u8 reserved[0x18];
    s32 state;
} CallbackState;
/* sequenceGetTicks loads a word at offset 0x0C. */
typedef struct CallbackValue {
    u8 reserved[0x0C];
    s32 value;
} CallbackValue;
#endif
