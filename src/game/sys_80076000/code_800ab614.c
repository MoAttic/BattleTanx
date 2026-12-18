#include "include_asm.h"

#include "game/sys_80076000.h"
void *textureTableLookupStub(u32 table, u16 index) { return 0; }

TextureInfo *textureTableGetInfo(s32 table) { return D_8013227C[table].info; }

INCLUDE_ASM("span_1000", func_800AB634);

typedef struct TextureLink {
    struct TextureLink *prev;
    struct TextureLink *next;
} TextureLink;

void textureLinkInsertAfter(TextureLink *link, TextureLink *item) {
    TextureLink *next = link->next;
    item->next = next;
    if (next) {
        next->prev = item;
    }
    item->prev = link;
    link->next = item;
}
