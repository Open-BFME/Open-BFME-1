// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// W3DDisplay constructor 0x006EF850: it installs the W3DDisplay vtable 0x0111EDD0.

#include <vector>

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

// Callee 0x006D18D0 (ILT 0x0000A943) is the matched MultiListClass<DX8TextureCategoryClass> ctor.
class DX8TextureCategoryClass;
template <class T> class MultiListClass;
template <> class MultiListClass<DX8TextureCategoryClass>
{
public:
	MultiListClass(void);

private:
	unsigned char m_storage[0x18];
};

typedef MultiListClass<DX8TextureCategoryClass> TextureCategoryList;

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@W3DDisplay@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@W3DDisplay@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?forwardThenTransition@Chain006E85D0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?draw@W3DDisplay@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?setWidth@W3DDisplay@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?setHeight@W3DDisplay@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0040f520@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0040f530@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setHandleToKill@AudioEventRTS@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0040f550@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setWindowed@Display@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?getWindowed@Display@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?setDisplayMode@W3DDisplay@@UAE_NIII_N@Z" )() throw( ... );
extern "C" void __identifier( "?getDisplayModeCount@W3DDisplay@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?rva006EB3E0@W3DDisplay@@UAEXHPAH00@Z" )() throw( ... );
extern "C" void __identifier( "?setGamma@W3DDisplay@@UAEXMMM_N@Z" )() throw( ... );
extern "C" void __identifier( "?testMinSpecRequirements@Display@@UAE_NPA_N00PAW4StaticGameLODLevel@@PAM@Z" )() throw( ... );
extern "C" void __identifier( "?rva006ECF80@W3DDisplay@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva006EE3F0@W3DDisplay@@UAEEPAURva006EE3F0Descriptor@@MMHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva006EE520@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva0040F640Body@@QAEXABURva0040F640Vector@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva006ECFE0@W3DDisplay@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeTellDQ@BfmeThingDQ@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCS@BfmeThingCS@@QAEXPAVBfmeTargetCS@@@Z" )() throw( ... );
extern "C" void __identifier( "?getFirstView@Display@@UAEPAVView@@XZ" )() throw( ... );
extern "C" void __identifier( "?getNextView@Display@@UAEPAVView@@PAV2@@Z" )() throw( ... );
extern "C" void __identifier( "?walk@BfmeHost40D9@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?drawViews@Display@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?createVideoBuffer@W3DDisplay@@UAEPAVVideoBuffer@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?set@Gen_006ea580@@QAEXPBUGen_006ea580_Quad@@@Z" )() throw( ... );
extern "C" void __identifier( "?isClippingEnabled@W3DDisplay@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?enableClipping@W3DDisplay@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?setTimeOfDay@W3DDisplay@@UAEXW4TimeOfDay@@@Z" )() throw( ... );
extern "C" void __identifier( "?createLightPulse@W3DDisplay@@UAEXPBUCoord3D@@PBURGBColor@@MMII@Z" )() throw( ... );
extern "C" void __identifier( "?rva006E9940@W3DDisplay@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSetNearXM@BfmeBoardXM@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSetFarXM@BfmeBoardXM@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSetYB@BfmeOwnerYB@@QAEXHHHPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1021D@BfmeD1021@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?rva006E9B70@W3DDisplay@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?drawLine@W3DDisplay@@UAEXMMMMMKK@Z" )() throw( ... );
extern "C" void __identifier( "?drawLine@W3DDisplay@@UAEXMMMMMK@Z" )() throw( ... );
extern "C" void __identifier( "?drawOpenRect@W3DDisplay@@UAEXMMMMMK@Z" )() throw( ... );
extern "C" void __identifier( "?drawFillRect@W3DDisplay@@UAEXMMMMH@Z" )() throw( ... );
extern "C" void __identifier( "?rva006EBD20@W3DDisplay@@UAEXMMMMK@Z" )() throw( ... );
extern "C" void __identifier( "?drawRectClock@W3DDisplay@@UAEXMMMMMK@Z" )() throw( ... );
extern "C" void __identifier( "?drawRemainingRectClock@W3DDisplay@@UAEXMMMMMK@Z" )() throw( ... );
extern "C" void __identifier( "?draw@RadialImage006F1AC0@@QAEXPAVImage@@MMMMMK@Z" )() throw( ... );
extern "C" void __identifier( "?rva006F21B0@W3DDisplay@@UAEXPBVImage@@MMMMHH@Z" )() throw( ... );
extern "C" void __identifier( "?rva006ECD30@W3DDisplay@@UAEXPAVImage@@MMMMH@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva006E9B80@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?drawImage@W3DDisplay@@UAEXPAVImage@@MMMMH@Z" )() throw( ... );
extern "C" void __identifier( "?open@MovieOpen0040E3B0@@QAE_NVAsciiString@@HHH@Z" )() throw( ... );
extern "C" void __identifier( "?play0040F780@MovieOpen0040E3B0@@QAE_NVAsciiString@@_NH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoEE@BfmeObjEE@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?isSet@Rva0040E080Holder@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0040f4e0@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva0040F4F0Body@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckVM0@BfmeStrVM0@@QAE_NVAsciiString@@H@Z" )() throw( ... );
extern "C" void __identifier( "?frame0040E9E0@MovieOpen0040E3B0@@QAEIH@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva0040E090@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0040e0c0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setShroudLevel@W3DDisplay@@UAEXHHW4CellShroudStatus@@@Z" )() throw( ... );
extern "C" void __identifier( "?clearShroud@W3DDisplay@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setBorderShroudLevel@W3DDisplay@@UAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?setShroudLevel30BC@W3DDisplay@@UAEXHHH@Z" )() throw( ... );
extern "C" void __identifier( "?call006EA6C0@Rva006EA6C0TinyCluster@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setBorderShroudLevel30BC@W3DDisplay@@UAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?takeScreenShot@W3DDisplay@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?clamp_006eab10@@YG_NHH@Z" )() throw( ... );
extern "C" void __identifier( "?toggleLetterBox@W3DDisplay@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?enableLetterBox@W3DDisplay@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?isLetterBoxFading@W3DDisplay@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isLetterBoxed@W3DDisplay@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSet@Gen0040F660@@QAEXVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?Set_Velocity_Inheritance_Factor@ParticleEmitterClass@@QAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?Set_Merge_Abort_Factor@StreakLineClass@@QAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?getAverageFPS@W3DDisplay@@UAEMXZ" )() throw( ... );
extern "C" void __identifier( "?Rva009372D0Get@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva006E9160Init@@YGXPAUGen_006e9160_Triple@@@Z" )() throw( ... );
extern "C" void __identifier( "?getClipSize@WeaponTemplate@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoQC@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?deleteViews@Display@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo976C@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva006EE0C0@W3DDisplay@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?releaseEmpty@Gen006ECF10@@QAEXXZ" )() throw( ... );

