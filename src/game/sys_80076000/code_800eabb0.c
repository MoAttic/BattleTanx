#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "include_asm.h"

#include "game/sys_80076000.h"
#include <ultra64.h>
#include "span_1000/code_800e9538.h"



s32 func_800EABB0(struct ResetState *context)
{
    aiPushParam(context, 0.0f);
    aiSetStatusTicks(context);
    aiResetParamStack(context);
    return aiSelectRuleAction(context, &D_80135D80);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 func_800EABFC(Unknown800E26DCPart2 *context)
{
    func_800E6BF0(context);
    aiPushParam(context, 0.2f);
    aiSetRailSpeed(context);
    aiResetParamStack(context);
    return -1;
}
#include "game/sys_80076000.h"

void func_800EAC48(s32 arg0) {
    func_800E6D58();
    aiSelectRuleAction(arg0, &D_80135DB4);
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 func_800EAC80(s32 arg0) {
    func_800E6B3C(arg0);
    aiSetRailSpeed(arg0);
    return -1;
}

void func_800EACB4(s32 arg0) {
    func_800E6D58();
    aiSelectRuleAction(arg0, &D_80135DDC);
}

s32 func_800EACEC(struct ResetState *context)
{
    aiPushParam(context, 4.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    return -1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 func_800EAD2C(struct ResetState *context) {
    func_800E6FD8(context);
    return -1;
}

void func_800EAD4C(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80135E64);
}

void func_800EAD74(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80135F84);
}

s32 func_800EAD9C(struct ResetState *context)
{
    f32 weight0;
    f32 weight1;

    weight0 = D_800749A0;
    weight1 = D_800749A4;
    aiPushParam(context, weight0);
    aiPushParam(context, weight1);
    aiSetHealthThreshold(context);
    aiResetParamStack(context);
    aiPushParam(context, weight0);
    aiPushParam(context, weight1);
    aiSetStatusTicksByScore(context);
    aiResetParamStack(context);
    return -1;
}

s32 func_800EAE30(Unknown800E26DCPart2 *context)
{
    f32 weight0;

    weight0 = D_800749A8;
    aiPushParam(context, weight0);
    aiSetMaxHealthThreshold(context);
    aiResetParamStack(context);
    aiPushParam(context, weight0);
    aiPushParam(context, 0.5f);
    aiSetStatusTicksByScore(context);
    aiResetParamStack(context);
    return -1;
}
s32 func_800EAEA8(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 0.0f);
    aiSetMaxHealthThreshold(context);
    aiResetParamStack(context);
    aiPushParam(context, 0.1f);
    aiPushParam(context, 0.25f);
    aiSetStatusTicksByScore(context);
    aiResetParamStack(context);
    return -1;
}
#include "span_1000/code_800e9538.h"
#include "game/sys_80076000.h"



s32 func_800EAF14(struct ResetState *context)
{
    aiSetThresholdBelowHealth(context);
    aiPushParam(context, 0.5f);
    aiPushParam(context, 0.9f);
    aiSetStatusTicksByScore(context);
    aiResetParamStack(context);
    return -1;
}

s32 func_800EAF6C(Unknown800E26DCPart2 *context)
{
    aiSetThresholdBelowHealth(context);
    aiPushParam(context, 0.75f);
    aiPushParam(context, 0.9f);
    aiSetStatusTicksByScore(context);
    aiResetParamStack(context);
    return -1;
}
#include "game/sys_80076000.h"


s32 func_800EAFC4(s32 arg0) {
    func_800E69D4(arg0);
    return -1;
}

void func_800EAFE4(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136078);
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 func_800EB00C(s32 arg0) {
    func_800E6B3C(arg0);
    return -1;
}

void func_800EB02C(s32 arg0) {
    aiSelectRuleAction(arg0, &D_801360E8);
}

void func_800EB054(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136164);
}

s32 func_800EB07C(struct ResetState *context)
{
    aiPushParam(context, 0.5f);
    aiSetStatusTicks(context);
    aiResetParamStack(context);
    aiPushParam(context, 1.0f);
    func_800E6AAC(context);
    aiResetParamStack(context);
    func_800E6A78(context);
    func_800E6C80(context);
    return -1;
}

#include "game/sys_80076000.h"

void func_800EB0E8(s32 arg0) {
    aiSelectRuleAction(arg0, &D_801361CC);
}

#include "game/sys_80076000.h"


s32 func_800EB110(s32 arg0) {
    func_800E72FC(arg0);
    return -1;
}

