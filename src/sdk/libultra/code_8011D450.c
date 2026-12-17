#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

typedef struct Record8011D450A {
    void *value00;
    u8 reserved04[0xC];
    s32 value10;
} Record8011D450A;

typedef struct Record8011D450B {
    void *value00;
    u8 reserved04[0x1C];
    s32 value20;
} Record8011D450B;

void func_8011D450(void *arg0, void *arg1) {
    Record8011D450A *arg1Record = arg1;
    Record8011D450B *arg0Record = arg0;
    s32 temp_a0;

    temp_a0 = osSetIntMask(1);
    arg1Record->value10 = (s32) arg0Record->value20;
    arg1Record->value00 = (void *) arg0Record->value00;
    arg0Record->value00 = arg1;
    osSetIntMask(temp_a0);
}
#else
INCLUDE_ASM("span_1000", func_8011D450);
#endif

INCLUDE_ASM("span_1000", func_8011D4A0);
INCLUDE_ASM("span_1000", func_8011D588);