class GlobalData
{
private:
	unsigned char m_padding00[0x24];

public:
	int m_framesPerSecondLimit;
};

extern GlobalData *TheWritableGlobalData;

class RTS2DScene;
class RTS3DScene;
class RTS3DInterfaceScene;
// retail globals: RTS3DScene *W3DDisplay::m_3DScene (0x012F8058),
// mangled ?m_3DScene@W3DDisplay@@2PAVRTS3DScene@@A, and RTS2DScene
// *W3DDisplay::m_2DScene (0x012F805C), ?m_2DScene@W3DDisplay@@2PAVRTS2DScene@@A.

// Declared as an object by camerashakesystem.cpp; BFME holds a pointer at its first dword.
class CameraShakeSystemClass;
extern CameraShakeSystemClass CameraShakerSystem;

#define RVA006EF850_PTR(type, address) (*reinterpret_cast<type **>(address))

// Display base: ctor 0x0040F260 (ILT 0x0003198F) and dtor 0x0040F6D0 install the same vtable.
class BfmeObjEE
{
public:
	BfmeObjEE(void);
	virtual ~BfmeObjEE(void);

protected:
	unsigned char m_base[0x140 - 0x004];
public:
	BFME_TABLE_BASE
	virtual void bfmeObjEESlot01() = 0;
	virtual void bfmeObjEESlot02() = 0;
	virtual void bfmeObjEESlot03() = 0;
	virtual void bfmeObjEESlot04() = 0;
	virtual void bfmeObjEESlot05() = 0;
	virtual void bfmeObjEESlot06() = 0;
	virtual void bfmeObjEESlot07() = 0;
	virtual void bfmeObjEESlot08() = 0;
	virtual void bfmeObjEESlot09() = 0;
	virtual void bfmeObjEESlot10() = 0;
	virtual void bfmeObjEESlot11() = 0;
	virtual void bfmeObjEESlot12() = 0;
	virtual void bfmeObjEESlot13() = 0;
	virtual void bfmeObjEESlot14() = 0;
	virtual void bfmeObjEESlot15() = 0;
	virtual void bfmeObjEESlot16() = 0;
	virtual void bfmeObjEESlot17() = 0;
	virtual void bfmeObjEESlot18() = 0;
	virtual void bfmeObjEESlot19() = 0;
	virtual void bfmeObjEESlot20() = 0;
	virtual void bfmeObjEESlot21() = 0;
	virtual void bfmeObjEESlot22() = 0;
	virtual void bfmeObjEESlot23() = 0;
	virtual void bfmeObjEESlot24() = 0;
	virtual void bfmeObjEESlot25() = 0;
	virtual void bfmeObjEESlot26() = 0;
	virtual void bfmeObjEESlot27() = 0;
	virtual void bfmeObjEESlot28() = 0;
	virtual void bfmeObjEESlot29() = 0;
	virtual void bfmeObjEESlot30() = 0;
	virtual void bfmeObjEESlot31() = 0;
	virtual void bfmeObjEESlot32() = 0;
	virtual void bfmeObjEESlot33() = 0;
	virtual void bfmeObjEESlot34() = 0;
	virtual void bfmeObjEESlot35() = 0;
	virtual void bfmeObjEESlot36() = 0;
	virtual void bfmeObjEESlot37() = 0;
	virtual void bfmeObjEESlot38() = 0;
	virtual void bfmeObjEESlot39() = 0;
	virtual void bfmeObjEESlot40() = 0;
	virtual void bfmeObjEESlot41() = 0;
	virtual void bfmeObjEESlot42() = 0;
	virtual void bfmeObjEESlot43() = 0;
	virtual void bfmeObjEESlot44() = 0;
	virtual void bfmeObjEESlot45() = 0;
	virtual void bfmeObjEESlot46() = 0;
	virtual void bfmeObjEESlot47() = 0;
	virtual void bfmeObjEESlot48() = 0;
	virtual void bfmeObjEESlot49() = 0;
	virtual void bfmeObjEESlot50() = 0;
	virtual void bfmeObjEESlot51() = 0;
	virtual void bfmeObjEESlot52() = 0;
	virtual void bfmeObjEESlot53() = 0;
	virtual void bfmeObjEESlot54() = 0;
	virtual void bfmeObjEESlot55() = 0;
	virtual void bfmeObjEESlot56() = 0;
	virtual void bfmeObjEESlot57() = 0;
	virtual void bfmeObjEESlot58() = 0;
	virtual void bfmeObjEESlot59() = 0;
	virtual void bfmeObjEESlot60() = 0;
	virtual void bfmeObjEESlot61() = 0;
	virtual void bfmeObjEESlot62() = 0;
	virtual void bfmeObjEESlot63() = 0;
	virtual void bfmeObjEESlot64() = 0;
	virtual void bfmeObjEESlot65() = 0;
	virtual void bfmeObjEESlot66() = 0;
	virtual void bfmeObjEESlot67() = 0;
	virtual void bfmeObjEESlot68() = 0;
	virtual void bfmeObjEESlot69() = 0;
	virtual void bfmeObjEESlot70() = 0;
	virtual void bfmeObjEESlot71() = 0;
	virtual void bfmeObjEESlot72() = 0;
	virtual void bfmeObjEESlot73() = 0;
	virtual void bfmeObjEESlot74() = 0;
	virtual void bfmeObjEESlot75() = 0;
	virtual void bfmeObjEESlot76() = 0;
	virtual void bfmeObjEESlot77() = 0;
	virtual void bfmeObjEESlot78() = 0;
	virtual void bfmeObjEESlot79() = 0;
	virtual void bfmeObjEESlot80() = 0;
	virtual void bfmeObjEESlot81() = 0;
	virtual void bfmeObjEESlot82() = 0;
	virtual void bfmeObjEESlot83() = 0;
	virtual void bfmeObjEESlot84() = 0;
	virtual void bfmeObjEESlot85() = 0;
	virtual void bfmeObjEESlot86() = 0;
	virtual void bfmeObjEESlot87() = 0;
	virtual void bfmeObjEESlot88() = 0;
	virtual void bfmeObjEESlot89() = 0;
	virtual void bfmeObjEESlot90() = 0;
};

