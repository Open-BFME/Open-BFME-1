// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// W3DModelDraw::~W3DModelDraw, retail 0x0077B090 (682 bytes).
//
// Zero Hour's body (unbind the tread tracks, drop the render object) plus what
// BFME added: particle, bone-follower and barrel cleanup, two shadows, the
// footprint the template keeps clear on the terrain, and a radius decal.
// Members and callees whose names are not proven carry their address.

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?clientOnly_getRenderObjInfo@W3DModelDraw@@UBE_NPAUCoord3D@@PAMPAVMatrix3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001139d0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0074FF70Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva0074FF80@DrawModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setHidden@DrawModule@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0074ffa0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva0074FFC0@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva0074FFB0@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?noop@Rva0074FFD0Object@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?rva0074FFE0@DrawModule@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?rva0074FFF0@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750000@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?callTwo@Rva00750010@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750020@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750030@DrawModule@@UAEXII@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750040@DrawModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00750050@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750060@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750070@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?noop@Rva00750080Owner@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750090@DrawModule@@UAEXIII@Z" )() throw( ... );
extern "C" void __identifier( "?rva007500A0@DrawModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva007500B0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva007500C0@DrawModule@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva007500D0@DrawModule@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?rva00750160@DrawModule@@UAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00750170GetFloat@@YAMXZ" )() throw( ... );
extern "C" void __identifier( "?rva00750180@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750190@DrawModule@@UAEXII@Z" )() throw( ... );
extern "C" void __identifier( "?rva007501A0@DrawModule@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva007501B0Ret4@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva007501C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva007501D0@DrawModule@@QAEXII@Z" )() throw( ... );
extern "C" void __identifier( "?rva007501E0@DrawModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva007501F0@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750200@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750210@DrawModule@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1058E@BfmeE1058@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva007739E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?rva00776AC0@Rva00776AC0Owner@@QAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@W3DScriptedModelDraw@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onDrawableBoundToObject@W3DScriptedModelDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva0076EFE0@@QAEXXZ" )() throw( ... );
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
extern "C" void __identifier( "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00751D90@@QBEPAXXZ" )() throw( ... );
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

