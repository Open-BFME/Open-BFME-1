// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// readable body of ?tossSegments@W3DRopeDraw@@AAEXXZ: game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DRopeDraw.cpp
// readable body of ?xfer@W3DRopeDraw@@MAEXPAVXfer@@@Z: game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DRopeDraw.cpp
// Open-BFME5: convert the retail W3DRopeDraw destructor to clean C++.

#include <vector>

// The drawable module's root base occupies twelve bytes before W3DRopeDraw's
// secondary interface subobject.  The middle base destructor resets the
// primary vtable, then calls this root destructor through 0x0002B8C8.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../../../Libraries/Source/WWVegas/WWMath/color.h"

typedef unsigned char XferVersion;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Xfer.h
class Xfer
{
public:
	virtual void slot0();
	virtual bool getXferMode();
	virtual void slot2();
	virtual void slot3();
	virtual bool isDraft();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void xferVersion(XferVersion *version);
	virtual void slot11();

	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void xferRGBColor(RGBColor *val);
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void xferReal(float *val);
};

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
extern "C" void __identifier( "?name@Rva0075A540Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@W3DRopeDraw@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@W3DRopeDraw@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?doDrawModule@W3DRopeDraw@@UAEXPBVMatrix3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?setShadowsEnabled@W3DRopeDraw@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?releaseShadows@W3DRopeDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?allocateShadows@W3DRopeDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setFullyObscuredByShroud@W3DRopeDraw@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?reactToTransformChange@W3DRopeDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z" )() throw( ... );
extern "C" void __identifier( "?reactToGeometryChange@W3DRopeDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@W3DRopeDraw@@UBEPBVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?initRopeParms@W3DRopeDraw@@UAEXMMABURGBColor@@MMM@Z" )() throw( ... );
extern "C" void __identifier( "?setRopeCurLen@W3DRopeDraw@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?setRopeSpeed@W3DRopeDraw@@UAEXMMM@Z" )() throw( ... );

