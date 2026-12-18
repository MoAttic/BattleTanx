#ifndef GAME_EFFECT_CALLBACKS_H
#define GAME_EFFECT_CALLBACKS_H

#include "shared/bt_records.h"
#include "shared/bt_span_1000_code_8008f248.h"
#include "shared/bt_span_1000_code_800a6864.h"

struct SequenceContact;
struct PulseEffect;
struct Data80135834Ptr;
struct Obj80137A3C;
struct OffsetEffect;
struct Func800DD970State;

typedef void (*EffectUpdate)(void *, s32 *);
typedef void (*EffectEvent)(void *, void *, s32, void *, void *);
typedef void (*EffectDraw)(void *);

extern u8 D_auto_800A0CE0[];
extern u8 D_auto_800DD8B8[];
extern u8 D_auto_800ECC10[];
extern void queryObjectUpdateByKind();
void cameraApplyAnchorTargetIfEnabled(Unknown80078CF8 *record, s32 unused, s32 enabled, Unknown80078CF8Part1 *source, void *target);
void effectKind01Update(void *arg0, s32 *arg1);
void effectPlaceRotatedModel(void *arg0);
void effectEventContactCancel(Unknown8008CE9C *effect, Unknown8010DAA0Part1 *contact, s32 event, s32 data, s32 *result);
extern void effectKind02Update();
void effectPlaceModelKindA(void *arg0);
extern void effectKind16Update();
void effectDrawKind16Model(void *arg0);
void recordBuildRotationMatrixIfEnabled(Unknown8008E1BC *record, s32 unused, s32 enabled, s32 unused3, void *target);
extern void effectKind22Update();
void effectPlaceModelKindB(void *arg0);
void effectUpdateFallingDebris(void *arg0, s32 *arg1);
void effectDrawScaledModel(void *arg0);
void effectUpdateEmber(Unknown8008FB1C *d, s32 *state);
void objectDrawTransformed(Unknown8008FC9CPart1 *obj);
extern void effectKind12Update();
extern void impactMarkerHandleEvent();
void effectDrawTargetModel(void *arg0);
void effectKind03Update(void *arg0, s32 *arg1);
void sceneStartEffectFromRecord(struct Data80135834Ptr *arg0);
void effectKind09Update(Unknown80091D6C *effect, s32 *result);
extern void effectKind05Update();
void effectSequenceReport(void *arg0, EffectContact *sender, u32 arg2, void *arg3, void *arg4);
void sequenceContactDispatch(struct SequenceContact *contact, EffectContact *sender, u32 event, void *data, void *result);
int effectReleaseChild(EffectKind04 *, s32 *);
extern void effectKind00Update();
void unitContextReleaseSub(Unknown8009EDAC *context);
extern void effectKind00Event();
void objectReleaseChild(struct Obj80137A3C *arg0, s32 *arg1);
void effectKind1ADraw(void *arg0);
void effectShotReport(ShotEffect *effect, s32 arg1, u32 message, s32 arg3, PositionReport *report);
extern void effectKind1BUpdate();
void effectKind1BReport(EffectKind1B *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4);
int effectKind15Expire(EffectKind15 *, s32 *);
void effectKind15Draw(EffectKind15 *node);
void effectCheckStateAndReportB(s32 arg0, void *arg1, s32 arg2, s32 unused3, s32 *arg4);
void unitReleaseEffectsForAllyB(EffectKind14 *arg0, HandlerSender *arg1, s32 arg2);
void effectInhibitEventCheck(void *arg0, Unknown800A75ECPart1 *context, s32 inhibited, void *arg3, s32 *result);
void stateCompleteResult(struct Func800DD970State *state, s32 *result);
void aiUpdateFrame(void *arg0, s32 *arg1);
void effectKind10Report(EffectKind10 *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4);
void effectUpdateProfile(struct OffsetEffect *effect, s32 *result);
void effectDrawProfileSprite(struct OffsetEffect *effect);
void effectUpdateProfile40(struct OffsetEffect *effect, s32 *result);
extern void effectDrawProfile40();
void effectUpdateProfile41Pulse(struct PulseEffect *effect);
extern void effectDrawProfile41();
void effectCollisionHandlerB(void *arg0, void *arg1, s32 arg2, s32 unused3, void *arg4);
void effectDrawProfile42Unit(struct OffsetEffect *effect);
struct ModelEffect;
void effectModelDrawTilted(struct ModelEffect *effect);
extern void effectKind06Update();
extern void effectKind06Event();
void effectDrawGateKind21(EffectKind21 *effect);
void effectKind21Update(void *arg0, s32 *arg1);
void effectKind21Report(EffectKind21 *effect, void *sender, u32 message, void *input, PositionReport *report);
extern void effectKind0CDraw();
void effectTickSpawnDelay(Unknown800F1670 *spawn, s32 *state);
void effectKind23Update(EffectKind23 *effect, s32 *state);
extern void effectKind23Draw();
void effectUpdateSparkDrift(void *arg0, s32 *arg1);
void effectKind20Update(EffectKind20 *arg0, s32 *arg1);
void effectWallHandleEvent(EffectKind17 *effect, void *sender, u32 event, s32 *index, void *output);
int effectKind18Update(EffectKind18 *, s32 *);
extern void effectKind18Draw();
extern void effectKind0EUpdate();
void effectDrawRotatedModel(void *arg0);
void effectKind19Update(EffectKind19 *effect, s32 *state);
void effectDrawFadeOverlay(void *arg0);
void effectUpdateColorFade(Unknown800F30C8 *effect, s32 *state);
void effectDrawGrenade(void *arg0);
void effectDispatchIfListNotFull(Unknown8010CAE8 *obj);
void effectUpdateKind2DFrames(EffectKind2D *effect);
void effectKind2DDrawLine(Unknown8010D388 *line);
extern void effectKind1CUpdate();
void effectKind1DDraw(EffectKind1D *effect);
void effectKind1DTick(EffectKind1D *effect, s32 *state);
void effectKind1DHandleEvent(EffectKind1D *effect, HandlerSender *sender, u32 action, void *unused, EffectMessage *result);
void effectUpdateBarrage(void *arg, s32 *state);
void videoInterpolateFadeColor(Unknown800F3234 *fade);
void values80125D40Clear(void);
void values8033B630Clear(void);

#endif
