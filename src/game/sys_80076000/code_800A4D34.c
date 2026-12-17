#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800A27D0.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800A4D34(Unknown800A4D34 *entity, s32 value) { entity->valueF0 = 0; cameraSetAnchor(entity->value48, value); }

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_camera.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8007A470.h"

typedef struct Record800A4D58A {
    u8 reserved00[0x44];
    u16 value44;
    u8 reserved46[0xA6];
    void *valueEC;
} Record800A4D58A;

typedef struct Record800A4D58B {
    u8 reserved00[0x8];
    s32 value08;
    void *value0C;
} Record800A4D58B;

typedef struct Record800A4D58C {
    u8 reserved00[0x18];
    s32 value18;
} Record800A4D58C;

void func_800A4D58(void *arg0) {
    Record800A4D58A *arg0Record = arg0;
    s32 *var_v1;
    s32 temp_v1;
    s32 var_v0;
    Record800A4D58C *temp_s0;
    void *temp_s0_2;
    Record800A4D58B *temp_v0;

    temp_v0 = arg0Record->valueEC;
    temp_v1 = temp_v0->value08;
    switch (temp_v1) {
    case 0:
        temp_s0 = temp_v0->value0C;
        if (arg0Record->value44 == 1) {
            var_v1 = &D_80126140;
            var_v0 = func_8007AAA0() < 3;
        } else {
            var_v1 = &D_80126128;
            var_v0 = func_8007AAA0() < 3;
        }
        if (var_v0 == 0) {
            var_v1 += 3;
        }
        temp_s0_2 = arg0 + 0x48;
        func_80078654(temp_s0_2, *((temp_s0->value18 * 4) + var_v1));
        cameraSetAnchorMode(temp_s0_2, 2);
        func_800786B0(arg0 + 0x48, &D_auto_801256D8);
        return;
    case 7:
        func_80078654(arg0 + 0x48, &D_801256C0);
        return;
    }
}
#else
INCLUDE_ASM("span_1000", func_800A4D58);
#endif

INCLUDE_ASM("span_1000", func_800A4E40);

#ifdef NON_MATCHING
typedef struct Record800A4F44A {
    u8 reserved00[0x44];
    u16 value44;
    u8 reserved46[0xA6];
    void *valueEC;
    u8 valueF0;
} Record800A4F44A;

typedef struct Record800A4F44B {
    u8 reserved00[0x8];
    s32 value08;
    void *value0C;
} Record800A4F44B;

typedef struct Record800A4F44C {
    u8 reserved00[0x18];
    s32 value18;
} Record800A4F44C;