class W3DRopeDrawRootBase
{
public:
	virtual ~W3DRopeDrawRootBase();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( drawModuleSlot01, W3DRopeDrawRootBase, "?m@Gen_001139d0@@QAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot02, W3DRopeDrawRootBase, "?name@Rva0074FF70Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( drawModuleSlot03, W3DRopeDrawRootBase, "?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	virtual void drawModuleSlot04() = 0;
	BFME_TABLE_SLOT( drawModuleSlot05, W3DRopeDrawRootBase, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot06, W3DRopeDrawRootBase, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot07, W3DRopeDrawRootBase, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot08, W3DRopeDrawRootBase, "?b_00113b70@@YAXXZ" )
	virtual void drawModuleSlot09() = 0;
	virtual void drawModuleSlot10() = 0;
	virtual void drawModuleSlot11() = 0;
	virtual void drawModuleSlot12() = 0;
	BFME_TABLE_SLOT( drawModuleSlot13, W3DRopeDrawRootBase, "?rva0074FF80@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot14, W3DRopeDrawRootBase, "?setHidden@DrawModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( drawModuleSlot15, W3DRopeDrawRootBase, "?m@Gen_0074ffa0@@QAE_NXZ" )
	BFME_TABLE_SLOT( drawModuleSlot16, W3DRopeDrawRootBase, "?rva0074FFC0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot17, W3DRopeDrawRootBase, "?rva0074FFB0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot18, W3DRopeDrawRootBase, "?noop@Rva0074FFD0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( drawModuleSlot19, W3DRopeDrawRootBase, "?rva0074FFE0@DrawModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( drawModuleSlot20, W3DRopeDrawRootBase, "?rva0074FFF0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot21, W3DRopeDrawRootBase, "?rva00750000@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot22, W3DRopeDrawRootBase, "?callTwo@Rva00750010@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( drawModuleSlot23, W3DRopeDrawRootBase, "?rva00750020@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot24, W3DRopeDrawRootBase, "?rva00750030@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( drawModuleSlot25, W3DRopeDrawRootBase, "?rva00750040@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot26, W3DRopeDrawRootBase, "?rva00750050@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot27, W3DRopeDrawRootBase, "?rva00750060@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot28, W3DRopeDrawRootBase, "?rva00750070@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot29, W3DRopeDrawRootBase, "?noop@Rva00750080Owner@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( drawModuleSlot30, W3DRopeDrawRootBase, "?rva00750090@DrawModule@@UAEXIII@Z" )
	BFME_TABLE_SLOT( drawModuleSlot31, W3DRopeDrawRootBase, "?rva007500A0@DrawModule@@UAEXXZ" )
	virtual void drawModuleSlot32() = 0;
	BFME_TABLE_SLOT( drawModuleSlot33, W3DRopeDrawRootBase, "?Rva007500B0@@YAXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot34, W3DRopeDrawRootBase, "?rva007500C0@DrawModule@@UBE_NXZ" )
	virtual void drawModuleSlot35() = 0;
	virtual void drawModuleSlot36() = 0;
	BFME_TABLE_SLOT( drawModuleSlot37, W3DRopeDrawRootBase, "?rva007500D0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawModuleSlot38, W3DRopeDrawRootBase, "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot39, W3DRopeDrawRootBase, "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot40, W3DRopeDrawRootBase, "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot41, W3DRopeDrawRootBase, "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot42, W3DRopeDrawRootBase, "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot43, W3DRopeDrawRootBase, "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot44, W3DRopeDrawRootBase, "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot45, W3DRopeDrawRootBase, "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot46, W3DRopeDrawRootBase, "?rva00750160@DrawModule@@UAEPAXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot47, W3DRopeDrawRootBase, "?Rva00750170GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( drawModuleSlot48, W3DRopeDrawRootBase, "?rva00750180@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot49, W3DRopeDrawRootBase, "?rva00750190@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( drawModuleSlot50, W3DRopeDrawRootBase, "?rva007501A0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawModuleSlot51, W3DRopeDrawRootBase, "?Rva007501B0Ret4@@YGXH@Z" )
	BFME_TABLE_SLOT( drawModuleSlot52, W3DRopeDrawRootBase, "?Rva007501C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot53, W3DRopeDrawRootBase, "?rva007501D0@DrawModule@@QAEXII@Z" )
	BFME_TABLE_SLOT( drawModuleSlot54, W3DRopeDrawRootBase, "?rva007501E0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot55, W3DRopeDrawRootBase, "?rva007501F0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot56, W3DRopeDrawRootBase, "?rva00750200@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot57, W3DRopeDrawRootBase, "?rva00750210@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawModuleSlot58, W3DRopeDrawRootBase, "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )

private:
	unsigned char m_pad[8];
};

class W3DRopeDrawDrawModuleBodyView {};

class W3DRopeDrawDrawModule : public W3DRopeDrawRootBase
{
public:
	virtual ~W3DRopeDrawDrawModule() {}

protected:
	virtual __declspec( noinline ) void xfer( Xfer * xfer )
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( W3DRopeDrawDrawModuleBodyView::*member )( Xfer * ); } call;
		call.symbol = &__identifier( "?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" );
		( ( ( W3DRopeDrawDrawModuleBodyView * )( void * )this )->*call.member )( xfer );
	}
};

class W3DRopeDrawInterface
{
public:
	virtual void ropeSlot00() = 0;
	virtual void ropeSlot01() = 0;
	virtual void ropeSlot02() = 0;
	BFME_TABLE_BASE
};

// retail global: RTS3DScene *W3DDisplay::m_3DScene (0x012F8058),
// mangled ?m_3DScene@W3DDisplay@@2PAVRTS3DScene@@A.
class RTS3DScene
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void Add_Render_Object(void *obj);
	virtual void Remove_Render_Object(void *obj);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DDisplay.h
class W3DDisplay
{
public:
	static RTS3DScene *m_3DScene;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/line3d.h
class Line3DClass
{
public:
	virtual void Delete_This();
	int m_numRefs;

	void Release_Ref()
	{
		--m_numRefs;
		if (m_numRefs == 0)
			Delete_This();
	}
};

struct W3DRopeDrawSegInfo
{
	Line3DClass *line;
	Line3DClass *softLine;
	float wobbleAxisX;
	float wobbleAxisY;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DRopeDraw.h
class W3DRopeDraw : public W3DRopeDrawDrawModule, public W3DRopeDrawInterface
{
public:
	BFME_TABLE_SLOT( drawModuleSlot02, W3DRopeDrawRootBase, "?name@Rva0075A540Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( drawModuleSlot03, W3DRopeDrawRootBase, "?xfer@W3DRopeDraw@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( drawModuleSlot04, W3DRopeDrawRootBase, "?getModuleNameKey@W3DRopeDraw@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot09, W3DRopeDrawRootBase, "?doDrawModule@W3DRopeDraw@@UAEXPBVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( drawModuleSlot10, W3DRopeDrawRootBase, "?setShadowsEnabled@W3DRopeDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( drawModuleSlot11, W3DRopeDrawRootBase, "?releaseShadows@W3DRopeDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot12, W3DRopeDrawRootBase, "?allocateShadows@W3DRopeDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot32, W3DRopeDrawRootBase, "?setFullyObscuredByShroud@W3DRopeDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( drawModuleSlot35, W3DRopeDrawRootBase, "?reactToTransformChange@W3DRopeDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z" )
	BFME_TABLE_SLOT( drawModuleSlot36, W3DRopeDrawRootBase, "?reactToGeometryChange@W3DRopeDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot42, W3DRopeDrawRootBase, "?getRopeDrawInterface@W3DRopeDraw@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot43, W3DRopeDrawRootBase, "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( ropeSlot00, W3DRopeDrawInterface, "?initRopeParms@W3DRopeDraw@@UAEXMMABURGBColor@@MMM@Z" )
	BFME_TABLE_SLOT( ropeSlot01, W3DRopeDrawInterface, "?setRopeCurLen@W3DRopeDraw@@UAEXM@Z" )
	BFME_TABLE_SLOT( ropeSlot02, W3DRopeDrawInterface, "?setRopeSpeed@W3DRopeDraw@@UAEXMMM@Z" )

protected:
	virtual ~W3DRopeDraw();

	virtual void xfer(Xfer *xfer);


private:
	std::vector<W3DRopeDrawSegInfo> m_segments;
	float m_curLen;
	float m_maxLen;
	float m_width;
	RGBColor m_color;
	float m_curSpeed;
	float m_maxSpeed;
	float m_accel;
	float m_wobbleLen;
	float m_wobbleAmp;
	float m_wobbleRate;
	float m_curWobblePhase;
	float m_curZOffset;

	void tossSegments();
};

#define REF_PTR_RELEASE(x) { if (x) { (x)->Release_Ref(); (x) = 0; } }

// ?tossSegments@W3DRopeDraw@@AAEXXZ
void W3DRopeDraw::tossSegments()
{
	for (std::vector<W3DRopeDrawSegInfo>::iterator it = m_segments.begin(); it != m_segments.end(); ++it)
	{
		if (it->line)
		{
			W3DDisplay::m_3DScene->Remove_Render_Object(it->line);
			REF_PTR_RELEASE(it->line);
		}
		if (it->softLine)
		{
			W3DDisplay::m_3DScene->Remove_Render_Object(it->softLine);
			REF_PTR_RELEASE(it->softLine);
		}
	}
	m_segments.clear();
}

// ?xfer@W3DRopeDraw@@MAEXPAVXfer@@@Z
void W3DRopeDraw::xfer(Xfer *xfer)
{
	W3DRopeDrawDrawModule::xfer(xfer);

	if (!xfer->isDraft())
	{
		XferVersion version[2] = {1, 1};
		xfer->xferVersion(version);

		xfer->xferReal(&m_curLen);
		xfer->xferReal(&m_maxLen);
		xfer->xferReal(&m_width);
		xfer->xferRGBColor(&m_color);
		xfer->xferReal(&m_curSpeed);
		xfer->xferReal(&m_maxSpeed);
		xfer->xferReal(&m_accel);
		xfer->xferReal(&m_wobbleLen);
		xfer->xferReal(&m_wobbleAmp);
		xfer->xferReal(&m_wobbleRate);
		xfer->xferReal(&m_curWobblePhase);
		xfer->xferReal(&m_curZOffset);

		if (xfer->getXferMode())
			tossSegments();
	}
}



// ??1W3DRopeDraw@@MAE@XZ
W3DRopeDraw::~W3DRopeDraw()
{
	tossSegments();
}


