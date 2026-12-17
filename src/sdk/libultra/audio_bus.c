#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

typedef struct AudioBus {
    u8 reserved00[0x20];
    FilterState filter;
    u8 reserved38[0x14];
} AudioBus;

typedef struct AudioBusOwner {
    u8 reserved00[0x30];
    AudioBufferList *list;
    AudioBus *buses;
} AudioBusOwner;

FilterState *func_801214C0(AudioBusOwner *owner, s16 index, void *config, void *heap) {
    func_8011E750(&owner->buses[index].filter, config, heap);
    func_801210A4(&owner->buses[index].filter, 1, &owner->buses[index]);
    func_80120360(owner->list, 2, &owner->buses[index].filter);
    return &owner->buses[index].filter;
}
#else
INCLUDE_ASM("span_1000", func_801214C0);
#endif