// Renderer state at +0x278; its inline reset runs in the ctor and again after the list allocation.
struct Rva006EF850RenderState
{
	// ??0Rva006EF850RenderState@@QAE@XZ absent-from-retail
	Rva006EF850RenderState(void) { reset(); }

	// ?reset@Rva006EF850RenderState@@QAEXXZ absent-from-retail
	void reset(void)
	{
		m_field290 = 1.0f;
		m_field294 = 1.0f;
		m_field298 = 1.0f;
		m_field284 = 1.0f;
		m_field288 = 1.0f;
		m_field28c = 1.0f;
		m_field27c = 0;
		m_field278 = 1;
		m_field280 = 0;
	}

	UnsignedInt m_field278;
	UnsignedInt m_field27c;
	void *m_field280;
	float m_field284;
	float m_field288;
	float m_field28c;
	float m_field290;
	float m_field294;
	float m_field298;
};

class W3DDisplay : public BfmeObjEE
{
public:
	W3DDisplay(void);
	virtual ~W3DDisplay(void);

	static RTS3DScene *m_3DScene;
	static RTS2DScene *m_2DScene;
	static RTS3DInterfaceScene *m_3DInterfaceScene;	// retail 0x012F8060


private:
	bool m_initialized;
	void *m_myLight[4];
	void *m_secondLight[4];
	void *m_2DRender;
	UnsignedInt m_clipRegion[4];
	bool m_isClippedEnabled;
	float m_averageFPS;
	void *m_nativeDebugDisplay;
	void *m_field184;
	void *m_field188;
	void *m_displayStrings0[15];
	void *m_displayStrings1[25];
	void *m_displayStrings2[17];
	void *m_field270;
	void *m_field274;
	Rva006EF850RenderState m_renderState;
	std::vector<int> m_textureCategories;
public:
	BFME_TABLE_SLOT( bfmeObjEESlot01, BfmeObjEE, "?init@W3DDisplay@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot02, BfmeObjEE, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot03, BfmeObjEE, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot04, BfmeObjEE, "?reset@W3DDisplay@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot05, BfmeObjEE, "?forwardThenTransition@Chain006E85D0@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot06, BfmeObjEE, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot07, BfmeObjEE, "?draw@W3DDisplay@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot08, BfmeObjEE, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot09, BfmeObjEE, "?setWidth@W3DDisplay@@UAEXI@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot10, BfmeObjEE, "?setHeight@W3DDisplay@@UAEXI@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot11, BfmeObjEE, "?m@Gen_0040f520@@QAEHXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot12, BfmeObjEE, "?m@Gen_0040f530@@QAEHXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot13, BfmeObjEE, "?setHandleToKill@AudioEventRTS@@QAEXI@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot14, BfmeObjEE, "?m@Gen_0040f550@@QAEHXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot15, BfmeObjEE, "?setWindowed@Display@@UAEX_N@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot16, BfmeObjEE, "?getWindowed@Display@@UAE_NXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot17, BfmeObjEE, "?setDisplayMode@W3DDisplay@@UAE_NIII_N@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot18, BfmeObjEE, "?getDisplayModeCount@W3DDisplay@@UAEHXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot19, BfmeObjEE, "?rva006EB3E0@W3DDisplay@@UAEXHPAH00@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot20, BfmeObjEE, "?setGamma@W3DDisplay@@UAEXMMM_N@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot21, BfmeObjEE, "?testMinSpecRequirements@Display@@UAE_NPA_N00PAW4StaticGameLODLevel@@PAM@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot22, BfmeObjEE, "?rva006ECF80@W3DDisplay@@UAE_NXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot23, BfmeObjEE, "?rva006EE3F0@W3DDisplay@@UAEEPAURva006EE3F0Descriptor@@MMHHHH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot24, BfmeObjEE, "?update@Rva006EE520@@QAEXH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot25, BfmeObjEE, "?set@Rva0040F640Body@@QAEXABURva0040F640Vector@@@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot26, BfmeObjEE, "?rva006ECFE0@W3DDisplay@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot27, BfmeObjEE, "?bfmeTellDQ@BfmeThingDQ@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot28, BfmeObjEE, "?bfmeGoCS@BfmeThingCS@@QAEXPAVBfmeTargetCS@@@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot29, BfmeObjEE, "?getFirstView@Display@@UAEPAVView@@XZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot30, BfmeObjEE, "?getNextView@Display@@UAEPAVView@@PAV2@@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot31, BfmeObjEE, "?walk@BfmeHost40D9@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot32, BfmeObjEE, "?drawViews@Display@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot33, BfmeObjEE, "?createVideoBuffer@W3DDisplay@@UAEPAVVideoBuffer@@_N@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot34, BfmeObjEE, "?set@Gen_006ea580@@QAEXPBUGen_006ea580_Quad@@@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot35, BfmeObjEE, "?isClippingEnabled@W3DDisplay@@UAE_NXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot36, BfmeObjEE, "?enableClipping@W3DDisplay@@UAEX_N@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot37, BfmeObjEE, "?setTimeOfDay@W3DDisplay@@UAEXW4TimeOfDay@@@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot38, BfmeObjEE, "?createLightPulse@W3DDisplay@@UAEXPBUCoord3D@@PBURGBColor@@MMII@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot39, BfmeObjEE, "?rva006E9940@W3DDisplay@@UAEXM@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot40, BfmeObjEE, "?bfmeSetNearXM@BfmeBoardXM@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot41, BfmeObjEE, "?bfmeSetFarXM@BfmeBoardXM@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot42, BfmeObjEE, "?bfmeSetYB@BfmeOwnerYB@@QAEXHHHPAX@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot43, BfmeObjEE, "?bfmeGo1021D@BfmeD1021@@QAEXH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot44, BfmeObjEE, "?rva006E9B70@W3DDisplay@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot45, BfmeObjEE, "?drawLine@W3DDisplay@@UAEXMMMMMKK@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot46, BfmeObjEE, "?drawLine@W3DDisplay@@UAEXMMMMMK@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot47, BfmeObjEE, "?drawOpenRect@W3DDisplay@@UAEXMMMMMK@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot48, BfmeObjEE, "?drawFillRect@W3DDisplay@@UAEXMMMMH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot49, BfmeObjEE, "?rva006EBD20@W3DDisplay@@UAEXMMMMK@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot50, BfmeObjEE, "?drawRectClock@W3DDisplay@@UAEXMMMMMK@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot51, BfmeObjEE, "?drawRemainingRectClock@W3DDisplay@@UAEXMMMMMK@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot52, BfmeObjEE, "?draw@RadialImage006F1AC0@@QAEXPAVImage@@MMMMMK@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot53, BfmeObjEE, "?rva006F21B0@W3DDisplay@@UAEXPBVImage@@MMMMHH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot54, BfmeObjEE, "?rva006ECD30@W3DDisplay@@UAEXPAVImage@@MMMMH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot55, BfmeObjEE, "?method@Rva006E9B80@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot56, BfmeObjEE, "?drawImage@W3DDisplay@@UAEXPAVImage@@MMMMH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot57, BfmeObjEE, "?open@MovieOpen0040E3B0@@QAE_NVAsciiString@@HHH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot58, BfmeObjEE, "?play0040F780@MovieOpen0040E3B0@@QAE_NVAsciiString@@_NH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot59, BfmeObjEE, "?bfmeGoEE@BfmeObjEE@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot60, BfmeObjEE, "?isSet@Rva0040E080Holder@@QBE_NXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot61, BfmeObjEE, "?m@Gen_0040f4e0@@QAEDXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot62, BfmeObjEE, "?body@Rva0040F4F0Body@@QBEEXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot63, BfmeObjEE, "?bfmeCheckVM0@BfmeStrVM0@@QAE_NVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot64, BfmeObjEE, "?frame0040E9E0@MovieOpen0040E3B0@@QAEIH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot65, BfmeObjEE, "?set@Rva0040E090@@QAEXHH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot66, BfmeObjEE, "?m@Gen_0040e0c0@@QAEHXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot67, BfmeObjEE, "?setShroudLevel@W3DDisplay@@UAEXHHW4CellShroudStatus@@@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot68, BfmeObjEE, "?clearShroud@W3DDisplay@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot69, BfmeObjEE, "?setBorderShroudLevel@W3DDisplay@@UAEXE@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot70, BfmeObjEE, "?setShroudLevel30BC@W3DDisplay@@UAEXHHH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot71, BfmeObjEE, "?call006EA6C0@Rva006EA6C0TinyCluster@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot72, BfmeObjEE, "?setBorderShroudLevel30BC@W3DDisplay@@UAEXE@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot73, BfmeObjEE, "?takeScreenShot@W3DDisplay@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot74, BfmeObjEE, "?clamp_006eab10@@YG_NHH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot75, BfmeObjEE, "?toggleLetterBox@W3DDisplay@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot76, BfmeObjEE, "?enableLetterBox@W3DDisplay@@UAEX_N@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot77, BfmeObjEE, "?isLetterBoxFading@W3DDisplay@@UAE_NXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot78, BfmeObjEE, "?isLetterBoxed@W3DDisplay@@UAE_NXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot79, BfmeObjEE, "?bfmeSet@Gen0040F660@@QAEXVAsciiString@@@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot80, BfmeObjEE, "?Set_Velocity_Inheritance_Factor@ParticleEmitterClass@@QAEXM@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot81, BfmeObjEE, "?Set_Merge_Abort_Factor@StreakLineClass@@QAEXM@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot82, BfmeObjEE, "?getAverageFPS@W3DDisplay@@UAEMXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot83, BfmeObjEE, "?Rva009372D0Get@@YAHXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot84, BfmeObjEE, "?Rva006E9160Init@@YGXPAUGen_006e9160_Triple@@@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot85, BfmeObjEE, "?getClipSize@WeaponTemplate@@QBEHXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot86, BfmeObjEE, "?bfmeGoQC@@YGXPAX@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot87, BfmeObjEE, "?deleteViews@Display@@MAEXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot88, BfmeObjEE, "?bfmeGo976C@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeObjEESlot89, BfmeObjEE, "?rva006EE0C0@W3DDisplay@@UAEXH@Z" )
	BFME_TABLE_SLOT( bfmeObjEESlot90, BfmeObjEE, "?releaseEmpty@Gen006ECF10@@QAEXXZ" )
};

