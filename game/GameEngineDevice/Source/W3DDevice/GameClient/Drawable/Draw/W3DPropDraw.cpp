// cl: /Iinputs/reference/shims/drawmodule /DBFME_MODULE_NO_MPO /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/snapshotinline /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
#define DrawableModule ZeroHourDrawableModule  // BFME's own is in shims/drawmodule
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
#define __PLACEMENT_VEC_NEW_INLINE  // always.h/GameMemory.h define array placement-new themselves
// stlport
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// FILE: W3DPropDraw.cpp ////////////////////////////////////////////////////////////////////////
// Author: John Ahlquist, June 2--3
// Desc:   Simple prop drawing code.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>

#include "Common/Thing.h"
#include "Common/ThingTemplate.h"
#include "Common/Xfer.h"
#include "GameLogic/Object.h"
#include "GameClient/Drawable.h"
// The retail getModuleNameKey (0x007593C0) is matched in ModuleNameKeys_02.cpp;
// declare it here so the vtable refers to that body instead of an inline copy.
#include "Common/DrawModule.h"
extern "C" void __identifier( "?name@Rva007592F0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00759370Caller@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@W3DPropDraw@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?Rva00759360@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?body@Rva00759300Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00759310Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00759320NoOp@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00759330Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?reactToTransformChange@W3DPropDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00759340Noop@@YAXXZ" )() throw( ... );
// getModuleNameKey is only declared: ModuleNameKeys_02.cpp has the matched body.
// The slots W3DPropDraw replaces in its retail vftable at 0x00D23068.
#undef MAKE_STANDARD_MODULE_MACRO
#define MAKE_STANDARD_MODULE_MACRO( cls ) \
public: \
	static Module *friend_newModuleInstance( Thing *thing, const ModuleData *moduleData ) { return reinterpret_cast<Module *>( ::new cls( thing, moduleData ) ); } \
	BFME_TABLE_SLOT( drawModuleSlot02, DrawableModule, "?name@Rva007592F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot03, DrawableModule, "?invoke@Rva00759370Caller@@QAEXPAVFlagPairTarget@@@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot04, DrawableModule, "?getModuleNameKey@W3DPropDraw@@UBE?AW4NameKeyType@@XZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot09, DrawableModule, "?Rva00759360@@YGXPAX@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot10, DrawableModule, "?body@Rva00759300Body@@QAEXH@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot11, DrawableModule, "?Rva00759310Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot12, DrawableModule, "?rva00759320NoOp@@YAXXZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot32, DrawableModule, "?body@Rva00759330Body@@QAEXH@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot35, DrawableModule, "?reactToTransformChange@W3DPropDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot36, DrawableModule, "?Rva00759340Noop@@YAXXZ" ) \
	virtual NameKeyType getModuleNameKey() const; \
protected: \
	virtual void crc( Xfer *xfer ); \
	virtual void xfer( Xfer *xfer ); \
	virtual void loadPostProcess( void );
#include "W3DDevice/GameClient/Module/W3DPropDraw.h"
#include "W3DDevice/GameClient/BaseHeightMap.h"

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

//-------------------------------------------------------------------------------------------------
// ??0W3DPropDrawModuleData@@ present-unmatched
W3DPropDrawModuleData::W3DPropDrawModuleData() 
{
}

//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/W3DPropDrawModuleDataDestructorThunk.cpp
// ??1W3DPropDrawModuleData@@ present-unmatched
W3DPropDrawModuleData::~W3DPropDrawModuleData()
{
}

//-------------------------------------------------------------------------------------------------
// ?buildFieldParse@W3DPropDrawModuleData@@ present-unmatched
void W3DPropDrawModuleData::buildFieldParse(MultiIniFieldParse& p) 
{
  ModuleData::buildFieldParse(p);
	static const FieldParse dataFieldParse[] = 
	{
		{ "ModelName", INI::parseAsciiString, NULL, offsetof(W3DPropDrawModuleData, m_modelName) },
		
		{ 0, 0, 0, 0 }
	};
  p.add(dataFieldParse);
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// BFME's Module derives from Snapshot alone, so this class stores ONE vftable
// and m_propAdded lands at +0x0C. With MemoryPoolObject still in the base list
// the ctor stored two vptrs (+0x00 and +0x04) and pushed the flag to +0x10 --
// four differing bytes, all of them that shift. Hence /DBFME_MODULE_NO_MPO on
// the cl line above. The lever is per-file, not per-family: BFME ships both
// module layouts, and the same define is wrong for the Upgrade family.
W3DPropDraw::W3DPropDraw( Thing *thing, const ModuleData* moduleData ) : DrawModule( thing, moduleData ),
m_propAdded(false)
{

}  // end W3DPropDraw


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ??1W3DPropDraw@@MAE@XZ
W3DPropDraw::~W3DPropDraw( void )
{
}

// ?reactToTransformChange@W3DPropDraw@@ is defined in W3DPropDrawReactToTransformChange.cpp (retail 0x00759560)

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ?doDrawModule@W3DPropDraw@@ present-unmatched
void W3DPropDraw::doDrawModule(const Matrix3D* transformMtx)
{

	return;

}

// ------------------------------------------------------------------------------------------------
/** CRC */
// ------------------------------------------------------------------------------------------------
// ?crc@W3DPropDraw@@ present-unmatched
void W3DPropDraw::crc( Xfer *xfer )
{

	// extend base class
	DrawModule::crc( xfer );

}  // end crc

// ------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
// ------------------------------------------------------------------------------------------------
// ?xfer@W3DPropDraw@@ present-unmatched
void W3DPropDraw::xfer( Xfer *xfer )
{

	// version
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	// extend base class
	DrawModule::xfer( xfer );

	// no data to save here, nobody will ever notice

}  // end xfer

// ------------------------------------------------------------------------------------------------
/** Load post process */
// ------------------------------------------------------------------------------------------------
// ?loadPostProcess@W3DPropDraw@@ present-unmatched
void W3DPropDraw::loadPostProcess( void )
{

	// extend base class
	DrawModule::loadPostProcess();

}  // end loadPostProcess
