// cl: /Iinputs/reference/shims/drawmodule /DNDEBUG /MD /EHsc /DBFME_MODULE_NO_MPO /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Igame/Libraries/Source/WWVegas /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
#define DrawableModule ZeroHourDrawableModule  // BFME's own is in shims/drawmodule
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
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

// FILE: W3DRopeDraw.cpp ////////////////////////////////////////////////////////////////////////
// Author: Steven Johnson, Aug 2002
// Desc:   Rope drawing
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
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
#define W3DMPO_GLUE(ARGCLASS)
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
#undef W3DMPO_GLUE
#include "WW3D2/Line3D.h"
#include "W3DDevice/GameClient/W3DScene.h"
#include "Common/GameState.h"

class BFMERopeDrawable
{
public:
	const Coord3D *getPosition() const;
};

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

// The exact retail constructor is emitted by W3DRopeDrawCtor.cpp.

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DRopeDraw::buildSegments()
{
	DEBUG_ASSERTCRASH(m_segments.empty(), ("Hmmn, not empty"));
	m_segments.clear();

	Int numSegs = ceil(m_maxLen / m_wobbleLen);
	Real eachLen = m_maxLen / (Real)numSegs;
	Coord3D pos = *((const BFMERopeDrawable *)getDrawable())->getPosition();
	for (int i = 0; i < numSegs; ++i, pos.z += eachLen)
	{
		SegInfo info;

#line 74 "F:\\bfme\\Code\\gameenginedevice\\Source\\W3DDevice\\GameClient\\Drawable\\W3DRopeDraw.cpp"
		Real axis = GameClientRandomValueReal(0, 2*PI);
#line 84
		info.wobbleAxisX = Cos(axis);
		info.wobbleAxisY = Sin(axis);
		info.line = NEW Line3DClass( Vector3(pos.x,pos.y,pos.z),
																	 Vector3(pos.x,pos.y,pos.z+eachLen),
																	 m_width * 0.5f,  // width
																	 m_color.red,  // red
																	 m_color.green,  // green
																	 m_color.blue,  // blue
																	 1.0f );  // transparency

		info.softLine = NEW Line3DClass( Vector3(pos.x,pos.y,pos.z),
																	 Vector3(pos.x,pos.y,pos.z+eachLen),
																	 m_width,  // width
																	 m_color.red,  // red
																	 m_color.green,  // green
																	 m_color.blue,  // blue
																	 0.5f );  // transparency

		W3DDisplay::m_3DScene->Add_Render_Object( info.line );
		W3DDisplay::m_3DScene->Add_Render_Object( info.softLine );
		m_segments.push_back(info);
	}
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/W3DRopeDrawDestructorThunk.cpp
// ?tossSegments@W3DRopeDraw@@AAEXXZ: retail body 0x0075A660 lives in game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DRopeDrawDestructorThunk.cpp; the Zero Hour body here was a second strong definition.


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: this TU
// ?initRopeParms@W3DRopeDraw@@UAEXMMABURGBColor@@MMM@Z
static const Real &bfmeMax(const Real &a, const Real &b)
{
	return a > b ? a : b;
}

static const Real &bfmeMin(const Real &a, const Real &b)
{
	return a < b ? a : b;
}

void W3DRopeDraw::initRopeParms(Real length, Real width, const RGBColor& color, Real wobbleLen, Real wobbleAmp, Real wobbleRate)
{
	const Real one = 1.0f;
	m_maxLen = bfmeMax(one, length);
	m_curLen = 0.0f;
	m_width = width;
	m_color = color;
	m_wobbleLen = bfmeMin(m_maxLen, wobbleLen);
	m_wobbleAmp = wobbleAmp;
	m_wobbleRate = wobbleRate;
	m_curZOffset = 0.0f;

	tossSegments();
	buildSegments();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DRopeDraw::setRopeCurLen(Real length)
{ 
	m_curLen = length; 
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DRopeDraw::setRopeSpeed(Real curSpeed, Real maxSpeed, Real accel)
{ 
	m_curSpeed = curSpeed; 
	m_maxSpeed = maxSpeed; 
	m_accel = accel;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ??1W3DRopeDraw@@MAE@XZ present-unmatched
W3DRopeDraw::~W3DRopeDraw()
{
	tossSegments();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DRopeDraw::doDrawModule(const Matrix3D* transformMtx)
{
	if (m_segments.empty())
	{
		buildSegments();
	}

	if (!m_segments.empty())
	{
		Real deflection = Sin(m_curWobblePhase) * m_wobbleAmp;
		const Coord3D* pos = ((const BFMERopeDrawable *)getDrawable())->getPosition();
		Vector3 start(pos->x, pos->y, pos->z + m_curZOffset);
		Real eachLen = m_curLen / m_segments.size();
		for (std::vector<SegInfo>::iterator it = m_segments.begin(); it != m_segments.end(); ++it)
		{
			Vector3 end(pos->x + deflection*it->wobbleAxisX, pos->y + deflection*it->wobbleAxisY, start.Z - eachLen);
			if (it->line)
				(it->line)->Reset(start, end);
			if (it->softLine)
				(it->softLine)->Reset(start, end);
			start = end;
		}
	}

	m_curWobblePhase += m_wobbleRate;
	if (m_curWobblePhase > 2*PI)
		m_curWobblePhase -= 2*PI;

	m_curZOffset += m_curSpeed;
	m_curSpeed += m_accel;
	if (m_curSpeed > m_maxSpeed)
		m_curSpeed = m_maxSpeed;
	else if (m_curSpeed < -m_maxSpeed)
		m_curSpeed = -m_maxSpeed;
}

// ------------------------------------------------------------------------------------------------
/** CRC */
// ------------------------------------------------------------------------------------------------
void W3DRopeDraw::crc( Xfer *xfer )
{

	// extend base class
	DrawModule::crc( xfer );

}  // end crc

// ------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
// ------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/W3DRopeDrawDestructorThunk.cpp
// ?xfer@W3DRopeDraw@@MAEXPAVXfer@@@Z: retail body 0x0075A7F0 lives in game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DRopeDrawDestructorThunk.cpp; the Zero Hour body here was a second strong definition.

// ------------------------------------------------------------------------------------------------
/** Load post process */
// ------------------------------------------------------------------------------------------------
// ?loadPostProcess@W3DRopeDraw@@MAEXXZ present-unmatched
void W3DRopeDraw::loadPostProcess( void )
{

	// extend base class
	DrawModule::loadPostProcess();

}  // end loadPostProcess