typedef char Rva006EF850SizeCheck[(sizeof(W3DDisplay) == 0x2A8) ? 1 : -1];

// ??0W3DDisplay@@QAE@XZ
W3DDisplay::W3DDisplay(void) :
	m_nativeDebugDisplay(0)
{
	m_field184 = 0;
	m_field188 = 0;
	m_initialized = false;

	m_3DScene = 0;
	m_2DScene = 0;
	m_3DInterfaceScene = 0;

	m_averageFPS = (float)TheWritableGlobalData->m_framesPerSecondLimit;

	for (int i = 0; i < 4; ++i) {
		m_myLight[i] = 0;
		m_secondLight[i] = 0;
	}
	m_2DRender = 0;
	m_isClippedEnabled = false;
	for (int i = 0; i < 4; ++i)
		m_clipRegion[i] = 0;

	for (int i = 0; i < 15; ++i)
		m_displayStrings0[i] = 0;
	for (int i = 0; i < 25; ++i)
		m_displayStrings1[i] = 0;
	for (int i = 0; i < 17; ++i)
		m_displayStrings2[i] = 0;

	m_field270 = 0;
	m_field274 = 0;
	RVA006EF850_PTR(TextureCategoryList, &CameraShakerSystem) = new TextureCategoryList;

	m_renderState.reset();
}
