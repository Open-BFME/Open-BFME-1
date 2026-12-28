// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// W3DModelDraw::~W3DModelDraw, retail 0x0077B090 (682 bytes).
//
// Zero Hour's body (unbind the tread tracks, drop the render object) plus what
// BFME added: particle, bone-follower and barrel cleanup, two shadows, the
// footprint the template keeps clear on the terrain, and a radius decal.
// Members and callees whose names are not proven carry their address.

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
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
extern "C" void __identifier("?method@Rva0076EB50@@QAE?AVBFMERetailAsciiString@@H@Z")() throw(...);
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

class GenNode_006fa270
{
public:
	~GenNode_006fa270() throw();

private:
	unsigned char m_pad[0x1c];
};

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
};

class DrawModule : public Rva0002B8C8TailBase
{
public:
	virtual ~DrawModule() {}

protected:
	Drawable *getDrawable() const { return m_drawable; }

private:
	Drawable *m_drawable;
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
	virtual void slot00();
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
	GenNode_006fa270 m_18;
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
	BFME_TABLE_SLOT( tableSlot01, Rva01123C68Interface, "?clientOnly_getRenderObjBoundBox@W3DModelDraw@@UBE_NPAVOBBoxClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, Rva01123C68Interface, "?clientOnly_getRenderObjBoneTransform@W3DModelDraw@@UBE_NABVAsciiString@@PAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva01123C68Interface, "?getPristineBonePositionsForConditionState@W3DModelDraw@@UBEHABV?$BitFlags@$0HF@@@PBDHPAUCoord3D@@PAVMatrix3D@@HPAH@Z" )
	BFME_TABLE_SLOT( tableSlot04, Rva01123C68Interface, "?getCurrentBonePositions@W3DModelDraw@@UBEHPBDHPAUCoord3D@@PAVMatrix3D@@H@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva01123C68Interface, "?getCurrentWorldspaceClientBonePositions@W3DModelDraw@@UBE_NPBDAAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, Rva01123C68Interface, "?getProjectileLaunchOffset@Rva00775470ModelDraw@@UBE_NABV?$BitFlags@$0HF@@@W4WeaponSlotType@@HPAVMatrix3D@@W4WhichTurretType@@PAUCoord3D@@4@Z" )
	BFME_TABLE_SLOT( tableSlot07, Rva01123C68Interface, "?body@Rva0075C890Body@@QAEXHHH@Z" )
	BFME_TABLE_SLOT( tableSlot08, Rva01123C68Interface, "?invoke@Rva00751D70@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva01123C68Interface, "?rva0076EB10@Rva0076EB50@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva01123C68Interface, "?method@Rva0076EB50@@QAE?AVBFMERetailAsciiString@@H@Z" )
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
			W3DDisplay::m_3DScene->Remove_Render_Object( m_renderObject );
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
