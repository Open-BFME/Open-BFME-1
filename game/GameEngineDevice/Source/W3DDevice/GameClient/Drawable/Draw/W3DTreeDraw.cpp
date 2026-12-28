// cl: /Iinputs/reference/shims/drawmodule /DNDEBUG /DWIN32 /D_WINDOWS /DBFME_MODULE_NO_MPO /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Benchmark /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWAudio /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
#define DrawableModule ZeroHourDrawableModule  // BFME's own is in shims/drawmodule
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
#define __PLACEMENT_VEC_NEW_INLINE  // always.h/GameMemory.h define array placement-new themselves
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

// FILE: W3DTreeDraw.cpp ////////////////////////////////////////////////////////////////////////
// Author: Colin Day, December 2001
// Desc:   Tracer drawing
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <stdlib.h>

#include "Common/Thing.h"
#include "Common/ThingTemplate.h"
#include "Common/Xfer.h"
#include "GameLogic/Object.h"
#include "GameClient/Drawable.h"
#include "Common/DrawModule.h"
extern "C" void __identifier( "?name@Rva0077F1F0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0077F280Caller@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getClassMemoryPool@W3DTreeDraw@@CAPAVMemoryPool@@XZ" )() throw( ... );
extern "C" void __identifier( "?clear@Rva0077F270Class@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?body@Rva0077F200Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0077F210@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0077F220Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0077F230@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?body@Rva0077F260Body@@QAEXHHH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0077F240Noop@@YAXXZ" )() throw( ... );
// The slots W3DTreeDraw replaces in its retail vftable at 0x00D25BE8.
#undef MAKE_STANDARD_MODULE_MACRO
#define MAKE_STANDARD_MODULE_MACRO( cls ) \
public: \
	static Module *friend_newModuleInstance( Thing *thing, const ModuleData *moduleData ) { return reinterpret_cast<Module *>( ::new cls( thing, moduleData ) ); } \
	BFME_TABLE_SLOT( drawModuleSlot02, DrawableModule, "?name@Rva0077F1F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot03, DrawableModule, "?invoke@Rva0077F280Caller@@QAEXPAVFlagPairTarget@@@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot04, DrawableModule, "?getClassMemoryPool@W3DTreeDraw@@CAPAVMemoryPool@@XZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot09, DrawableModule, "?clear@Rva0077F270Class@@QAEXPAX@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot10, DrawableModule, "?body@Rva0077F200Body@@QAEXH@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot11, DrawableModule, "?Rva0077F210@@YAXXZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot12, DrawableModule, "?Rva0077F220Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( drawModuleSlot32, DrawableModule, "?Rva0077F230@@YGXH@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot35, DrawableModule, "?body@Rva0077F260Body@@QAEXHHH@Z" ) \
	BFME_TABLE_SLOT( drawModuleSlot36, DrawableModule, "?Rva0077F240Noop@@YAXXZ" ) \
	virtual NameKeyType getModuleNameKey() const { static NameKeyType nk = NAMEKEY(#cls); return nk; } \
protected: \
	virtual void crc( Xfer *xfer ); \
	virtual void xfer( Xfer *xfer ); \
	virtual void loadPostProcess( void );
#include "W3DDevice/GameClient/Module/W3DTreeDraw.h"
#include "W3DDevice/GameClient/BaseHeightMap.h"

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngineDevice/Source/W3DDevice/GameClient/W3DTreeDrawModuleDataConstructorThunk.cpp
// ??0W3DTreeDrawModuleData@@QAE@XZ: retail body 0x0077F360 lives in game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DTreeDrawModuleData.cpp; the Zero Hour body here was a second strong definition.

//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/W3DTreeDrawModuleDataDestructorThunk.cpp
// ??1W3DTreeDrawModuleData@@UAE@XZ: retail body 0x0077F460 lives in game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DTreeDrawModuleData.cpp; the Zero Hour body here was a second strong definition.

//-------------------------------------------------------------------------------------------------
// ?buildFieldParse@W3DTreeDrawModuleData@@ present-unmatched
void W3DTreeDrawModuleData::buildFieldParse(MultiIniFieldParse& p) 
{
  ModuleData::buildFieldParse(p);
	static const FieldParse dataFieldParse[] = 
	{
		{ "ModelName", INI::parseAsciiString, NULL, offsetof(W3DTreeDrawModuleData, m_modelName) },
		{ "TextureName", INI::parseAsciiString, NULL, offsetof(W3DTreeDrawModuleData, m_textureName) },
		{ "MoveOutwardTime", INI::parseDurationUnsignedInt, NULL, offsetof(W3DTreeDrawModuleData, m_framesToMoveOutward) },
		{ "MoveInwardTime", INI::parseDurationUnsignedInt, NULL, offsetof(W3DTreeDrawModuleData, m_framesToMoveInward) },
		{ "MoveOutwardDistanceFactor", INI::parseReal, NULL, offsetof(W3DTreeDrawModuleData, m_maxOutwardMovement) },
		{ "DarkeningFactor", INI::parseReal, NULL, offsetof(W3DTreeDrawModuleData, m_darkening) },

// Topple parameters [7/7/2003]		
		{ "ToppleFX",	INI::parseFXList, NULL, offsetof( W3DTreeDrawModuleData, m_toppleFX ) },
		{ "BounceFX",	INI::parseFXList, NULL, offsetof( W3DTreeDrawModuleData, m_bounceFX ) },
		{ "StumpName",	INI::parseAsciiString, NULL, offsetof( W3DTreeDrawModuleData, m_stumpName ) },
		{ "KillWhenFinishedToppling",	INI::parseBool, NULL, offsetof( W3DTreeDrawModuleData, m_killWhenToppled ) },
		{ "DoTopple",	INI::parseBool, NULL, offsetof( W3DTreeDrawModuleData, m_doTopple ) },
		{ "InitialVelocityPercent",	INI::parsePercentToReal, NULL, offsetof( W3DTreeDrawModuleData, m_initialVelocityPercent ) },
		{ "InitialAccelPercent",	INI::parsePercentToReal, NULL, offsetof( W3DTreeDrawModuleData, m_initialAccelPercent ) },
		{ "BounceVelocityPercent",	INI::parsePercentToReal, NULL, offsetof( W3DTreeDrawModuleData, m_bounceVelocityPercent ) },
    { "MinimumToppleSpeed",	INI::parsePositiveNonZeroReal, NULL, offsetof( W3DTreeDrawModuleData, m_minimumToppleSpeed ) },
    { "SinkDistance",	INI::parsePositiveNonZeroReal, NULL, offsetof( W3DTreeDrawModuleData, m_sinkDistance ) },
		{ "SinkTime", INI::parseDurationUnsignedInt, NULL, offsetof(W3DTreeDrawModuleData, m_sinkFrames) },
		{ "DoShadow",	INI::parseBool, NULL, offsetof( W3DTreeDrawModuleData, m_doShadow ) },
		{ 0, 0, 0, 0 }
	};
  p.add(dataFieldParse);
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// The module hierarchy needs BFME_MODULE_NO_MPO on this file's own cl line:
// retail's Module has no MemoryPoolObject base, so BehaviorModule spans 0x0C
// and the second vtable store lands there, where the wider layout puts a
// fourth vptr at +0x04 and shifts everything after it.
W3DTreeDraw::W3DTreeDraw( Thing *thing, const ModuleData* moduleData ) : DrawModule( thing, moduleData ),
m_treeAdded(false)
{

}  // end W3DTreeDraw


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DTreeDraw::~W3DTreeDraw( void )
{
}

//-------------------------------------------------------------------------------------------------
// ?reactToTransformChange@W3DTreeDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z present-unmatched
void W3DTreeDraw::reactToTransformChange( const Matrix3D *oldMtx, 
																							 const Coord3D *oldPos, 
																							 Real oldAngle )
{
	Drawable *draw = getDrawable();
	if (m_treeAdded) {
		return;
	}
	if (draw->getPosition()->x==0.0f && draw->getPosition()->y == 0.0f) {
		return;
	}
	m_treeAdded = true;
	const W3DTreeDrawModuleData *moduleData = getW3DTreeDrawModuleData();
	if (!moduleData) {
		return;
	}
	Real scale = draw->getScale();
	Real scaleRandomness = draw->getTemplate()->getInstanceScaleFuzziness();
	scaleRandomness = 0.0f; // We use the scale fuzziness inside WB to generate random scales, so they don't change at load time. jba. [4/22/2003]
	TheTerrainRenderObject->addTree(draw->getID(), *draw->getPosition(),
		scale, draw->getOrientation(), scaleRandomness, moduleData);
	
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ?doDrawModule@W3DTreeDraw@@UAEXPBVMatrix3D@@@Z present-unmatched
void W3DTreeDraw::doDrawModule(const Matrix3D* transformMtx)
{

	return;

}

// ------------------------------------------------------------------------------------------------
/** CRC */
// ------------------------------------------------------------------------------------------------
// ?crc@W3DTreeDraw@@MAEXPAVXfer@@@Z present-unmatched
void W3DTreeDraw::crc( Xfer *xfer )
{

	// extend base class
	DrawModule::crc( xfer );

}  // end crc

// ------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
// ------------------------------------------------------------------------------------------------
// ?xfer@W3DTreeDraw@@MAEXPAVXfer@@@Z present-unmatched
void W3DTreeDraw::xfer( Xfer *xfer )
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
// ?loadPostProcess@W3DTreeDraw@@MAEXXZ present-unmatched
void W3DTreeDraw::loadPostProcess( void )
{

	// extend base class
	DrawModule::loadPostProcess();

}  // end loadPostProcess

