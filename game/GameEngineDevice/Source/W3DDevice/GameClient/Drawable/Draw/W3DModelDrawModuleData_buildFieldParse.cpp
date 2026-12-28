// cl: /DNDEBUG /MD /EHsc

// W3DModelDrawModuleData::buildFieldParse, retail 0x0077D380. Seventeen bytes:
// one call to MultiIniFieldParse::add with this class's own table and an offset
// of zero, and a tail return.
//
// The module data factory for W3DScriptedModelDraw at 0x006BF0C0 pushes this
// address before it calls INI::initFromINIMultiProc, which is what names the
// class. The table it adds sits at 0x01124F90 and starts InitialRecoilSpeed,
// MaxRecoilDistance, RecoilDamping. Its EmbedPortal row carries member offset
// 0xF0, the same offset the matched parser
// ?parseEmbedPortal@W3DModelDrawModuleData@@SAXPAVINI@@PAX1PBX@Z records.
//
// Five bodies call this one through the incremental-link thunk at 0x00022584:
// the buildFieldParse of W3DHordeModelDraw, W3DQuadrupedDraw, W3DSupplyDraw,
// W3DTankDraw and W3DTruckDraw. Every one of those derives from W3DModelDraw,
// so this is the top of that chain.

#include "../../../../../../GameEngine/Include/Common/ScalarTypes.h"

struct FieldParse;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class MultiIniFieldParse
{
public:
	void add( const FieldParse *table, UnsignedInt offset );
};

extern const FieldParse TheW3DModelDrawModuleDataFieldParse[];		// 0x01124F90

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DModelDraw.h
class W3DModelDrawModuleData
{
public:
	static void buildFieldParse( MultiIniFieldParse &p );
};

// ?buildFieldParse@W3DModelDrawModuleData@@SAXAAVMultiIniFieldParse@@@Z
/*static*/ void W3DModelDrawModuleData::buildFieldParse( MultiIniFieldParse &p )
{
	p.add( TheW3DModelDrawModuleDataFieldParse, 0 );
}