void func_800A4F44(void *arg0) {
    Record800A4F44A *arg0Record = arg0;
    s32 *var_v1;
    s32 temp_v1;
    s32 var_v0;
    void *temp_s1;
    Record800A4F44C *temp_s2;
    Record800A4F44B *temp_v0;

    temp_s1 = arg0 + 0x48;
    if (arg0Record->valueF0 == 0) {
        arg0Record->valueF0 = 1U;
        cameraSetAnchor(temp_s1, arg0Record->valueEC);
        temp_v0 = arg0Record->valueEC;
        temp_v1 = temp_v0->value08;
        switch (temp_v1) {
        case 0:
            temp_s2 = temp_v0->value0C;
            if (arg0Record->value44 == 1) {
                var_v1 = &D_80126140;
                var_v0 = func_8007AAA0() < 3;
            } else {
                var_v1 = &D_80126128;
                var_v0 = func_8007AAA0() < 3;
            }
            if (var_v0 == 0) {
                var_v1 += 3;
            }
            func_80078654(temp_s1, *((temp_s2->value18 * 4) + var_v1));
            cameraSetAnchorMode(temp_s1, 2);
            func_800786B0(arg0 + 0x48, &D_auto_801256D8);
            return;
        case 7:
            func_80078654(temp_s1, &D_801256C0);
            break;
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800A4F44);
#endif

INCLUDE_ASM("span_1000", func_800A5050);
INCLUDE_ASM("span_1000", func_800A51E8);
#include "shared/bt_span_1000_code_8010BFDC.h"
#include "shared/bt_player.h"

void func_800A52AC(PlayerRecord *owner, char *text0, char *text1, f32 seconds) {
    if (owner->isAi == 0) {
        owner->messageExpireTick = D_801B4AA8 + (s32)(seconds * D_80072DEC);
        owner->messageColor = 0x27;
        func_8011CC84(owner->messageLine0, D_80072DE8, text0);
        func_8011CC84(owner->messageLine1, D_80072DE8, text1);
    }
}
INCLUDE_ASM("span_1000", func_800A5348);
INCLUDE_ASM("span_1000", func_800A5784);
#include "shared/bt_span_1000_code_800A5050.h"








#include "span_1000/code_800A51E8.h"
/* Adds to the counter at offset 0x210 and, when its 50000-unit quotient increases and the mode check succeeds, calls func_800A5DD8 with the new quotient scaled by 50000. */





void func_800A59E8(FuncA59E8State_Shared800A59E8 *arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v1;
    s32 temp_t0;

    temp_v1 = arg0->unk210;
    temp_s1 = temp_v1 + arg1;
    temp_s0 = temp_s1 / 50000;
    temp_t0 = arg0->unk210 / 50000;
    if (temp_t0 >= temp_s0) {
        arg0->unk210 = temp_s1;
        return;
    }
    if (func_8007C700() != 0) {
        func_800A5DD8(arg0, temp_s0 * 0xC350);
    }
    arg0->unk210 = temp_s1;
}

void func_800A5AA4(u16 id, s32 amount)
{
    Unknown800A5AA4 *entity;
    s32 progress;
    s32 previousThreshold;
    s32 newThreshold;

    entity = playerGetRecord(id);
    progress = entity->value210 + amount;
    newThreshold = progress / 50000;
    previousThreshold = entity->value210 / 50000;
    if (previousThreshold < newThreshold && func_8007C700() != 0) {
        func_800A5DD8(entity, newThreshold * 50000);
    }
    entity->value210 = progress;
}
#include "game/sys_80076000.h"
#include "shared/bt_ai_team.h"
#include "shared/bt_player.h"
#include "span_1000/code_8007EBA0.h"
#include "shared/bt_span_1000_code_8010BFDC.h"
static inline void show_entity_message(PlayerRecord *entity, char *text0, char *text1) {
    if (entity->isAi == 0) {
        entity->messageColor = 0x27;
        entity->messageExpireTick = D_801B4AA8 + 0x5A;
        func_8011CC84(entity->messageLine0, D_80072DE8, text0);
        func_8011CC84(entity->messageLine1, D_80072DE8, text1);
    }
}
void func_800A5B6C(u16 index, s32 delta) {
    char line0[0x20];
    char line1[0x20];
    PlayerRecord *entity;
    PlayerRecord *other;
    s32 i;
    s32 count;

    entity = playerGetRecord(index);
    entity->counter += delta;
    if (entity->counter < 0) {
        entity->counter = 0;
    }
    if (func_8007AAF4()->unk0 != 9) {
        return;
    }
    for (i = 0; i < playerGetCount(); i++) {
        if (i == entity->type) {
            continue;
        }
        other = playerGetRecord(i);
        if (other->team != entity->team) {
            continue;
        }
        other->counter += delta;
        if (other->counter < 0) {
            other->counter = 0;
        }
        if (other->counter >= 7) {
            other->state = 2;
        }
    }
    count = entity->counter;
    if (count >= 7) {
        entity->state = 2;
        return;
    }
    func_8011CC84(line0, D_80072DFC, count, (count != 1) ? 'S' : ' ');
    line1[0] = 0;
    show_entity_message(entity, line0, line1);
}

#include "span_1000/code_80097038.h"

void func_800A5CD0(Unknown800A5CD0_1 *squad) {
    s32 i;
    Unknown800A5CD0 *unit;

    for (i = 0; i < 5; i++) {
        unit = func_800A03B8(squad->value00[i]);
        if (unit->value01 != 0 && !(unit->value14 & 0x09000000)) {
            squad->value3A++;
        }
    }
}
#include "shared/bt_span_1000_code_8007A470.h"

s32 func_800A5D5C(void)
{
    s32 count = playerGetCount();
    s32 total = 0;
    u16 i;

    for (i = 1; i < count; i++) {
        Unknown800A5D5C *record = playerGetRecord(i);

        total += record->value22;
        total += record->value208;
    }
    return total;
}
#include "shared/bt_player.h"
#include "shared/bt_ai_team.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800A51E8.h"
#include "shared/bt_span_1000_code_8010BFDC.h"
static inline void set_notice_lines(PlayerRecord *entity, char *text0, char *text1, s32 ticks) {
    if (entity->isAi == 0) {
        entity->messageColor = 0x27;
        entity->messageExpireTick = D_801B4AA8 + ticks;
        func_8011CC84(entity->messageLine0, D_80072DE8, text0);
        func_8011CC84(entity->messageLine1, D_80072DE8, text1);
    }
}
void func_800A5DD8(PlayerRecord *entity, s32 threshold) {
    char killText[0x20];
    char pointsText[0x20];

    if (entity->isAi != 0) {
        return;
    }
    entity->kills++;
    if (func_8007AAF4()->unk0 != 7) {
        entity->roundKills++;
    }
    if (threshold == 0) {
        return;
    }
     
    func_8011CC84(killText, D_80072E08, threshold);
    func_8011CC84(pointsText, D_80072E14);
    set_notice_lines(entity, killText, pointsText, 90);
}

#ifdef NON_MATCHING
typedef struct Record800A5EB0A {
    u8 reserved00[0x16];
    u16 value16;
    u8 reserved18[0xDC];
    s32 valueF4;
} Record800A5EB0A;

typedef struct Record800A5EB0B {
    u8 reserved00[0x1CC];
    s32 value1CC;
} Record800A5EB0B;

s32 func_800A5EB0(s32 arg0) {
    f32 temp_f20;
    f32 temp_f22;
    f32 var_f2;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_s0;
    Record800A5EB0B *temp_s1;
    void *temp_v0_2;

    temp_s1 = func_8007AAF4();
    var_s0 = 0;
    temp_f22 = D_80072E20;
    temp_f20 = 1.0f;
loop_1:
    temp_v0 = var_s0 < func_8007AAA0();
    if (temp_v0 != 0) {
        temp_v0_2 = playerGetRecord(var_s0 & 0xFFFF);
        temp_v0_3 = ((Record800A5EB0A *)temp_v0_2)->valueF4;
        if (temp_v0_3 == 0) {
            var_s0 += 1;
        } else {
            if (temp_v0_3 == &D_auto_010001E0) {
                var_f2 = 2.1913044f;
            } else {
                temp_v0_4 = temp_s1->value1CC;
                if ((temp_v0_4 == 2) || ((temp_v0_4 == 3) && (((Record800A5EB0A *)temp_v0_2)->value16 == 0))) {
                    var_f2 = 2.6666667f;
                } else {
                    var_f2 = 1.3333334f;
                }
            }
            func_80114970(temp_v0_2 + 0x100, temp_v0_2 + 0xFC, 0x42140000, var_f2, temp_f22, (f32) arg0, temp_f20);
            var_s0 += 1;
        }
        goto loop_1;
    }
    return temp_v0;
}
#else
INCLUDE_ASM("span_1000", func_800A5EB0);
#endif

INCLUDE_DATA("span_1000", D_800A5FE4);