void func_800EB130(s32 arg0) {
    aiSelectRuleAction(arg0, &D_8013624C);
}

#include "game/sys_80076000.h"


s32 func_800EB158(s32 arg0) {
    func_800E6BF0(arg0);
    return -1;
}

void func_800EB178(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136280);
}

#include "game/sys_80076000.h"


s32 func_800EB1A0(s32 arg0) {
    func_800E6B3C(arg0);
    return -1;
}

void func_800EB1C0(s32 arg0) {
    aiSelectRuleAction(arg0, &D_801362A8);
}

s32 func_800EB1E8(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 1.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    return -1;
}
#include "game/sys_80076000.h"


s32 func_800EB228(struct ResetState *context) {
    func_800E6FD8(context);
    return -1;
}

void func_800EB248(struct ResetState *arg0) {
    func_800E6BF0(arg0);
    func_800E6970(arg0);
    aiPushParam((Unknown800E9A00 *) arg0, 0.0f);
    aiSetStatusTicks(arg0);
    aiResetParamStack(arg0);
    aiSelectRuleAction(arg0, &D_auto_80136390);
}
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

void func_800EB2A4(s32 arg0) {
    aiSelectRuleAction(arg0, &D_801363E0);
}

s32 func_800EB2CC(struct ResetState *arg0) {
    func_800E7320(arg0);
    func_800E7340(arg0);
    func_800E7360(arg0);
    aiOpSetSelectionFlag(arg0);
    return -1;
}

#include "game/sys_80076000.h"

void func_800EB310(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136424);
}

void func_800EB338(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136458);
}

#include "game/sys_80076000.h"


s32 func_800EB360(s32 arg0) {
    func_800E69A4(arg0);
    func_800E6C80(arg0);
    return -1;
}

void func_800EB394(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136480);
}

#include "game/sys_80076000.h"


s32 func_800EB3BC(s32 arg0) {
    func_800E6AAC(arg0);
    func_800E6C5C(arg0);
    return -1;
}

void func_800EB3F0(s32 arg0) {
    aiSelectRuleAction(arg0, &D_801364E8);
}

void func_800EB418(s32 arg0) {
    aiSelectRuleAction(arg0, &D_8013652C);
}

#include "game/sys_80076000.h"


s32 func_800EB440(s32 arg0) {
    func_800E6FB0(arg0);
    func_800E6AAC(arg0);
    func_800E6B14(arg0);
    return -1;
}

void func_800EB47C(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136560);
}

s32 func_800EB4A4(void *context)
{
    aiPushParam(context, 5.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    return -1;
}

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "span_1000/code_800e9538.h"


s32 func_800EB4E4(struct ResetState *context) {
    func_800E6FD8(context);
    return -1;
}

s32 func_800EB504(struct ResetState *arg0) {
    aiPushParam(arg0, 0);
    aiSetStatusTicks(arg0);
    aiResetParamStack(arg0);
    func_800E6AAC(arg0);
    aiOpClearSelectionFlag(arg0);
    return -1;
}

#include "game/mapped_data.h"

void func_800EB554(s32 arg0) {
    aiPushParam((Unknown800E9A00 *)arg0, 100.0f);
    func_800E76D0(arg0);
    aiResetParamStack(arg0);
    aiSelectRuleAction(arg0, &D_auto_80136658);
}

#include "game/sys_80076000.h"


s32 func_800EB5A0(s32 arg0) {
    func_800E6970(arg0);
    return -1;
}

void func_800EB5C0(s32 arg0) {
    aiSelectRuleAction(arg0, &D_801366A8);
}

s32 func_800EB5E8(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 0.5f);
    func_800E7320(context);
    aiResetParamStack(context);
    func_800E7360(context);
    aiOpSetSelectionFlag(context);
    func_800E6BBC(context);
    return -1;
}
#include "game/sys_80076000.h"

void func_800EB640(s32 arg0) {
    aiSelectRuleAction(arg0, &D_801366DC);
}

#include "game/sys_80076000.h"


s32 func_800EB668(s32 arg0) {
    func_800E6AAC(arg0);
    func_800E6C5C(arg0);
    return -1;
}

void func_800EB69C(s32 arg0) {
    func_800E6C5C(arg0);
    aiSelectRuleAction(arg0, &D_80136774);
}

