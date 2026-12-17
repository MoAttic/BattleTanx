#include "sdk/audio_filters.h"

#include "game/mapped_data.h"

typedef struct Record8011994CA {
    u8 reserved00[0x18];
    s16 value18;
} Record8011994CA;

f32 func_8011994C(void *arg0, s32 arg1, u32 arg2) {
    Record8011994CA *arg0Record = arg0;
    return (f32)(((f32)arg1 * arg2) / ((f32)arg0Record->value18 * D_80075A38));
}
