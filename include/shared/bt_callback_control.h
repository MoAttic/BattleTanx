#ifndef BATTLETANX_CALLBACK_CONTROL_H
#define BATTLETANX_CALLBACK_CONTROL_H
#include <ultra64.h>
/* Halfword written by callbackControlSetFF at offset 0x20. */
typedef struct CallbackControl { u8 reserved[0x20]; s16 value; } CallbackControl;
/* The direct caller overwrites v0 immediately after this call. */
extern void callbackControlSetFF(s32);
#endif