// retail 0x01124F90, read from the retail image.
extern "C" void __identifier("?parseVelocityReal@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseStaticGameLODLevel@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseBitString32@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseConditionState@W3DModelDrawModuleData@@CAXPAVINI@@PAX1PBX@Z")();
extern "C" void __identifier("?parseConditionState0077D150@@YAXPAVINI@@PAX1PBX@Z")();
extern "C" void __identifier("?Open2ParseLowerAsciiString@@YAXPAVINI@@PAX1PBX@Z")();
extern "C" void __identifier("?parseAsciiStringVectorAppend@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?Rva00369AD0@@YAXPAVGen008509C0@@HPAVGen000140D8@@@Z")();
extern "C" void __identifier("?Rva00778000Parse@@YAXPAVINI@@PAX1PBX@Z")();
extern "C" void __identifier("?parseRandomTexture@W3DModelDrawModuleData@@SAXPAVINI@@PAX1PBX@Z")();
extern "C" void __identifier("?Rva007751A0ParseS4@@YAXPAVINI@@PAVRva007751A0Owner@@PAXPBX@Z")();
extern "C" void __identifier("?parse@Rva0077C390@@SAXPAVINI@@PAX1PBX@Z")();
extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseEmbedPortal@W3DModelDrawModuleData@@SAXPAVINI@@PAX1PBX@Z")();
extern "C" void __identifier("?parseICoord2D@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parsePositiveNonZeroReal@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" char __identifier("?TheWeaponSlotTypeNames@@3QBQBDB");
extern const FieldParse TheW3DModelDrawModuleDataFieldParse[56];
extern "C" void * const __identifier("?TheW3DModelDrawModuleDataFieldParse@@3QBUFieldParse@@B")[224] =
{
	(void *)"InitialRecoilSpeed", (void *)&__identifier("?parseVelocityReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x54,
	(void *)"MaxRecoilDistance", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x58,
	(void *)"RecoilDamping", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x5C,
	(void *)"RecoilSettleSpeed", (void *)&__identifier("?parseVelocityReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x60,
	(void *)"OkToChangeModelColor", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x68,
	(void *)"AnimationsRequirePower", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x6A,
	(void *)"MinLODRequired", (void *)&__identifier("?parseStaticGameLODLevel@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x64,
	(void *)"ProjectileBoneFeedbackEnabledSlots", (void *)&__identifier("?parseBitString32@INI@@SAXPAV1@PAX1PBX@Z"), (void *)&__identifier("?TheWeaponSlotTypeNames@@3QBQBDB"), (void *)0x50,
	(void *)"DefaultModelConditionState", (void *)&__identifier("?parseConditionState@W3DModelDrawModuleData@@CAXPAVINI@@PAX1PBX@Z"), (void *)0x1, (void *)0x0,
	(void *)"ModelConditionState", (void *)&__identifier("?parseConditionState@W3DModelDrawModuleData@@CAXPAVINI@@PAX1PBX@Z"), (void *)0x0, (void *)0x0,
	(void *)"IdleAnimationState", (void *)&__identifier("?parseConditionState0077D150@@YAXPAVINI@@PAX1PBX@Z"), (void *)0x1, (void *)0x0,
	(void *)"TransitionState", (void *)&__identifier("?parseConditionState0077D150@@YAXPAVINI@@PAX1PBX@Z"), (void *)0x2, (void *)0x0,
	(void *)"AnimationState", (void *)&__identifier("?parseConditionState0077D150@@YAXPAVINI@@PAX1PBX@Z"), (void *)0x0, (void *)0x0,
	(void *)"TrackMarks", (void *)&__identifier("?Open2ParseLowerAsciiString@@YAXPAVINI@@PAX1PBX@Z"), (void *)0x0, (void *)0x3C,
	(void *)"ExtraPublicBone", (void *)&__identifier("?parseAsciiStringVectorAppend@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x30,
	(void *)"AttachToBoneInAnotherModule", (void *)&__identifier("?Open2ParseLowerAsciiString@@YAXPAVINI@@PAX1PBX@Z"), (void *)0x0, (void *)0x40,
	(void *)"DependencySharedModelFlags", (void *)&__identifier("?Rva00369AD0@@YAXPAVGen008509C0@@HPAVGen000140D8@@@Z"), (void *)0x0, (void *)0xB4,
	(void *)"TimeOfDayTexture", (void *)&__identifier("?Rva00778000Parse@@YAXPAVINI@@PAX1PBX@Z"), (void *)0x0, (void *)0x0,
	(void *)"UseProducerTexture", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xB0,
	(void *)"NoRotate", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x69,
	(void *)"RandomTexture", (void *)&__identifier("?parseRandomTexture@W3DModelDrawModuleData@@SAXPAVINI@@PAX1PBX@Z"), (void *)0x0, (void *)0x0,
	(void *)"BurntTexture", (void *)&__identifier("?Rva007751A0ParseS4@@YAXPAVINI@@PAVRva007751A0Owner@@PAXPBX@Z"), (void *)0x0, (void *)0x0,
	(void *)"AttachModel", (void *)&__identifier("?parse@Rva0077C390@@SAXPAVINI@@PAX1PBX@Z"), (void *)0x0, (void *)0x0,
	(void *)"ParticlesAttachedToAnimatedBones", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xDC,
	(void *)"TrackMarksLeftBone", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x44,
	(void *)"TrackMarksRightBone", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x48,
	(void *)"RampMesh1", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xE8,
	(void *)"RampMesh2", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xEC,
	(void *)"EmbedPortal", (void *)&__identifier("?parseEmbedPortal@W3DModelDrawModuleData@@SAXPAVINI@@PAX1PBX@Z"), (void *)0x0, (void *)0xF0,
	(void *)"WallBoundsMesh", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xE0,
	(void *)"RaisedWallMesh", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xE4,
	(void *)"GlowEnabled", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xFC,
	(void *)"GlowEmissive", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xFD,
	(void *)"ParticleBonesCheckDrawable", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xFE,
	(void *)"ShadowForceDisable", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xFF,
	(void *)"HighDetailLODThreshold", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x100,
	(void *)"LowDetailLODThreshold", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x104,
	(void *)"SwitchModelLODMode", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x108,
	(void *)"StaticModelLODMode", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x109,
	(void *)"ShowShadowWhileContained", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10A,
	(void *)"UseStandardModelNames", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10B,
	(void *)"UseDefaultAnimation", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10C,
	(void *)"AlphaRefAnimated", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10D,
	(void *)"AlphaRefRange", (void *)&__identifier("?parseICoord2D@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x110,
	(void *)"WadingParticleSys", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x14,
	(void *)"AlphaCameraFadeOuterRadius", (void *)&__identifier("?parsePositiveNonZeroReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x118,
	(void *)"AlphaCameraFadeInnerRadius", (void *)&__identifier("?parsePositiveNonZeroReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x11C,
	(void *)"AlphaCameraAtInnerRadius", (void *)&__identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x120,
	(void *)"StaticSortLevelWhileFading", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x12C,
	(void *)"BirthFadeTime", (void *)&__identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x124,
	(void *)"BirthFadeAdditive", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x128,
	(void *)"ZWriteDisableOverride", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x130,
	(void *)"MultiPlayerOnly", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x131,
	(void *)"AffectedByStealth", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x132,
	(void *)"HighDetailOnly", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x133,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};
