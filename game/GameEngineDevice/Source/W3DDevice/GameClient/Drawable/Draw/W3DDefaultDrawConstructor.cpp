// ??0W3DDefaultDraw@@QAE@PAVThing@@PBVModuleData@@@Z
// cl: /DNDEBUG /MD /EHsc

// W3DDefaultDraw::W3DDefaultDraw, retail 0x007513C0, 568 bytes.
//
// The module registry row for W3DDefaultDraw carries 0x007513C0 in its
// constructor column, and its factory at 0x006BEFC0 builds the module. The body
// is Zero Hour's W3DDefaultDraw constructor with LOAD_TEST_ASSETS compiled in,
// so the reference source at
// inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DDefaultDraw.cpp
// is the line-by-line model.
//
// BFME's render interfaces predate the Zero Hour headers, so the retail virtual
// slots and the extended shadow descriptor stay local to this translation unit,
// exactly as W3DDebrisDraw.cpp already keeps them.
//
// The override walk is the Zero Hour header's own recursive inline
// (inputs/reference/.../game/GameEngine/Include/Common/Overridable.h): the compiler
// expands one level at each getTemplate() call and calls the out-of-line copy
// for the tail, which is what retail's 0x00087A80 walker is. Hand-expanding
// that level instead puts the merged pointer in EAX; letting MSVC inline it
// reproduces retail's xor ecx,ecx null arm and shared mov ecx,eax merge.

typedef unsigned char Bool;
#include "../../../../../../GameEngine/Include/Common/ScalarTypes/Real.h"
#include "../../../../../../GameEngine/Include/Common/ScalarTypes/Int.h"

class Thing;
class ModuleData;
class RenderObjClass;


#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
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
extern "C" void __identifier( "?name@Rva00751190Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00751210Caller@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@W3DDefaultDraw@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?tell@BfmeThingMI@@QAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSet@Gen_007511D0@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?dup_007511A0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva007511B0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSet@Gen_007511F0@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo919H@BfmeThing919H@@QAEXPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?dup_007511C0@@YAXXZ" )() throw( ... );

// The string payload BFME allocates, as
// game/GameEngine/Source/Common/SmallGaps/lookupNameNoCase.cpp reads it: the
// length is a word at +4 and the characters start at +8.
struct BfmeStringData
{
	Int m_refs;
	unsigned short m_length;
	unsigned short m_alloc;
	char m_chars[1];
};

class BFMERetailStringBaseBodyView {};
extern "C" void __identifier( "?releaseBuffer@?$StringBase@D@@AAEXXZ" )() throw( ... );

template <class Character>
class BFMERetailStringBase
{
public:
	~BFMERetailStringBase() { releaseBuffer(); }

	Bool isEmpty() const { Int empty = (m_data == 0 || m_data->m_length == 0); return (Bool)empty; }
	const char *str() const { return m_data ? m_data->m_chars : ""; }

private:
	__declspec( noinline ) void releaseBuffer()
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( BFMERetailStringBaseBodyView::*member )(); } call;
		call.symbol = &__identifier( "?releaseBuffer@?$StringBase@D@@AAEXXZ" );
		( ( ( BFMERetailStringBaseBodyView * )( void * )this )->*call.member )();
	}

	BfmeStringData *m_data;
};

// 0x00087A80. The override walk every Overridable shares.
class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}


	unsigned int m_vfptr;
	Overridable *m_nextOverride;
};

// 0x00751390. The by-value copy of the string at +0x5C of the thing template,
// which is the template's LTA model name.
class Rva00751390Host
{
public:
	BFMERetailStringBase<char> copyStringAt5C();
};

class Drawable
{
public:
	Real getScale() const;

	Rva00751390Host *getTemplate() const
	{
		if (!m_template)
			return 0;
		return (Rva00751390Host *)m_template->getFinalOverride();
	}

	unsigned int m_vfptr;
	Overridable *m_template;
};

class Shadow
{
public:
	struct ShadowTypeInfo;
};

class W3DShadowManager
{
public:
	Shadow *addShadow( RenderObjClass *renderObject, Shadow::ShadowTypeInfo *info, Drawable *drawable );
};

extern W3DShadowManager *TheW3DShadowManager;

