// cl: /Iinputs/reference/shims/drawmodule /DNDEBUG /MD /EHsc /DBFME_MODULE_NO_MPO /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
#define DrawableModule ZeroHourDrawableModule  // BFME's own is in shims/drawmodule

// stlport
#define Matrix4x4 Matrix4

#include <stdlib.h>
#include <windows.h>
#include "Common/Thing.h"
#include "Common/ThingTemplate.h"
#include "Common/Xfer.h"
#include "GameClient/ClientRandomValue.h"
#include "GameClient/Color.h"
#include "GameClient/Drawable.h"
#include "GameClient/GameClient.h"
#include "GameLogic/GameLogic.h"
#include "W3DDevice/GameClient/W3DDisplay.h"
#include "Common/DrawModule.h"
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
// The slots W3DRopeDraw replaces in its retail vftable at 0x00D234E8.
#undef MAKE_STANDARD_MODULE_MACRO
#define MAKE_STANDARD_MODULE_MACRO( cls ) \
public: \
	static Module *friend_newModuleInstance( Thing *thing, const ModuleData *moduleData ) { return reinterpret_cast<Module *>( ::new cls( thing, moduleData ) ); } \
	BFME_TABLE_SLOT( drawModuleSlot02, DrawableModule, "?name@Rva0075A540Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot03, DrawableModule, "?xfer@W3DRopeDraw@@MAEXPAVXfer@@@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot04, DrawableModule, "?getModuleNameKey@W3DRopeDraw@@UBE?AW4NameKeyType@@XZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot09, DrawableModule, "?doDrawModule@W3DRopeDraw@@UAEXPBVMatrix3D@@@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot10, DrawableModule, "?setShadowsEnabled@W3DRopeDraw@@UAEX_N@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot11, DrawableModule, "?releaseShadows@W3DRopeDraw@@UAEXXZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot12, DrawableModule, "?allocateShadows@W3DRopeDraw@@UAEXXZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot32, DrawableModule, "?setFullyObscuredByShroud@W3DRopeDraw@@UAEX_N@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot35, DrawableModule, "?reactToTransformChange@W3DRopeDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot36, DrawableModule, "?reactToGeometryChange@W3DRopeDraw@@UAEXXZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot42, DrawableModule, "?getRopeDrawInterface@W3DRopeDraw@@UBEPBVRopeDrawInterface@@XZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot43, DrawableModule, "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" ) \
	virtual NameKeyType getModuleNameKey() const { static NameKeyType nk = NAMEKEY(#cls); return nk; } \
protected: \
	virtual void crc( Xfer *xfer ); \
	virtual void xfer( Xfer *xfer ); \
	virtual void loadPostProcess( void );
#include "W3DDevice/GameClient/Module/W3DRopeDraw.h"
#include "WW3D2/Line3D.h"
#include "W3DDevice/GameClient/W3DScene.h"
#include "Common/GameState.h"

// ??0W3DRopeDraw@@QAE@PAVThing@@PBVModuleData@@@Z
W3DRopeDraw::W3DRopeDraw(Thing *thing, const ModuleData *moduleData) : DrawModule(thing, moduleData)
{
	m_curLen = 0.0f;
	m_maxLen = 1.0f;
	m_width = 0.5f;
	m_color.red = 0.0f;
	m_color.green = 0.0f;
	m_color.blue = 0.0f;
	m_curSpeed = 0.0f;
	m_maxSpeed = 0.0f;
	m_accel = 0.0f;
	m_wobbleLen = m_maxLen;
	m_wobbleAmp = 0.0f;
	m_segments.clear();
	m_wobbleRate = 0.0f;
	m_curWobblePhase = 0.0f;
	m_curZOffset = 0.0f;
}
