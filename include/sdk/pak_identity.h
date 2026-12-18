#ifndef SDK_PAK_IDENTITY_H
#define SDK_PAK_IDENTITY_H

#include <ultra64.h>

struct Header;

int pakRepairId(OSPfs *ctx, struct Header *src, struct Header *dst);
int pakRestoreId(OSPfs *obj, struct Header *target);

#endif