extern "C" void __identifier("?advanceRecord@Rva0076BE90Cursor@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva0075C8A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeCountNM@BfmeOwnerNM@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?bfmeFetchVSM@BfmeIterVSM@@QAEDHPAUBfmeEntVSM@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1028D@BfmeD1028@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?bfmePrevAAJ@BfmeViewAAJ@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSetXP@BfmeOwnerXP@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?body@Rva0075C890Body@@QAEXHHH@Z")() throw(...);
extern "C" void __identifier("?clientOnly_getRenderObjBoneTransform@W3DModelDraw@@UBE_NABVAsciiString@@PAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?clientOnly_getRenderObjBoundBox@W3DModelDraw@@UBE_NPAVOBBoxClass@@@Z")() throw(...);
extern "C" void __identifier("?describe@AnimationInfo0076EBE0@@QAEXHPAVAsciiString@@0@Z")() throw(...);
extern "C" void __identifier("?dispatch@Rva0075C7B0VirtualSlot25DispatchThunk@@QAEXXZ")() throw(...);
extern "C" void __identifier("?eraseId@Rva00769D00Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("?forwardString@Rva00769B60Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z")() throw(...);
extern "C" void __identifier("?forwardString@Rva00769C30Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z")() throw(...);
extern "C" void __identifier("?get@Rva0075BD90@@QAEPAURva0075BD90Sub@@XZ")() throw(...);
extern "C" void __identifier("?getBlend@Rva0076EDA0Holder@@QAEXHPAURva0076EDA0Output@@0@Z")() throw(...);
extern "C" void __identifier("?getCurrentBonePositions@W3DModelDraw@@UBEHPBDHPAUCoord3D@@PAVMatrix3D@@H@Z")() throw(...);
extern "C" void __identifier("?getCurrentWorldspaceClientBonePositions@W3DModelDraw@@UBE_NPBDAAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?getPristineBonePositionsForConditionState@W3DModelDraw@@UBEHABV?$BitFlags@$0HF@@@PBDHPAUCoord3D@@PAVMatrix3D@@HPAH@Z")() throw(...);
extern "C" void __identifier("?getProjectileLaunchOffset@Rva00775470ModelDraw@@UBE_NABV?$BitFlags@$0HF@@@W4WeaponSlotType@@HPAVMatrix3D@@W4WhichTurretType@@PAUCoord3D@@4@Z")() throw(...);
extern "C" void __identifier("?handleWeaponFireFX@W3DScriptedModelDraw@@QAE_NW4WeaponSlotType@@HPBVFXList@@MPBUCoord3D@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00751D70@@QAEXHH@Z")() throw(...);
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

typedef bool Bool;
typedef float Real;
typedef int Int;

struct Coord3D;
struct ICoord2D;
struct Rva0072EB40Obj;

#include "ascii_string.h"

namespace _STL
{
template <class T> class allocator;
template <class T> struct less;
template <class T> struct _Identity;

template <class T, class A> class vector
{
public:
	~vector();
	T *erase( T *first, T *last );
	T *begin() { return m_start; }
	T *end() { return m_finish; }
	void clear() { erase( begin(), end() ); }

private:
	T *m_start;
	T *m_finish;
	T *m_endOfStorage;
};

template <class K, class V, class KoV, class C, class A> class _Rb_tree
{
public:
	~_Rb_tree();

private:
	void *m_header;
	unsigned m_count;
	unsigned m_compare;
};

template <bool threads, int inst> class __node_alloc
{
public:
	static void deallocate( void *p, unsigned bytes )
	{
		if (p)
			_M_deallocate( p, bytes );
	}

private:
	static void __cdecl _M_deallocate( void *p, unsigned bytes );
};

template <class T, class A> class _List_base
{
public:
	~_List_base()
	{
		clear();
		__node_alloc<true, 0>::deallocate( m_node, 0x1c );
	}
	void clear();

private:
	void *m_node;
};
}

// Element types of the containers, named after the matched container bodies.
struct Rva007715B0Element;
struct Gen_t_00770500_p24cd;
struct Gen_t_007684f0_k4;
struct Z1Elem0076AE50;

typedef _STL::vector<ICoord2D, _STL::allocator<ICoord2D> > BoneList;
typedef _STL::vector<BoneList, _STL::allocator<BoneList> > BoneListVector;

// Destructor 0x007556A0; clear() goes through the shared erase at 0x00755E10.
class BfmeDtorMemberB
{
public:
	~BfmeDtorMemberB();
	void clear() { ((BoneListVector *)this)->clear(); }

private:
	void *m_start;
	void *m_finish;
	void *m_endOfStorage;
};

class Rva0076A8E0Vector
{
public:
	~Rva0076A8E0Vector();

private:
	void *m_start;
	void *m_finish;
	void *m_endOfStorage;
};

#include "../../../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class RadiusDecal
{
public:
	~RadiusDecal();
	void clear();

private:
	void *m_template;
	void *m_decal;
	Bool m_empty;
	Int m_0c;
};

class RadiusDecalTemplate
{
	AsciiString m_name;
	AsciiString m_texture;
	unsigned char m_pad08[0x2c];
};

class RenderObjClass
{
public:
	virtual void Delete_This();
#define PAD(n) virtual void pad##n();
#define PAD10(n) PAD(n##0) PAD(n##1) PAD(n##2) PAD(n##3) PAD(n##4) PAD(n##5) PAD(n##6) PAD(n##7) PAD(n##8) PAD(n##9)
	PAD(1) PAD(2) PAD(3) PAD(4) PAD(5) PAD(6) PAD(7) PAD(8) PAD(9)
	PAD10(1) PAD10(2) PAD10(3) PAD10(4) PAD10(5) PAD10(6) PAD10(7) PAD10(8) PAD10(9) PAD10(10) PAD10(11)
	PAD(120) PAD(121)
	virtual Bool Is_In_Scene();		// slot 0x1E8

	void Release_Ref()
	{
		NumRefs--;
		if (NumRefs == 0)
			Delete_This();
	}

private:
	Int NumRefs;
};

class SceneClass
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void Remove_Render_Object( RenderObjClass *obj );
};

extern "C" SceneClass *__identifier("?m_3DScene@W3DDisplay@@2PAVRTS3DScene@@A");
class W3DDisplay
{
public:
	static SceneClass *m_3DScene;
};

