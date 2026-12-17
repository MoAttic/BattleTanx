#include "include_asm.h"

INCLUDE_ASM("span_1000", __osEnqueueThread);

INCLUDE_ASM("span_1000", __osPopThread);

INCLUDE_ASM("span_1000", __osDispatchThread);

INCLUDE_ASM("span_1000", __osCleanupThread);