// retail global: RTS3DScene *W3DDisplay::m_3DScene (0x012F8058),
// mangled ?m_3DScene@W3DDisplay@@2PAVRTS3DScene@@A. Only the pointer value is
// used here (the call goes through a cast), so an opaque forward decl suffices.
class RTS3DScene;

class W3DDisplay
{
public:
	static RTS3DScene *m_3DScene;
};

class BfmeSceneView
{
public:
	__forceinline void addRenderObject( RenderObjClass *renderObject )
	{
		typedef void (BfmeSceneView::*Method)( RenderObjClass * );
		(this->*(*(Method *)&(*(void ***)this)[2]))( renderObject );
	}
};

struct BfmeTransform
{
	Real m_cell[12];
};

class BfmeRenderObjectView
{
public:
	__forceinline void setTransform( const BfmeTransform &transform )
	{
		typedef void (BfmeRenderObjectView::*Method)( const BfmeTransform & );
		(this->*(*(Method *)&(*(void ***)this)[21]))( transform );
	}

	__forceinline void setUserData( void *value, Bool recursive )
	{
		typedef void (BfmeRenderObjectView::*Method)( void *, Bool );
		(this->*(*(Method *)&(*(void ***)this)[85]))( value, recursive );
	}
};

struct BfmeShadowTypeInfo
{
	char m_shadowNames[128];
	Int m_type;
	Bool m_allowUpdates;
	Bool m_allowWorldAlign;
	unsigned char m_padding86[2];
	Real m_sizeX;
	Real m_sizeY;
	Real m_offsetX;
	Real m_offsetY;
	Real m_unmodelled98;
	Real m_unmodelled9c;
	Bool m_unmodelleda0;
};

// 0x00901F80, the cdecl scaled and recoloured factory W3DDebrisDraw.cpp already
// calls under this name.
RenderObjClass *Create_Render_Obj( const char *name, Real scale, Int color );

class DrawableModule
{
public:
	DrawableModule( Thing *thing, const ModuleData *moduleData );
	virtual ~DrawableModule();

	Drawable *getDrawable() const { return m_drawable; }

private:
	unsigned int m_moduleData;
	Drawable *m_drawable;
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
};

class DrawModule : public DrawableModule
{
public:
	DrawModule( Thing *thing, const ModuleData *moduleData ) : DrawableModule( thing, moduleData ) { }
public:
	BFME_TABLE_SLOT( drawableModuleSlot01, DrawableModule, "?m@Gen_001139d0@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot02, DrawableModule, "?name@Rva0074FF70Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot03, DrawableModule, "?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot05, DrawableModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot06, DrawableModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot07, DrawableModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot08, DrawableModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot13, DrawableModule, "?rva0074FF80@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot14, DrawableModule, "?setHidden@DrawModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot15, DrawableModule, "?m@Gen_0074ffa0@@QAE_NXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot16, DrawableModule, "?rva0074FFC0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot17, DrawableModule, "?rva0074FFB0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot18, DrawableModule, "?noop@Rva0074FFD0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot19, DrawableModule, "?rva0074FFE0@DrawModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot20, DrawableModule, "?rva0074FFF0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot21, DrawableModule, "?rva00750000@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot22, DrawableModule, "?callTwo@Rva00750010@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot23, DrawableModule, "?rva00750020@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot24, DrawableModule, "?rva00750030@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot25, DrawableModule, "?rva00750040@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot26, DrawableModule, "?rva00750050@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot27, DrawableModule, "?rva00750060@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot28, DrawableModule, "?rva00750070@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot29, DrawableModule, "?noop@Rva00750080Owner@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot30, DrawableModule, "?rva00750090@DrawModule@@UAEXIII@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot31, DrawableModule, "?rva007500A0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot33, DrawableModule, "?Rva007500B0@@YAXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot34, DrawableModule, "?rva007500C0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot37, DrawableModule, "?rva007500D0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot38, DrawableModule, "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot39, DrawableModule, "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot40, DrawableModule, "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot41, DrawableModule, "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot42, DrawableModule, "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot43, DrawableModule, "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot44, DrawableModule, "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot45, DrawableModule, "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot46, DrawableModule, "?rva00750160@DrawModule@@UAEPAXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot47, DrawableModule, "?Rva00750170GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot48, DrawableModule, "?rva00750180@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot49, DrawableModule, "?rva00750190@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot50, DrawableModule, "?rva007501A0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot51, DrawableModule, "?Rva007501B0Ret4@@YGXH@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot52, DrawableModule, "?Rva007501C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot53, DrawableModule, "?rva007501D0@DrawModule@@QAEXII@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot54, DrawableModule, "?rva007501E0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot55, DrawableModule, "?rva007501F0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot56, DrawableModule, "?rva00750200@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot57, DrawableModule, "?rva00750210@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot58, DrawableModule, "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )
};