class Shadow
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void release();
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
};

class ThingTemplate
{
public:
	const ThingTemplate *getFinalOverride() const
	{
		return m_nextOverride ? (const ThingTemplate *)m_nextOverride->getFinalOverride() : this;
	}

	void *m_vtable;
	const Overridable *m_nextOverride;
	unsigned char m_pad08[0x398];
	Real m_removeTerrainRadius;		// +0x3A0
};

class Drawable
{
public:
	const Coord3D *getPosition() const;
	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *t = m_template;
		return t ? t->getFinalOverride() : 0;
	}

private:
	void *m_vtable;
	const ThingTemplate *m_template;
};

class BFMERopeDrawableGetPositionShim
{
public:
	const Coord3D *get() const;
};

class WorldHeightMap
{
public:
	void rva0074B480( const Coord3D *center, Real radius, Bool clear );
};

class BaseHeightMapRenderObjClass;
struct TerrainMapView
{
	unsigned char m_pad[0x2ff4];
	WorldHeightMap *m_map;
};
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;
inline WorldHeightMap *getTerrainMap() { return ((TerrainMapView *)TheTerrainRenderObject)->m_map; }

class TerrainTracksRenderObjClassSystem;
extern TerrainTracksRenderObjClassSystem *TheTerrainTracksRenderObjClassSystem;

class Rva0072EB40
{
public:
	void set( Rva0072EB40Obj *obj );
};

class Cleanup0076B550
{
public:
	void stopParticles( Bool now );
};

class BfmeHostYB
{
public:
	void bfmeResetYB( Int slot );
};

class Rva0002B8C8TailBase
{
public:
	virtual ~Rva0002B8C8TailBase();

private:
	const void *m_moduleData;
public:
	BFME_TABLE_BASE
	virtual void rva0002B8C8TailBaseSlot01() = 0;
	virtual void rva0002B8C8TailBaseSlot02() = 0;
	virtual void rva0002B8C8TailBaseSlot03() = 0;
	virtual void rva0002B8C8TailBaseSlot04() = 0;
	virtual void rva0002B8C8TailBaseSlot05() = 0;
	virtual void rva0002B8C8TailBaseSlot06() = 0;
	virtual void rva0002B8C8TailBaseSlot07() = 0;
	virtual void rva0002B8C8TailBaseSlot08() = 0;
	virtual void rva0002B8C8TailBaseSlot09() = 0;
	virtual void rva0002B8C8TailBaseSlot10() = 0;
	virtual void rva0002B8C8TailBaseSlot11() = 0;
	virtual void rva0002B8C8TailBaseSlot12() = 0;
	virtual void rva0002B8C8TailBaseSlot13() = 0;
	virtual void rva0002B8C8TailBaseSlot14() = 0;
	virtual void rva0002B8C8TailBaseSlot15() = 0;
	virtual void rva0002B8C8TailBaseSlot16() = 0;
	virtual void rva0002B8C8TailBaseSlot17() = 0;
	virtual void rva0002B8C8TailBaseSlot18() = 0;
	virtual void rva0002B8C8TailBaseSlot19() = 0;
	virtual void rva0002B8C8TailBaseSlot20() = 0;
	virtual void rva0002B8C8TailBaseSlot21() = 0;
	virtual void rva0002B8C8TailBaseSlot22() = 0;
	virtual void rva0002B8C8TailBaseSlot23() = 0;
	virtual void rva0002B8C8TailBaseSlot24() = 0;
	virtual void rva0002B8C8TailBaseSlot25() = 0;
	virtual void rva0002B8C8TailBaseSlot26() = 0;
	virtual void rva0002B8C8TailBaseSlot27() = 0;
	virtual void rva0002B8C8TailBaseSlot28() = 0;
	virtual void rva0002B8C8TailBaseSlot29() = 0;
	virtual void rva0002B8C8TailBaseSlot30() = 0;
	virtual void rva0002B8C8TailBaseSlot31() = 0;
	virtual void rva0002B8C8TailBaseSlot32() = 0;
	virtual void rva0002B8C8TailBaseSlot33() = 0;
	virtual void rva0002B8C8TailBaseSlot34() = 0;
	virtual void rva0002B8C8TailBaseSlot35() = 0;
	virtual void rva0002B8C8TailBaseSlot36() = 0;
	virtual void rva0002B8C8TailBaseSlot37() = 0;
	virtual void rva0002B8C8TailBaseSlot38() = 0;
	virtual void rva0002B8C8TailBaseSlot39() = 0;
	virtual void rva0002B8C8TailBaseSlot40() = 0;
	virtual void rva0002B8C8TailBaseSlot41() = 0;
	virtual void rva0002B8C8TailBaseSlot42() = 0;
	virtual void rva0002B8C8TailBaseSlot43() = 0;
	virtual void rva0002B8C8TailBaseSlot44() = 0;
	virtual void rva0002B8C8TailBaseSlot45() = 0;
	virtual void rva0002B8C8TailBaseSlot46() = 0;
	virtual void rva0002B8C8TailBaseSlot47() = 0;
	virtual void rva0002B8C8TailBaseSlot48() = 0;
	virtual void rva0002B8C8TailBaseSlot49() = 0;
	virtual void rva0002B8C8TailBaseSlot50() = 0;
	virtual void rva0002B8C8TailBaseSlot51() = 0;
	virtual void rva0002B8C8TailBaseSlot52() = 0;
	virtual void rva0002B8C8TailBaseSlot53() = 0;
	virtual void rva0002B8C8TailBaseSlot54() = 0;
	virtual void rva0002B8C8TailBaseSlot55() = 0;
	virtual void rva0002B8C8TailBaseSlot56() = 0;
	virtual void rva0002B8C8TailBaseSlot57() = 0;
	virtual void rva0002B8C8TailBaseSlot58() = 0;
};

