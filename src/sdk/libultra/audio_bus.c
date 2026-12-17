#include "sdk/audio_bus.h"
#include "sdk/voice_commands.h"
#include "sdk/filter_taps.h"

FilterState *func_801214C0(AudioBusOwner *owner, s16 index, void *config, void *heap) {
    func_8011E750(&owner->buses[index].filter, config, heap);
    func_801210A4(&owner->buses[index].filter, 1, &owner->buses[index]);
    func_80120360(owner->list, 2, &owner->buses[index].filter);
    return &owner->buses[index].filter;
}