class W3DDefaultDraw : public DrawModule
{
public:
	W3DDefaultDraw( Thing *thing, const ModuleData *moduleData );

private:
	RenderObjClass *m_renderObject;
	Shadow *m_shadow;
public:
	BFME_TABLE_SLOT( drawableModuleSlot02, DrawableModule, "?name@Rva00751190Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot03, DrawableModule, "?invoke@Rva00751210Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot04, DrawableModule, "?getModuleNameKey@W3DDefaultDraw@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( drawableModuleSlot09, DrawableModule, "?tell@BfmeThingMI@@QAEXM@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot10, DrawableModule, "?bfmeSet@Gen_007511D0@@QAEX_N@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot11, DrawableModule, "?dup_007511A0@@YAXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot12, DrawableModule, "?Rva007511B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( drawableModuleSlot32, DrawableModule, "?bfmeSet@Gen_007511F0@@QAEX_N@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot35, DrawableModule, "?bfmeGo919H@BfmeThing919H@@QAEXPAX00@Z" )
	BFME_TABLE_SLOT( drawableModuleSlot36, DrawableModule, "?dup_007511C0@@YAXXZ" )
};

// ??0W3DDefaultDraw@@QAE@PAVThing@@PBVModuleData@@@Z
W3DDefaultDraw::W3DDefaultDraw( Thing *thing, const ModuleData *moduleData ) : DrawModule( thing, moduleData )
{
	m_renderObject = 0;
	m_shadow = 0;
	if (!getDrawable()->getTemplate()->copyStringAt5C().isEmpty())
	{
		BfmeShadowTypeInfo shadowInfo;

		m_renderObject = Create_Render_Obj( getDrawable()->getTemplate()->copyStringAt5C().str(),
			getDrawable()->getScale(), 0 );

		shadowInfo.m_unmodelled9c = 20.0f;
		shadowInfo.m_unmodelleda0 = false;
		shadowInfo.m_type = 2;
		shadowInfo.m_sizeX = 0;
		shadowInfo.m_sizeY = 0;
		shadowInfo.m_offsetX = 0;
		shadowInfo.m_offsetY = 0;
		shadowInfo.m_unmodelled98 = 0.0f;
		m_shadow = TheW3DShadowManager->addShadow( m_renderObject,
			(Shadow::ShadowTypeInfo *)&shadowInfo, 0 );

		if (m_renderObject)
		{
			BfmeTransform transform;

			((BfmeSceneView *)W3DDisplay::m_3DScene)->addRenderObject( m_renderObject );

			((BfmeRenderObjectView *)m_renderObject)->setUserData(
				(unsigned char *)getDrawable() + 0x240, false );

			transform.m_cell[0] = 1.0f;
			transform.m_cell[1] = 0.0f;
			transform.m_cell[2] = 0.0f;
			transform.m_cell[3] = 0.0f;
			transform.m_cell[4] = 0.0f;
			transform.m_cell[5] = 1.0f;
			transform.m_cell[6] = 0.0f;
			transform.m_cell[7] = 0.0f;
			transform.m_cell[8] = 0.0f;
			transform.m_cell[9] = 0.0f;
			transform.m_cell[10] = 1.0f;
			transform.m_cell[11] = 0.0f;
			((BfmeRenderObjectView *)m_renderObject)->setTransform( transform );
		}
	}
}