s32 func_800EB6D4(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 2.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    func_800E6FD8(context);
    return -1;
}
s32 func_800EB71C(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 3.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    func_800E6FD8(context);
    return -1;
}
s32 func_800EB764(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 1.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    func_800E6FD8(context);
    return -1;
}
s32 func_800EB7AC(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 255.0f);
    aiSetObjective(context);
    aiResetParamStack(context);
    aiPushParam(context, 1.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    func_800E6FD8(context);
    func_800E6C5C(context);
    return -1;
}
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

void func_800EB818(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136930);
}

s32 func_800EB840(struct ResetState *context)
{
    aiPushParam(context, 1.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    func_800E6FD8(context);
    return -1;
}

#include "game/sys_80076000.h"

void func_800EB888(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136A90);
}

s32 func_800EB8B0(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 3.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    func_800E6FD8(context);
    return -1;
}
#include "game/sys_80076000.h"

void func_800EB8F8(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136B00);
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 func_800EB920(s32 arg0) {
    aiPushParam(arg0, 0);
    aiSetObjective(arg0);
    aiResetParamStack(arg0);
    func_800E6C5C(arg0);
    return -1;
}

void func_800EB968(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136C18);
}

s32 func_800EB990(struct ResetState *context)
{
    aiPushParam(context, 1.0f);
    aiSetObjective(context);
    aiResetParamStack(context);
    func_800E6C5C(context);
    return -1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

void func_800EB9D8(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136D78);
}

s32 func_800EBA00(struct ResetState *context)
{
    aiPushParam(context, 2.0f);
    aiSetObjective(context);
    aiResetParamStack(context);
    func_800E6C5C(context);
    return -1;
}

#include "game/sys_80076000.h"

void func_800EBA48(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80136ED8);
}

s32 func_800EBA70(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 3.0f);
    aiSetObjective(context);
    aiResetParamStack(context);
    func_800E6C5C(context);
    return -1;
}
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

void func_800EBAB8(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80137038);
}

s32 func_800EBAE0(struct ResetState *context)
{
    func_800E73A4(context);
    aiPushParam(context, 0.0f);
    aiSetStatusTicks(context);
    aiResetParamStack(context);
    func_800E69A4(context);
    func_800E6C80(context);
    aiPushParam(context, 0.39996f);
    aiOpSetDeadline(context);
    aiResetParamStack(context);
    return -1;
}

#include "game/sys_80076000.h"

void func_800EBB58(s32 arg0) {
    aiSelectRuleAction(arg0, &D_801370E8);
}

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800eb5e8.h"
#include "span_1000/code_800e9538.h"

s32 func_800EBB80(s32 arg0) {
    aiClearDeadline(arg0);
    func_800E73BC(arg0);
    return -1;
}

              /* size 0x0 */

s32 func_800EBBB4(void) {
    return -1;
}

s32 func_800EBBBC(struct ResetState *context)
{
    aiPushParam(context, 6.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    return -1;
}

#include "game/sys_80076000.h"


s32 func_800EBBFC(struct ResetState *context) {
    func_800E6FD8(context);
    return -1;
}

void func_800EBC1C(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_801371D0);
}

void func_800EBC44(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80137210);
}

void func_800EBC6C(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80137248);
}

void func_800EBC94(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_8013728C);
}

void func_800EBCBC(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80137310);
}

#include "game/sys_80076000.h"


s32 func_800EBCE4(s32 arg0) {
    aiOpCopyFlagInverted(arg0);
    return -1;
}

void func_800EBD04(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80137354);
}

#include "game/sys_80076000.h"


s32 func_800EBD2C(s32 arg0) {
    aiOpCopyFlag(arg0);
    return -1;
}

void func_800EBD4C(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80137398);
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 func_800EBD74(s32 arg0) {
    aiPushParam(arg0, 0);
    aiSetRailSpeed(arg0);
    aiResetParamStack(arg0);
    return -1;
}

void func_800EBDB4(s32 arg0) {
    aiSelectRuleAction(arg0, &D_8013741C);
}

#include "game/sys_80076000.h"


s32 func_800EBDDC(s32 arg0) {
    aiOpCopyFlagInverted(arg0);
    return -1;
}

void func_800EBDFC(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80137460);
}

#include "game/sys_80076000.h"


s32 func_800EBE24(s32 arg0) {
    aiOpCopyFlag(arg0);
    return -1;
}

void func_800EBE44(s32 arg0) {
    aiSelectRuleAction(arg0, &D_801374A4);
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 func_800EBE6C(s32 arg0) {
    aiPushParam(arg0, 0);
    aiSetRailSpeed(arg0);
    aiResetParamStack(arg0);
    return -1;
}

void func_800EBEAC(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80137518);
}