class DrawModule : public Rva0002B8C8TailBase
{
public:
	virtual ~DrawModule() {}

protected:
	Drawable *getDrawable() const { return m_drawable; }

private:
	Drawable *m_drawable;
public:
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot01, Rva0002B8C8TailBase, "?m@Gen_001139d0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot02, Rva0002B8C8TailBase, "?name@Rva0074FF70Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot03, Rva0002B8C8TailBase, "?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot05, Rva0002B8C8TailBase, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot06, Rva0002B8C8TailBase, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot07, Rva0002B8C8TailBase, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot08, Rva0002B8C8TailBase, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot13, Rva0002B8C8TailBase, "?rva0074FF80@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot14, Rva0002B8C8TailBase, "?setHidden@DrawModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot15, Rva0002B8C8TailBase, "?m@Gen_0074ffa0@@QAE_NXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot16, Rva0002B8C8TailBase, "?rva0074FFC0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot17, Rva0002B8C8TailBase, "?rva0074FFB0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot18, Rva0002B8C8TailBase, "?noop@Rva0074FFD0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot19, Rva0002B8C8TailBase, "?rva0074FFE0@DrawModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot20, Rva0002B8C8TailBase, "?rva0074FFF0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot21, Rva0002B8C8TailBase, "?rva00750000@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot22, Rva0002B8C8TailBase, "?callTwo@Rva00750010@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot23, Rva0002B8C8TailBase, "?rva00750020@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot24, Rva0002B8C8TailBase, "?rva00750030@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot25, Rva0002B8C8TailBase, "?rva00750040@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot26, Rva0002B8C8TailBase, "?rva00750050@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot27, Rva0002B8C8TailBase, "?rva00750060@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot28, Rva0002B8C8TailBase, "?rva00750070@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot29, Rva0002B8C8TailBase, "?noop@Rva00750080Owner@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot30, Rva0002B8C8TailBase, "?rva00750090@DrawModule@@UAEXIII@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot31, Rva0002B8C8TailBase, "?rva007500A0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot33, Rva0002B8C8TailBase, "?Rva007500B0@@YAXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot34, Rva0002B8C8TailBase, "?rva007500C0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot37, Rva0002B8C8TailBase, "?rva007500D0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot38, Rva0002B8C8TailBase, "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot39, Rva0002B8C8TailBase, "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot40, Rva0002B8C8TailBase, "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot41, Rva0002B8C8TailBase, "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot42, Rva0002B8C8TailBase, "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot43, Rva0002B8C8TailBase, "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot44, Rva0002B8C8TailBase, "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot45, Rva0002B8C8TailBase, "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot46, Rva0002B8C8TailBase, "?rva00750160@DrawModule@@UAEPAXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot47, Rva0002B8C8TailBase, "?Rva00750170GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot48, Rva0002B8C8TailBase, "?rva00750180@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot49, Rva0002B8C8TailBase, "?rva00750190@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot50, Rva0002B8C8TailBase, "?rva007501A0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot51, Rva0002B8C8TailBase, "?Rva007501B0Ret4@@YGXH@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot52, Rva0002B8C8TailBase, "?Rva007501C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot53, Rva0002B8C8TailBase, "?rva007501D0@DrawModule@@QAEXII@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot54, Rva0002B8C8TailBase, "?rva007501E0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot55, Rva0002B8C8TailBase, "?rva007501F0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot56, Rva0002B8C8TailBase, "?rva00750200@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot57, Rva0002B8C8TailBase, "?rva00750210@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot58, Rva0002B8C8TailBase, "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )
};

