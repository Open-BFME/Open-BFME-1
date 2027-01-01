// cl: /DNDEBUG /MD /EHsc /O2 /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug
// stlport
// W3DScriptedModelDraw constructor, retail 0x00773360 (1185 bytes). The name comes
// from the draw-module registration thunk at 0x000285EC, which jumps here; the
// BFME 2 counterpart is W3DScriptedModelDrawCtor.cpp in Open BFME 2. The member
// layout is the one this body and the destructor at 0x0077B090 witness.

#define __PLACEMENT_VEC_NEW_INLINE
#include "vector3.h"
#include "matrix3d.h"
#include "ascii_string.h"
#include <string>
#include <list>
#include <set>
#include <vector>
#include <stddef.h>
#include <string.h>
#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?clientOnly_getRenderObjInfo@W3DModelDraw@@UBE_NPAUCoord3D@@PAMPAVMatrix3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1058E@BfmeE1058@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva007739E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?rva00776AC0@Rva00776AC0Owner@@QAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@W3DScriptedModelDraw@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?onDrawableBoundToObject@W3DScriptedModelDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva0076EFE0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0077B3F0@@QAEXPBVMatrix3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSetOn@Gen_0075B930@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?reset@Rva0075B910Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?allocateShadows@W3DModelDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@Rva007647D0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setHidden@W3DModelDraw@@QAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0075B900ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?rva007633A0@W3DModelDraw@@UAEXPAURva007633A0Input@@@Z" )() throw( ... );
extern "C" void __identifier( "?setTerrainDecal@W3DModelDraw@@UAEXW4TerrainDecalType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSetPair@Gen_0075BDB0@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?setTerrainDecalOpacity@W3DModelDraw@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?rva0076B6E0@Rva0076B6E0View@@QAEXPBVRadiusDecalTemplate@@@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0075BE00@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoSQA@BfmeThingSQA@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeForward@Gen_0075BE40@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?rva0075BE60@Rva0075BE60@@UAEXIH@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva0075BF20@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?apply@Rva0075BF30Forwarder@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDBD@BfmeThingDBD@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSet@Gen_0075BFB0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo928C@BfmeThing928C@@QAEXPAUBfmeArg928C@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSendZF@BfmeOwnerZF@@QAEXPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0075C040@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setFullyObscuredByShroud@W3DModelDraw@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?rva0077AB30@W3DModelDraw@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAskHS@BfmeThingHS@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?reactToTransformChange@W3DModelDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z" )() throw( ... );
extern "C" void __identifier( "?dup_00751d60@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva007500D0@DrawModule@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00751D90@@QBEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00751db0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeHeightZC@BfmeHostZC@@QAEMXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoVGF@BfmeThingVGF@@QAEXPBD@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoVGG@BfmeThingVGF@@QAEXPBDH@Z" )() throw( ... );
extern "C" void __identifier( "?hasText@Rva007609B0@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?setHeld@Gen0075C1C0@@QAEXPAVRva0091FC90Reference@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeApplyEW@BfmeOwnerEW@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00767FB0@W3DModelDraw@@UAEXPAVAsciiString@@H@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoTND@BfmeThingTND@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?set@Rva00751DD0ByteSlot@@QAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva00751D80ByteSlot@@QAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeForward@Gen_00751D50@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@Rva0076BF20AnimationUpdate@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva0075CC80@Rva0075CC80Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00751DC0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00778590@W3DModelDraw@@UAE_NPBUModelConditionInfo@@_N0@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00758D80@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1028B@@YGXH@Z" )() throw( ... );