s32 func_800EBED4(struct ResetState *context)
{
    aiOpCopyFlagInverted(context);
    aiPushParam(context, 2.0f);
    aiPushParam(context, 10.0f);
    func_800E70DC(context);
    aiResetParamStack(context);
    return -1;
}

#include "game/sys_80076000.h"

void func_800EBF28(s32 arg0) {
    aiSelectRuleAction(arg0, &D_8013755C);
}

s32 func_800EBF50(Unknown800E26DCPart2 *context)
{
    aiOpCopyFlag(context);
    aiPushParam(context, 2.0f);
    aiPushParam(context, 10.0f);
    func_800E70DC(context);
    aiResetParamStack(context);
    return -1;
}
#include "game/sys_80076000.h"

void func_800EBFA4(s32 arg0) {
    aiSelectRuleAction(arg0, &D_801375A0);
}

void func_800EBFCC(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80137614);
}

#include "game/sys_80076000.h"


s32 func_800EBFF4(s32 arg0) {
    func_800E6BF0(arg0);
    return -1;
}

void func_800EC014(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80137648);
}

#include "game/sys_80076000.h"


s32 func_800EC03C(s32 arg0) {
    func_800E6B3C(arg0);
    return -1;
}

void func_800EC05C(s32 arg0) {
    aiSelectRuleAction(arg0, &D_80137670);
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 func_800EC084(s32 arg0) {
    aiPushParam(arg0, 0);
    aiSetStatusTicks(arg0);
    aiResetParamStack(arg0);
    func_800E6AAC(arg0);
    aiOpClearSelectionFlag(arg0);
    return -1;
}

void func_800EC0D4(s32 arg0) {
    aiPushParam((Unknown800E9A00 *)arg0, 8.0f);
    func_800E6C14(arg0);
    aiResetParamStack(arg0);
    func_800E6FD8(arg0);
    aiSelectRuleAction(arg0, &D_auto_80137708);
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"



s32 func_800EC128(struct ResetState *context)
{
    aiPushParam(context, 9.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    func_800E6FD8(context);
    return aiSelectRuleAction(context, &D_80137730);
}

void func_800EC17C(s32 arg0) {
    aiPushParam((Unknown800E9A00 *)arg0, 10.0f);
    func_800E6C14(arg0);
    aiResetParamStack(arg0);
    func_800E6FD8(arg0);
    aiSelectRuleAction(arg0, &D_auto_80137758);
}

s32 func_800EC1D0(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 1.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    func_800E6FD8(context);
    return -1;
}

void func_800EC218(s32 arg0) {
    aiPushParam((Unknown800E9A00 *)arg0, 8.0f);
    func_800E6C14(arg0);
    aiResetParamStack(arg0);
    func_800E6FD8(arg0);
    aiSelectRuleAction(arg0, &D_auto_801377D0);
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"



s32 func_800EC26C(struct ResetState *context)
{
    aiPushParam(context, 9.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    func_800E6FD8(context);
    return aiSelectRuleAction(context, &D_801377F8);
}

void func_800EC2C0(s32 arg0) {
    aiPushParam((Unknown800E9A00 *)arg0, 10.0f);
    func_800E6C14(arg0);
    aiResetParamStack(arg0);
    func_800E6FD8(arg0);
    aiSelectRuleAction(arg0, &D_auto_80137820);
}

#include "span_1000/code_800e9538.h"
#include "game/sys_80076000.h"



s32 func_800EC314(struct ResetState *context)
{
    aiPushParam(context, 1.0f);
    func_800E6C14(context);
    aiResetParamStack(context);
    func_800E6FD8(context);
    return -1;
}

#include "game/sys_80076000.h"


s32 func_800EC35C(s32 arg0) {
    func_800E69A4(arg0);
    return -1;
}

INCLUDE_ASM("span_1000", func_800EC37C);
#include "game/sys_80076000.h"


void func_800EC380(s32 arg0) {
    D_80137904 = arg0;
}

s32 func_800EC390(void) {
    s32 mode = D_80137904;
    if ((u32)(mode - 2) < 2 || (mode == 7 | mode == 11)) {
        return 1;
    }
    return 0;
}

#include "game/sys_80076000.h"
int func_800EC3D0(void) {
    u32 mode = D_80137904;

    if (mode < 11) {
        if (mode != 0) {
            return 1;
        }
    }
    return 0;
}