// The ledger owns neither of the two tables this class installs, and their
// symbols are spelled after the base each belongs to, so both bases carry the
// address of the table: 0x01123D38 at +0 and 0x01123C68 at +0x0C.
class __declspec(novtable) Rva01123D38Module : public DrawModule
{
};

class Rva01123C68Interface
{
public:
	virtual void slot00() = 0;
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
	virtual void tableSlot29() = 0;
	virtual void tableSlot30() = 0;
	virtual void tableSlot31() = 0;
	virtual void tableSlot32() = 0;
	virtual void tableSlot33() = 0;
	virtual void tableSlot34() = 0;
	virtual void tableSlot35() = 0;
	virtual void tableSlot36() = 0;
	virtual void tableSlot37() = 0;
	virtual void tableSlot38() = 0;
	virtual void tableSlot39() = 0;
	virtual void tableSlot40() = 0;
	virtual void tableSlot41() = 0;
};

class W3DModelDraw : public Rva01123D38Module, public Rva01123C68Interface
{
public:
	void rva0077AB30();

protected:
	virtual ~W3DModelDraw();

private:
	unsigned char m_pad10[8];
	TrackingPtr<FXParticleSystem::ParticleSystem> m_18;
	unsigned char m_pad24[0x10];
	RenderObjClass *m_renderObject;			// +0x34
	AsciiString m_38;
	Shadow *m_shadow;						// +0x3C
	Shadow *m_shadow2;						// +0x40
	Rva0072EB40Obj *m_trackRenderObject;	// +0x44
	_STL::_List_base<Z1Elem0076AE50, _STL::allocator<Z1Elem0076AE50> > m_particles;
	_STL::vector<Gen_t_00770500_p24cd, _STL::allocator<Gen_t_00770500_p24cd> > m_4c;
	_STL::vector<Gen_t_00770500_p24cd, _STL::allocator<Gen_t_00770500_p24cd> > m_58;
	unsigned char m_pad64;
	Bool m_65;
	unsigned char m_pad66[0x26];
	_STL::_Rb_tree<Gen_t_007684f0_k4, Gen_t_007684f0_k4, _STL::_Identity<Gen_t_007684f0_k4>,
		_STL::less<Gen_t_007684f0_k4>, _STL::allocator<Gen_t_007684f0_k4> > m_8c;
	AsciiString m_98;
	unsigned char m_pad9c[0x10];
	Rva0076A8E0Vector m_ac[4];
	unsigned char m_padDc[0x54];
	_STL::vector<Rva007715B0Element, _STL::allocator<Rva007715B0Element> > m_130;
	BfmeDtorMemberB m_13c;
	unsigned char m_pad148[0x30];
	RadiusDecal m_178;
	RadiusDecalTemplate m_188;
	RadiusDecal m_1bc;
	RadiusDecalTemplate m_1cc;
	AsciiString m_200;
	AsciiString m_204[2];
public:
	BFME_TABLE_SLOT( slot00, Rva01123C68Interface, "?clientOnly_getRenderObjInfo@W3DModelDraw@@UBE_NPAUCoord3D@@PAMPAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot01, Rva01123C68Interface, "?clientOnly_getRenderObjBoundBox@W3DModelDraw@@UBE_NPAVOBBoxClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, Rva01123C68Interface, "?clientOnly_getRenderObjBoneTransform@W3DModelDraw@@UBE_NABVAsciiString@@PAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva01123C68Interface, "?getPristineBonePositionsForConditionState@W3DModelDraw@@UBEHABV?$BitFlags@$0HF@@@PBDHPAUCoord3D@@PAVMatrix3D@@HPAH@Z" )
	BFME_TABLE_SLOT( tableSlot04, Rva01123C68Interface, "?getCurrentBonePositions@W3DModelDraw@@UBEHPBDHPAUCoord3D@@PAVMatrix3D@@H@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva01123C68Interface, "?getCurrentWorldspaceClientBonePositions@W3DModelDraw@@UBE_NPBDAAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, Rva01123C68Interface, "?getProjectileLaunchOffset@Rva00775470ModelDraw@@UBE_NABV?$BitFlags@$0HF@@@W4WeaponSlotType@@HPAVMatrix3D@@W4WhichTurretType@@PAUCoord3D@@4@Z" )
	BFME_TABLE_SLOT( tableSlot07, Rva01123C68Interface, "?body@Rva0075C890Body@@QAEXHHH@Z" )
	BFME_TABLE_SLOT( tableSlot08, Rva01123C68Interface, "?invoke@Rva00751D70@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva01123C68Interface, "?rva0076EB10@Rva0076EB50@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva01123C68Interface, "?method@Rva0076EB50@@QAE?AVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva01123C68Interface, "?describe@AnimationInfo0076EBE0@@QAEXHPAVAsciiString@@0@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva01123C68Interface, "?get@Rva0075BD90@@QAEPAURva0075BD90Sub@@XZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva01123C68Interface, "?getBlend@Rva0076EDA0Holder@@QAEXHPAURva0076EDA0Output@@0@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva01123C68Interface, "?bfmeGo1028D@BfmeD1028@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot15, Rva01123C68Interface, "?setup@Rva00764220@@QAEXHVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, Rva01123C68Interface, "?apply@Rva0075C8A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot17, Rva01123C68Interface, "?eraseId@Rva00769D00Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot18, Rva01123C68Interface, "?m@Gen_00760600@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot19, Rva01123C68Interface, "?rva0076B980@Rva0076B980ScriptedModelDraw@@QAEXABV?$BitFlags@$0BDA@@@_NH@Z" )
	BFME_TABLE_SLOT( tableSlot20, Rva01123C68Interface, "?bfmeSetXP@BfmeOwnerXP@@QAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot21, Rva01123C68Interface, "?handleWeaponFireFX@W3DScriptedModelDraw@@QAE_NW4WeaponSlotType@@HPBVFXList@@MPBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot22, Rva01123C68Interface, "?bfmeCountNM@BfmeOwnerNM@@QAEHH@Z" )
	BFME_TABLE_SLOT( tableSlot23, Rva01123C68Interface, "?setSelectable@W3DModelDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot24, Rva01123C68Interface, "?setAnimationLoopDuration@W3DModelDraw@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot25, Rva01123C68Interface, "?dispatch@Rva0075C7B0VirtualSlot25DispatchThunk@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot26, Rva01123C68Interface, "?rva00762F40@W3DModelDraw@@UAE_N_N@Z" )
	BFME_TABLE_SLOT( tableSlot27, Rva01123C68Interface, "?setPauseAnimation@W3DModelDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot28, Rva01123C68Interface, "?method@BfmeRva64290@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot29, Rva01123C68Interface, "?m@Gen_00764700@@QAEXPAUBfmeParamD64700@@@Z" )
	BFME_TABLE_SLOT( tableSlot30, Rva01123C68Interface, "?update@SubObjectVisibility00775C70@@QAEXABVAsciiString@@_N1MM@Z" )
	BFME_TABLE_SLOT( tableSlot31, Rva01123C68Interface, "?rva00777D10@Rva00777B50Owner@@UAEXVAsciiString@@_NH@Z" )
	BFME_TABLE_SLOT( tableSlot32, Rva01123C68Interface, "?method@Rva00767B30@@QAEHPAX@Z" )
	BFME_TABLE_SLOT( tableSlot33, Rva01123C68Interface, "?method@Rva00767C70@@QAEHPAX@Z" )
	BFME_TABLE_SLOT( tableSlot34, Rva01123C68Interface, "?method@Rva007638E0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot35, Rva01123C68Interface, "?method@Gen_007639E0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot36, Rva01123C68Interface, "?forwardString@Rva00769B60Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z" )
	BFME_TABLE_SLOT( tableSlot37, Rva01123C68Interface, "?forwardString@Rva00769C30Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z" )
	BFME_TABLE_SLOT( tableSlot38, Rva01123C68Interface, "?bfmeFetchVSM@BfmeIterVSM@@QAEDHPAUBfmeEntVSM@@@Z" )
	BFME_TABLE_SLOT( tableSlot39, Rva01123C68Interface, "?bfmePrevAAJ@BfmeViewAAJ@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot40, Rva01123C68Interface, "?advanceRecord@Rva0076BE90Cursor@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot41, Rva01123C68Interface, "?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z" )
public:
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot01, Rva0002B8C8TailBase, "?bfmeGo1058E@BfmeE1058@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot02, Rva0002B8C8TailBase, "?name@Rva007739E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot03, Rva0002B8C8TailBase, "?rva00776AC0@Rva00776AC0Owner@@QAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot04, Rva0002B8C8TailBase, "?getModuleNameKey@W3DScriptedModelDraw@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot06, Rva0002B8C8TailBase, "?onDrawableBoundToObject@W3DScriptedModelDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot07, Rva0002B8C8TailBase, "?go@Rva0076EFE0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot09, Rva0002B8C8TailBase, "?method@Rva0077B3F0@@QAEXPBVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot10, Rva0002B8C8TailBase, "?bfmeSetOn@Gen_0075B930@@QAEX_N@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot11, Rva0002B8C8TailBase, "?reset@Rva0075B910Object@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot12, Rva0002B8C8TailBase, "?allocateShadows@W3DModelDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot13, Rva0002B8C8TailBase, "?update@Rva007647D0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot14, Rva0002B8C8TailBase, "?setHidden@W3DModelDraw@@QAEXE@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot15, Rva0002B8C8TailBase, "?get@Rva0075B900ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot16, Rva0002B8C8TailBase, "?rva007633A0@W3DModelDraw@@UAEXPAURva007633A0Input@@@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot17, Rva0002B8C8TailBase, "?setTerrainDecal@W3DModelDraw@@UAEXW4TerrainDecalType@@@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot18, Rva0002B8C8TailBase, "?bfmeSetPair@Gen_0075BDB0@@QAEXHH@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot19, Rva0002B8C8TailBase, "?setTerrainDecalOpacity@W3DModelDraw@@UAEXM@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot20, Rva0002B8C8TailBase, "?rva0076B6E0@Rva0076B6E0View@@QAEXPBVRadiusDecalTemplate@@@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot21, Rva0002B8C8TailBase, "?invoke@Rva0075BE00@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot22, Rva0002B8C8TailBase, "?bfmeGoSQA@BfmeThingSQA@@QAEXHH@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot23, Rva0002B8C8TailBase, "?bfmeForward@Gen_0075BE40@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot24, Rva0002B8C8TailBase, "?rva0075BE60@Rva0075BE60@@UAEXIH@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot25, Rva0002B8C8TailBase, "?method@Rva0075BF20@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot26, Rva0002B8C8TailBase, "?apply@Rva0075BF30Forwarder@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot27, Rva0002B8C8TailBase, "?bfmeGoDBD@BfmeThingDBD@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot28, Rva0002B8C8TailBase, "?bfmeSet@Gen_0075BFB0@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot29, Rva0002B8C8TailBase, "?bfmeGo928C@BfmeThing928C@@QAEXPAUBfmeArg928C@@@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot30, Rva0002B8C8TailBase, "?bfmeSendZF@BfmeOwnerZF@@QAEXPAX00@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot31, Rva0002B8C8TailBase, "?invoke@Rva0075C040@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot32, Rva0002B8C8TailBase, "?setFullyObscuredByShroud@W3DModelDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot33, Rva0002B8C8TailBase, "?rva0077AB30@W3DModelDraw@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot34, Rva0002B8C8TailBase, "?bfmeAskHS@BfmeThingHS@@QAEHXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot35, Rva0002B8C8TailBase, "?reactToTransformChange@W3DModelDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot36, Rva0002B8C8TailBase, "?dup_00751d60@@YAXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot38, Rva0002B8C8TailBase, "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot39, Rva0002B8C8TailBase, "?value@Rva00751D90@@QBEPAXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot46, Rva0002B8C8TailBase, "?m@Gen_00751db0@@QAEHXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot47, Rva0002B8C8TailBase, "?bfmeHeightZC@BfmeHostZC@@QAEMXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot48, Rva0002B8C8TailBase, "?bfmeGoVGF@BfmeThingVGF@@QAEXPBD@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot49, Rva0002B8C8TailBase, "?bfmeGoVGG@BfmeThingVGF@@QAEXPBDH@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot50, Rva0002B8C8TailBase, "?hasText@Rva007609B0@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot51, Rva0002B8C8TailBase, "?setHeld@Gen0075C1C0@@QAEXPAVRva0091FC90Reference@@@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot52, Rva0002B8C8TailBase, "?bfmeApplyEW@BfmeOwnerEW@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot53, Rva0002B8C8TailBase, "?rva00767FB0@W3DModelDraw@@UAEXPAVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot54, Rva0002B8C8TailBase, "?bfmeGoTND@BfmeThingTND@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot55, Rva0002B8C8TailBase, "?set@Rva00751DD0ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot56, Rva0002B8C8TailBase, "?set@Rva00751D80ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot57, Rva0002B8C8TailBase, "?bfmeForward@Gen_00751D50@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot58, Rva0002B8C8TailBase, "?update@Rva0076BF20AnimationUpdate@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot59, Rva0002B8C8TailBase, "?rva0075CC80@Rva0075CC80Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot60, Rva0002B8C8TailBase, "?invoke@Rva00751DC0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot61, Rva0002B8C8TailBase, "?rva00778590@W3DModelDraw@@UAE_NPBUModelConditionInfo@@_N0@Z" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot62, Rva0002B8C8TailBase, "?Rva00758D80@@YAHXZ" )
	BFME_TABLE_SLOT( rva0002B8C8TailBaseSlot63, Rva0002B8C8TailBase, "?bfmeGo1028B@@YGXH@Z" )
};

// ??1W3DModelDraw@@MAE@XZ
W3DModelDraw::~W3DModelDraw()
{
	((Cleanup0076B550 *)this)->stopParticles( false );
	rva0077AB30();
	m_13c.clear();

	if (m_trackRenderObject && TheTerrainTracksRenderObjClassSystem)
	{
		((Rva0072EB40 *)TheTerrainTracksRenderObjClassSystem)->set( m_trackRenderObject );
		m_trackRenderObject = 0;
	}

	((BfmeHostYB *)this)->bfmeResetYB( 0 );
	((BfmeHostYB *)this)->bfmeResetYB( 1 );
	((BfmeHostYB *)this)->bfmeResetYB( 2 );

	m_65 = false;
	if (m_shadow)
		m_shadow->release();
	m_shadow = 0;
	if (m_shadow2)
		m_shadow2->release();
	m_shadow2 = 0;

	if (m_renderObject)
	{
		if (m_renderObject->Is_In_Scene())
			__identifier("?m_3DScene@W3DDisplay@@2PAVRTS3DScene@@A")->Remove_Render_Object( m_renderObject );
		if (m_renderObject)
		{
			m_renderObject->Release_Ref();
			m_renderObject = 0;
		}
		m_renderObject = 0;
	}

	const Drawable *draw = getDrawable();
	const ThingTemplate *tmplate = draw->getTemplate();
	if (tmplate->m_removeTerrainRadius > 1.0f)
	{
		const Coord3D *position = ((const BFMERopeDrawableGetPositionShim *)draw)->get();
		Real radius = tmplate->m_removeTerrainRadius;
		getTerrainMap()->rva0074B480( position, radius, true );
	}
	m_178.clear();
}