extern "C" void __identifier("??1?$_Vector_base@UGen_p12cd@@V?$allocator@UGen_p12cd@@@_STL@@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("?Rva0075B8E0NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0075B8F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?advanceRecord@Rva0076BE90Cursor@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva0075C8A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeCountNM@BfmeOwnerNM@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?bfmeFetchVSM@BfmeIterVSM@@QAEDHPAUBfmeEntVSM@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1028D@BfmeD1028@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?bfmePrevAAJ@BfmeViewAAJ@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSetXP@BfmeOwnerXP@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?body@Rva0075B860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?body@Rva0075C890Body@@QAEXHHH@Z")() throw(...);
extern "C" void __identifier("?canBribeUnit@ActionManager@@QAE_NPBVObject@@0W4CommandSourceType@@@Z")() throw(...);
extern "C" void __identifier("?clientOnly_getRenderObjBoneTransform@W3DModelDraw@@UBE_NABVAsciiString@@PAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?clientOnly_getRenderObjBoundBox@W3DModelDraw@@UBE_NPAVOBBoxClass@@@Z")() throw(...);
extern "C" void __identifier("?describe@AnimationInfo0076EBE0@@QAEXHPAVAsciiString@@0@Z")() throw(...);
extern "C" void __identifier("?dispatch@Rva0075C7B0VirtualSlot25DispatchThunk@@QAEXXZ")() throw(...);
extern "C" void __identifier("?eraseId@Rva00769D00Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("?forwardString@Rva00769B60Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z")() throw(...);
extern "C" void __identifier("?forwardString@Rva00769C30Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z")() throw(...);
extern "C" void __identifier("?get@Rva0075BD90@@QAEPAURva0075BD90Sub@@XZ")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?getBlend@Rva0076EDA0Holder@@QAEXHPAURva0076EDA0Output@@0@Z")() throw(...);
extern "C" void __identifier("?getCurrentBonePositions@W3DModelDraw@@UBEHPBDHPAUCoord3D@@PAVMatrix3D@@H@Z")() throw(...);
extern "C" void __identifier("?getCurrentWorldspaceClientBonePositions@W3DModelDraw@@UBE_NPBDAAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?getPristineBonePositionsForConditionState@W3DModelDraw@@UBEHABV?$BitFlags@$0HF@@@PBDHPAUCoord3D@@PAVMatrix3D@@HPAH@Z")() throw(...);
extern "C" void __identifier("?getProjectileLaunchOffset@Rva00775470ModelDraw@@UBE_NABV?$BitFlags@$0HF@@@W4WeaponSlotType@@HPAVMatrix3D@@W4WhichTurretType@@PAUCoord3D@@4@Z")() throw(...);
extern "C" void __identifier("?handleWeaponFireFX@W3DScriptedModelDraw@@QAE_NW4WeaponSlotType@@HPBVFXList@@MPBUCoord3D@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00751D70@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0075b890@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00760600@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00764700@@QAEXPAUBfmeParamD64700@@@Z")() throw(...);
extern "C" void __identifier("?method@BfmeRva64290@@QAEXXZ")() throw(...);
extern "C" void __identifier("?method@Gen_007639E0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva007638E0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva00767B30@@QAEHPAX@Z")() throw(...);
extern "C" void __identifier("?method@Rva00767C70@@QAEHPAX@Z")() throw(...);
extern "C" void __identifier("?method@Rva0076EB50@@QAE?AVAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?rva00762F40@W3DModelDraw@@UAE_N_N@Z")() throw(...);
extern "C" void __identifier("?rva0076B980@Rva0076B980ScriptedModelDraw@@QAEXABV?$BitFlags@$0BDA@@@_NH@Z")() throw(...);
extern "C" void __identifier("?rva0076EB10@Rva0076EB50@@QAEHXZ")() throw(...);
extern "C" void __identifier("?rva00777D10@Rva00777B50Owner@@UAEXVAsciiString@@_NH@Z")() throw(...);
extern "C" void __identifier("?setAnimationLoopDuration@W3DModelDraw@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?setPauseAnimation@W3DModelDraw@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?setSelectable@W3DModelDraw@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?setup@Rva00764220@@QAEXHVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?update@SubObjectVisibility00775C70@@QAEXABVAsciiString@@_N1MM@Z")() throw(...);
extern "C" void __identifier("?value@Rva0075B8A0IntConstant@@QBEHXZ")() throw(...);

extern "C" void __identifier("?invoke@Rva00769710ByteOutForwarder@@QAEXXZ")() throw(...);
extern "C" void __identifier("??1?$vector@UGen_t_00770500_p24cd@@V?$allocator@UGen_t_00770500_p24cd@@@_STL@@@_STL@@QAE@XZ")() throw(...);


typedef bool Bool;
typedef int ParticleSystemID;

// Retail allocates a 0x1C list node at this+0x48 (the 0x0077B090 destructor
// frees the same node with `push 0x1C`), so the element is 20 bytes with the
// particle-system ID as its first dword -- the value the matched
// W3DModelDraw_updateSubObjectsFromShroud reads at node+8.  The remaining
// 16 bytes are not witnessed by any matched body, so the type keeps the
// address token rather than a guessed name.
struct Rva00773360ParticleEntry
{
	ParticleSystemID m_id;
	unsigned char m_unwitnessed[16];
};

class Thing;
class ModuleData;
class Matrix3D;
class DrawableModule
{
public:
	DrawableModule(Thing *, const ModuleData *);
	virtual ~DrawableModule();

private:
	unsigned char m_data[8];
public:
	BFME_TABLE_BASE
	virtual void drawableModuleSlot01() = 0;
	virtual void drawableModuleSlot02() = 0;
	virtual void drawableModuleSlot03() = 0;
	virtual void drawableModuleSlot04() = 0;
	virtual void drawableModuleSlot05() = 0;
	virtual void drawableModuleSlot06() = 0;
	virtual void drawableModuleSlot07() = 0;
	virtual void drawableModuleSlot08() = 0;
	virtual void drawableModuleSlot09() = 0;
	virtual void drawableModuleSlot10() = 0;
	virtual void drawableModuleSlot11() = 0;
	virtual void drawableModuleSlot12() = 0;
	virtual void drawableModuleSlot13() = 0;
	virtual void drawableModuleSlot14() = 0;
	virtual void drawableModuleSlot15() = 0;
	virtual void drawableModuleSlot16() = 0;
	virtual void drawableModuleSlot17() = 0;
	virtual void drawableModuleSlot18() = 0;
	virtual void drawableModuleSlot19() = 0;
	virtual void drawableModuleSlot20() = 0;
	virtual void drawableModuleSlot21() = 0;
	virtual void drawableModuleSlot22() = 0;
	virtual void drawableModuleSlot23() = 0;
	virtual void drawableModuleSlot24() = 0;
	virtual void drawableModuleSlot25() = 0;
	virtual void drawableModuleSlot26() = 0;
	virtual void drawableModuleSlot27() = 0;
	virtual void drawableModuleSlot28() = 0;
	virtual void drawableModuleSlot29() = 0;
	virtual void drawableModuleSlot30() = 0;
	virtual void drawableModuleSlot31() = 0;
	virtual void drawableModuleSlot32() = 0;
	virtual void drawableModuleSlot33() = 0;
	virtual void drawableModuleSlot34() = 0;
	virtual void drawableModuleSlot35() = 0;
	virtual void drawableModuleSlot36() = 0;
	virtual void drawableModuleSlot37() = 0;
	virtual void drawableModuleSlot38() = 0;
	virtual void drawableModuleSlot39() = 0;
	virtual void drawableModuleSlot40() = 0;
	virtual void drawableModuleSlot41() = 0;
	virtual void drawableModuleSlot42() = 0;
	virtual void drawableModuleSlot43() = 0;
	virtual void drawableModuleSlot44() = 0;
	virtual void drawableModuleSlot45() = 0;
	virtual void drawableModuleSlot46() = 0;
	virtual void drawableModuleSlot47() = 0;
	virtual void drawableModuleSlot48() = 0;
	virtual void drawableModuleSlot49() = 0;
	virtual void drawableModuleSlot50() = 0;
	virtual void drawableModuleSlot51() = 0;
	virtual void drawableModuleSlot52() = 0;
	virtual void drawableModuleSlot53() = 0;
	virtual void drawableModuleSlot54() = 0;
	virtual void drawableModuleSlot55() = 0;
	virtual void drawableModuleSlot56() = 0;
	virtual void drawableModuleSlot57() = 0;
	virtual void drawableModuleSlot58() = 0;
	virtual void drawableModuleSlot59() = 0;
	virtual void drawableModuleSlot60() = 0;
	virtual void drawableModuleSlot61() = 0;
	virtual void drawableModuleSlot62() = 0;
	virtual void drawableModuleSlot63() = 0;
};

// The model-draw interface at +0x0C. Its own vftable is the one recorded for
// Rva0075B850; the views below only give this class's two final vftables,
// 0x01123D38 and 0x01123C68, names that spell their addresses.
class Rva0075B850
{
public:
	virtual void w3dModelDrawInterfaceAnchor() = 0;
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
	virtual void tableSlot17() = 0;
	virtual void tableSlot18() = 0;
	virtual void tableSlot19() = 0;
	virtual void tableSlot20() = 0;
	virtual void tableSlot21() = 0;
	virtual void tableSlot22() = 0;
	virtual void tableSlot23() = 0;
	virtual void tableSlot24() = 0;
	virtual void tableSlot25() = 0;
	virtual void tableSlot26() = 0;
	virtual void tableSlot27() = 0;
	virtual void tableSlot28() = 0;
	BFME_TABLE_SLOT( tableSlot29, Rva0075B850, "?body@Rva0075B860Body@@QAEXH@Z" )
	virtual void tableSlot30() = 0;
	virtual void tableSlot31() = 0;
	BFME_TABLE_SLOT( tableSlot32, Rva0075B850, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot33, Rva0075B850, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot34, Rva0075B850, "?m@Gen_0075b890@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot35, Rva0075B850, "?value@Rva0075B8A0IntConstant@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot36, Rva0075B850, "?canBribeUnit@ActionManager@@QAE_NPBVObject@@0W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( tableSlot37, Rva0075B850, "?canBribeUnit@ActionManager@@QAE_NPBVObject@@0W4CommandSourceType@@@Z" )
	BFME_TABLE_SLOT( tableSlot38, Rva0075B850, "?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot39, Rva0075B850, "?Rva0075B8E0NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot40, Rva0075B850, "?Rva0075B8F0Noop@@YAXXZ" )
	virtual void tableSlot41() = 0;
};

class __declspec(novtable) Va01123D38PrimaryBase : public DrawableModule
{
public:
	Va01123D38PrimaryBase(Thing *thing, const ModuleData *moduleData) : DrawableModule(thing, moduleData) {}
};

class __declspec(novtable) W3DModelDrawInterface : public Rva0075B850
{
};

class __declspec(novtable) Va01123C68InterfaceBase : public W3DModelDrawInterface
{
public:
};

#include "../../../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem
{
public:
	unsigned char m_unreconstructed00[ 0x98 ];
	TrackingPtr<ParticleSystem> *m_firstTrackingPtr;
	TrackingPtr<ParticleSystem> *m_lastTrackingPtr;
};
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class BfmeParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
};

// The three opaque members use the existing unwind pins.  They are each three
// dwords in this object; the retail constructor's explicit stores prove that
// shape even though their gameplay names are not needed here.
class Gen_uwm_00034329
{
public:
	Gen_uwm_00034329() : m_00(0), m_04(0), m_08(0) {}
	__forceinline ~Gen_uwm_00034329() { union { void (*raw)(); void (Gen_uwm_00034329::*call)(); } u; u.raw = __identifier("??1?$vector@UGen_t_00770500_p24cd@@V?$allocator@UGen_t_00770500_p24cd@@@_STL@@@_STL@@QAE@XZ"); (this->*u.call)(); }

	int m_00;
	int m_04;
	int m_08;
};

class Gen_uwm_0000b073
{
public:
	Gen_uwm_0000b073() : m_00(0), m_04(0), m_08(0) {}
	~Gen_uwm_0000b073();

	int m_00;
	int m_04;
	int m_08;
};

class Gen_uwm_0000b109
{
public:
	Gen_uwm_0000b109() : m_00(0), m_04(0), m_08(0) {}
	~Gen_uwm_0000b109();

	int m_00;
	int m_04;
	int m_08;
};

class RadiusDecal
{
public:
	RadiusDecal();
	~RadiusDecal();

	unsigned char m_data[0x10];
};

class RadiusDecalTemplate
{
public:
	RadiusDecalTemplate();
	~RadiusDecalTemplate();

	unsigned char m_data[0x34];
};

// The vector constructor callbacks at ILT 0x0003E94B and 0x00035972 reach the
// 13-byte default constructor at 0x00769710 and the vector release at 0x0076A8E0.
// Retail's thunk table confirms the second as the destructor of
// _STL::vector<W3DScriptedModelDraw::WeaponRecoilInfo>; the first keeps its address.
class WeaponRecoilInfoVectorRva00769710
{
public:
	__forceinline WeaponRecoilInfoVectorRva00769710() { union { void (*raw)(); void (WeaponRecoilInfoVectorRva00769710::*call)(); } u; u.raw = __identifier("?invoke@Rva00769710ByteOutForwarder@@QAEXXZ"); (this->*u.call)(); }
	__forceinline ~WeaponRecoilInfoVectorRva00769710() { union { void (*raw)(); void (WeaponRecoilInfoVectorRva00769710::*call)(); } u; u.raw = __identifier("??1?$_Vector_base@UGen_p12cd@@V?$allocator@UGen_p12cd@@@_STL@@@_STL@@QAE@XZ"); (this->*u.call)(); }

	void *m_start;
	void *m_finish;
	void *m_endOfStorage;
};

class BfmeZeroFields10
{
public:
	BfmeZeroFields10()
	{
		memset(this, 0, sizeof(*this));
	}

	int m_00;
	int m_04;
	int m_08;
	int m_0c;
	int m_10;
	int m_14;
	int m_18;
	int m_1c;
	int m_20;
	int m_24;
};

struct BfmeSlot
{
	BfmeSlot() : m_head(0) {}

	int m_head;
	int m_pad[6];
};

class Object;
class Drawable
{
public:
	const Matrix3D *getTransformMatrix() const;

	unsigned char m_data[0xfc];
	Object *m_object;
 Object *getObject() { return m_object; }
};

class Object
{
public:
	int getNightIndicatorColor() const;
	int getIndicatorColor() const;
};

class GlobalData
{
public:
	unsigned char m_data[0x218];
	int m_timeOfDay;
};

class GameLODManager
{
public:
	unsigned char m_data[0x16c4];
	int m_level;
};

extern unsigned int g_rva0075b2e0_value;
extern GlobalData *TheWritableGlobalData;
extern GameLODManager *TheGameLODManager;


class RenderObjClass;
struct Gen_t_00777e90_p32cd
{
 RenderObjClass *m_renderObject;
 std::string m_boneName;
 Vector3 m_rotate;
 int m_countdown;
};
typedef char verifiedFollowerSize[(sizeof(Gen_t_00777e90_p32cd)==32)?1:-1];

class W3DScriptedModelDraw : public Va01123D38PrimaryBase, public Va01123C68InterfaceBase
{
public:
	W3DScriptedModelDraw(Thing *, const ModuleData *);

	void *m_state10;
	void *m_state14;
	BfmeParticleSystemHandle m_particleHandle;
	int m_indicatorColor;
	int m_modelCondition;
	Bool m_hidden;
	Bool m_fullyObscuredByShroud;
	Bool m_isHidden;
	Bool m_hasShadow;
	Bool m_hasTerrainDecal;
	unsigned char m_pad31[3];
	void *m_renderObject;
	AsciiString m_modelName;
	void *m_shadow;
	void *m_terrainDecal;
	void *m_trackRenderObject;
	_STL::list<Rva00773360ParticleEntry> m_particleSystemIDs;
	Gen_uwm_00034329 m_member4c;
	Gen_uwm_00034329 m_member58;
	Bool m_ready;
	Bool m_ready2;
	Bool m_ready3;
	Bool m_ready4;
	int m_flag68;
	int m_field6c;
	float m_field70;
	int m_field74;
	float m_field78;
	float m_field7c;
	float m_field80;
	Bool m_field84;
	int m_field88;
	_STL::set<int> m_tree;
	AsciiString m_string98;
	int m_field9c;
	int m_lodResult;
	int m_lodResult2;
	int m_fielda8;
	WeaponRecoilInfoVectorRva00769710 m_recoil[4];
	BfmeSlot m_slots[3];
	std::vector<Gen_t_00777e90_p32cd> m_field130;
	std::vector<std::string> m_field13c;
	BfmeZeroFields10 m_zero148;
	Bool m_field170;
	Bool m_field171;
	Bool m_field172;
	Bool m_field173;
	int m_field174;
	RadiusDecal m_radiusDecal;
	RadiusDecalTemplate m_radiusDecalTemplate;
	RadiusDecal m_radiusDecal2;
	RadiusDecalTemplate m_radiusDecalTemplate2;
	AsciiString m_string200;
	AsciiString m_strings[2];
	int m_field20c;
	Bool m_field210;
	unsigned char m_pad211[3];
	int m_field214;
	int m_field218;
	int m_field21c;
	unsigned char m_pad220[0xc];
	int m_field22c;
	Bool m_field230;
	Bool m_field231;
	Bool m_field232;
	unsigned char m_pad233;
	Matrix3D m_matrix;
 float m_field264;
	int m_field268;
	float m_bounds[4];
	BFME_TABLE_SLOT( w3dModelDrawInterfaceAnchor, Rva0075B850, "?clientOnly_getRenderObjInfo@W3DModelDraw@@UBE_NPAUCoord3D@@PAMPAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot01, Rva0075B850, "?clientOnly_getRenderObjBoundBox@W3DModelDraw@@UBE_NPAVOBBoxClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, Rva0075B850, "?clientOnly_getRenderObjBoneTransform@W3DModelDraw@@UBE_NABVAsciiString@@PAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva0075B850, "?getPristineBonePositionsForConditionState@W3DModelDraw@@UBEHABV?$BitFlags@$0HF@@@PBDHPAUCoord3D@@PAVMatrix3D@@HPAH@Z" )
	BFME_TABLE_SLOT( tableSlot04, Rva0075B850, "?getCurrentBonePositions@W3DModelDraw@@UBEHPBDHPAUCoord3D@@PAVMatrix3D@@H@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva0075B850, "?getCurrentWorldspaceClientBonePositions@W3DModelDraw@@UBE_NPBDAAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, Rva0075B850, "?getProjectileLaunchOffset@Rva00775470ModelDraw@@UBE_NABV?$BitFlags@$0HF@@@W4WeaponSlotType@@HPAVMatrix3D@@W4WhichTurretType@@PAUCoord3D@@4@Z" )
	BFME_TABLE_SLOT( tableSlot07, Rva0075B850, "?body@Rva0075C890Body@@QAEXHHH@Z" )
	BFME_TABLE_SLOT( tableSlot08, Rva0075B850, "?invoke@Rva00751D70@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva0075B850, "?rva0076EB10@Rva0076EB50@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva0075B850, "?method@Rva0076EB50@@QAE?AVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva0075B850, "?describe@AnimationInfo0076EBE0@@QAEXHPAVAsciiString@@0@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva0075B850, "?get@Rva0075BD90@@QAEPAURva0075BD90Sub@@XZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva0075B850, "?getBlend@Rva0076EDA0Holder@@QAEXHPAURva0076EDA0Output@@0@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva0075B850, "?bfmeGo1028D@BfmeD1028@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot15, Rva0075B850, "?setup@Rva00764220@@QAEXHVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, Rva0075B850, "?apply@Rva0075C8A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot17, Rva0075B850, "?eraseId@Rva00769D00Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot18, Rva0075B850, "?m@Gen_00760600@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot19, Rva0075B850, "?rva0076B980@Rva0076B980ScriptedModelDraw@@QAEXABV?$BitFlags@$0BDA@@@_NH@Z" )
	BFME_TABLE_SLOT( tableSlot20, Rva0075B850, "?bfmeSetXP@BfmeOwnerXP@@QAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot21, Rva0075B850, "?handleWeaponFireFX@W3DScriptedModelDraw@@QAE_NW4WeaponSlotType@@HPBVFXList@@MPBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot22, Rva0075B850, "?bfmeCountNM@BfmeOwnerNM@@QAEHH@Z" )
	BFME_TABLE_SLOT( tableSlot23, Rva0075B850, "?setSelectable@W3DModelDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot24, Rva0075B850, "?setAnimationLoopDuration@W3DModelDraw@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot25, Rva0075B850, "?dispatch@Rva0075C7B0VirtualSlot25DispatchThunk@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot26, Rva0075B850, "?rva00762F40@W3DModelDraw@@UAE_N_N@Z" )
	BFME_TABLE_SLOT( tableSlot27, Rva0075B850, "?setPauseAnimation@W3DModelDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot28, Rva0075B850, "?method@BfmeRva64290@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot29, Rva0075B850, "?m@Gen_00764700@@QAEXPAUBfmeParamD64700@@@Z" )
	BFME_TABLE_SLOT( tableSlot30, Rva0075B850, "?update@SubObjectVisibility00775C70@@QAEXABVAsciiString@@_N1MM@Z" )
	BFME_TABLE_SLOT( tableSlot31, Rva0075B850, "?rva00777D10@Rva00777B50Owner@@UAEXVAsciiString@@_NH@Z" )
	BFME_TABLE_SLOT( tableSlot32, Rva0075B850, "?method@Rva00767B30@@QAEHPAX@Z" )
	BFME_TABLE_SLOT( tableSlot33, Rva0075B850, "?method@Rva00767C70@@QAEHPAX@Z" )
	BFME_TABLE_SLOT( tableSlot34, Rva0075B850, "?method@Rva007638E0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot35, Rva0075B850, "?method@Gen_007639E0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot36, Rva0075B850, "?forwardString@Rva00769B60Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z" )
	BFME_TABLE_SLOT( tableSlot37, Rva0075B850, "?forwardString@Rva00769C30Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z" )
	BFME_TABLE_SLOT( tableSlot38, Rva0075B850, "?bfmeFetchVSM@BfmeIterVSM@@QAEDHPAUBfmeEntVSM@@@Z" )
	BFME_TABLE_SLOT( tableSlot39, Rva0075B850, "?bfmePrevAAJ@BfmeViewAAJ@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot40, Rva0075B850, "?advanceRecord@Rva0076BE90Cursor@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot41, Rva0075B850, "?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z" )
public:
	BFME_TABLE_SLOT( drawableModuleSlot01, DrawableModule, "?bfmeGo1058E@BfmeE1058@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot02, DrawableModule, "?name@Rva007739E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot03, DrawableModule, "?rva00776AC0@Rva00776AC0Owner@@QAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot04, DrawableModule, "?getModuleNameKey@W3DScriptedModelDraw@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot05, DrawableModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot06, DrawableModule, "?onDrawableBoundToObject@W3DScriptedModelDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot07, DrawableModule, "?go@Rva0076EFE0@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot08, DrawableModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot09, DrawableModule, "?method@Rva0077B3F0@@QAEXPBVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot10, DrawableModule, "?bfmeSetOn@Gen_0075B930@@QAEX_N@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot11, DrawableModule, "?reset@Rva0075B910Object@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot12, DrawableModule, "?allocateShadows@W3DModelDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot13, DrawableModule, "?update@Rva007647D0@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot14, DrawableModule, "?setHidden@W3DModelDraw@@QAEXE@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot15, DrawableModule, "?get@Rva0075B900ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot16, DrawableModule, "?rva007633A0@W3DModelDraw@@UAEXPAURva007633A0Input@@@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot17, DrawableModule, "?setTerrainDecal@W3DModelDraw@@UAEXW4TerrainDecalType@@@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot18, DrawableModule, "?bfmeSetPair@Gen_0075BDB0@@QAEXHH@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot19, DrawableModule, "?setTerrainDecalOpacity@W3DModelDraw@@UAEXM@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot20, DrawableModule, "?rva0076B6E0@Rva0076B6E0View@@QAEXPBVRadiusDecalTemplate@@@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot21, DrawableModule, "?invoke@Rva0075BE00@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot22, DrawableModule, "?bfmeGoSQA@BfmeThingSQA@@QAEXHH@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot23, DrawableModule, "?bfmeForward@Gen_0075BE40@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot24, DrawableModule, "?rva0075BE60@Rva0075BE60@@UAEXIH@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot25, DrawableModule, "?method@Rva0075BF20@@UAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot26, DrawableModule, "?apply@Rva0075BF30Forwarder@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot27, DrawableModule, "?bfmeGoDBD@BfmeThingDBD@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot28, DrawableModule, "?bfmeSet@Gen_0075BFB0@@QAEXH@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot29, DrawableModule, "?bfmeGo928C@BfmeThing928C@@QAEXPAUBfmeArg928C@@@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot30, DrawableModule, "?bfmeSendZF@BfmeOwnerZF@@QAEXPAX00@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot31, DrawableModule, "?invoke@Rva0075C040@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot32, DrawableModule, "?setFullyObscuredByShroud@W3DModelDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot33, DrawableModule, "?rva0077AB30@W3DModelDraw@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot34, DrawableModule, "?bfmeAskHS@BfmeThingHS@@QAEHXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot35, DrawableModule, "?reactToTransformChange@W3DModelDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot36, DrawableModule, "?dup_00751d60@@YAXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot37, DrawableModule, "?rva007500D0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot38, DrawableModule, "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot39, DrawableModule, "?value@Rva00751D90@@QBEPAXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot40, DrawableModule, "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot41, DrawableModule, "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot42, DrawableModule, "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot43, DrawableModule, "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot44, DrawableModule, "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot45, DrawableModule, "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot46, DrawableModule, "?m@Gen_00751db0@@QAEHXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot47, DrawableModule, "?bfmeHeightZC@BfmeHostZC@@QAEMXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot48, DrawableModule, "?bfmeGoVGF@BfmeThingVGF@@QAEXPBD@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot49, DrawableModule, "?bfmeGoVGG@BfmeThingVGF@@QAEXPBDH@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot50, DrawableModule, "?hasText@Rva007609B0@@QBE_NXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot51, DrawableModule, "?setHeld@Gen0075C1C0@@QAEXPAVRva0091FC90Reference@@@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot52, DrawableModule, "?bfmeApplyEW@BfmeOwnerEW@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot53, DrawableModule, "?rva00767FB0@W3DModelDraw@@UAEXPAVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot54, DrawableModule, "?bfmeGoTND@BfmeThingTND@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot55, DrawableModule, "?set@Rva00751DD0ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot56, DrawableModule, "?set@Rva00751D80ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot57, DrawableModule, "?bfmeForward@Gen_00751D50@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot58, DrawableModule, "?update@Rva0076BF20AnimationUpdate@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot59, DrawableModule, "?rva0075CC80@Rva0075CC80Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot60, DrawableModule, "?invoke@Rva00751DC0@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot61, DrawableModule, "?rva00778590@W3DModelDraw@@UAE_NPBUModelConditionInfo@@_N0@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot62, DrawableModule, "?Rva00758D80@@YAHXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot63, DrawableModule, "?bfmeGo1028B@@YGXH@Z" )
};

typedef char W3DScriptedModelDraw_size_check
	[(sizeof(W3DScriptedModelDraw) == 0x27c) ? 1 : -1];
typedef char W3DScriptedModelDraw_handle_check
	[(offsetof(W3DScriptedModelDraw, m_particleHandle) == 0x18) ? 1 : -1];
typedef char W3DScriptedModelDraw_list_check
	[(offsetof(W3DScriptedModelDraw, m_particleSystemIDs) == 0x48) ? 1 : -1];
typedef char W3DScriptedModelDraw_tree_check
	[(offsetof(W3DScriptedModelDraw, m_tree) == 0x8c) ? 1 : -1];
typedef char W3DScriptedModelDraw_recoil_check
	[(offsetof(W3DScriptedModelDraw, m_recoil) == 0xac) ? 1 : -1];
typedef char W3DScriptedModelDraw_decal_check
	[(offsetof(W3DScriptedModelDraw, m_radiusDecal) == 0x178) ? 1 : -1];
typedef char W3DScriptedModelDraw_strings_check
	[(offsetof(W3DScriptedModelDraw, m_string200) == 0x200) ? 1 : -1];
typedef char W3DScriptedModelDraw_string_array_check
	[(offsetof(W3DScriptedModelDraw, m_strings) == 0x204) ? 1 : -1];
typedef char W3DScriptedModelDraw_zero_packet_check
	[(offsetof(W3DScriptedModelDraw, m_zero148) == 0x148) ? 1 : -1];

// ??0W3DScriptedModelDraw@@QAE@PAVThing@@PBVModuleData@@@Z
W3DScriptedModelDraw::W3DScriptedModelDraw(Thing *thing,
	const ModuleData *moduleData)
	: Va01123D38PrimaryBase(thing, moduleData)
	, m_particleHandle()
	, m_particleSystemIDs()
	, m_member4c()
	, m_member58()
	, m_tree()
	, m_string98()
	, m_recoil()
	, m_slots()
	, m_field130()
	, m_field13c()
	, m_zero148()
	, m_radiusDecal()
	, m_radiusDecalTemplate()
	, m_radiusDecal2()
	, m_radiusDecalTemplate2()
	, m_string200()
	, m_strings()
{
	m_flag68 = 1;
	m_ready = true;
	m_ready2 = false;
	m_state14 = 0;
	m_state10 = 0;
	m_indicatorColor = 0;
	m_renderObject = 0;
	m_modelName.StringBase<char>::set("", 0);
	m_shadow = 0;
	m_isHidden = true;
	m_hasShadow = false;
	m_hasTerrainDecal = false;
	m_terrainDecal = 0;
	m_trackRenderObject = 0;
	m_modelCondition = -1;
	m_hidden = false;
	m_fullyObscuredByShroud = false;
	m_field9c = ~g_rva0075b2e0_value;
	m_field84 = true;
	m_field88 = 0;
	m_field170 = false;
	m_field171 = false;
	m_field172 = false;
	m_field6c = 0;
	m_field74 = 0;
	m_field78 = 1.0f;
	m_field7c = 1.0f;
	m_field80 = 1.0f;
	m_field70 = 0.0f;
	m_lodResult = 0;
	m_lodResult2 = 0;
	*((unsigned char *)this + 0x1fc) = 1;
	m_field230 = false;
	m_field231 = true;
	m_field232 = false;
	m_fielda8 = 5;
	m_string200.clear();
	for (int i = 0; i < 2; ++i)
		m_strings[i].clear();

	Drawable *drawable = *(Drawable **)((unsigned char *)this + 8);
	m_field20c = 0;
	m_field22c = 0;
	m_bounds[0] = -9999.0f;
	m_bounds[1] = -9999.0f;
	m_bounds[2] = -9999.0f;
	m_bounds[3] = -9999.0f;

	Object *object = drawable ? drawable->getObject() : 0;
	if (object)
	{
		if (TheWritableGlobalData->m_timeOfDay == 4)
			m_indicatorColor = object->getNightIndicatorColor();
		else
			m_indicatorColor = object->getIndicatorColor();
	}

	m_field173 = false;
	m_field174 = 0;
	*(int *)((unsigned char *)this + 0x1b8) = -1;
	if (*(ModuleData **)((unsigned char *)this + 4) && drawable)
	{
		unsigned char *module = *(unsigned char **)((unsigned char *)this + 4);
		unsigned char *draw = (unsigned char *)drawable;
		draw[0xe4] = module[0x10d];
		*(int *)(draw + 0xe8) = *(int *)(module + 0x110);
		*(int *)(draw + 0xec) = *(int *)(module + 0x114);
	}
	m_field210 = false;
	m_field214 = 0;
	m_field218 = 0;
	m_field21c = 0;

	if (drawable)
		m_matrix = *drawable->getTransformMatrix();
	else
		m_matrix.Make_Identity();
	m_field264 = 1.0f;
	m_field268 = -1;

	// The level is unsigned, so the lower bound never fails; dropping the check
	// changes how the whole constructor is compiled.
	unsigned int level = TheGameLODManager->m_level;
	if (level >= 0)
	{
		int r;
		switch (level)
		{
		case 0:
		case 1:
			r = 2;
			break;
		case 2:
			r = 1;
			break;
		case 3:
		case 4:
			r = 0;
			break;
		default:
			r = 0;
			break;
		}
		m_lodResult = r;
	}
}
