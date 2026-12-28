// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/w3dgameclientwindowmanager /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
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

// FILE: W3DGameClient.cpp /////////////////////////////////////////////////
//
// W3DImplementaion of the GameClient.  If there were a client/server
// architecture, this game interface could be thought of as the "client"
// that the user uses to interact with the logic of the game world which
// would be known as the "server"
//
// Author: Colin Day, April 2001
//
///////////////////////////////////////////////////////////////////////////////

// SYSTEM INCLUDES ////////////////////////////////////////////////////////////
#include <stdlib.h>

// BFME's placement delete for Drawable calls the CRT free import directly.
// The reference pool macro routes it through ::operator delete, which lands at
// a different retail body.  Override it before any transitive include can
// instantiate Drawable's inline pool glue.
#include "Common/GameMemory.h"
extern "C" void __identifier("?setTimeOfDay@WaterRenderObjClass@@QAEXW4TimeOfDay@@@Z")() throw(...);
#pragma push_macro("MEMORY_POOL_GLUE_WITHOUT_GCMP")
#undef MEMORY_POOL_GLUE_WITHOUT_GCMP
extern "C" void free(void *);
#define MEMORY_POOL_GLUE_WITHOUT_GCMP(ARGCLASS) \
protected: \
	virtual ~ARGCLASS(); \
public: \
	enum ARGCLASS##MagicEnum { ARGCLASS##_GLUE_NOT_IMPLEMENTED = 0 }; \
public: \
	inline void *operator new(size_t s, ARGCLASS##MagicEnum e DECLARE_LITERALSTRING_ARG2) \
	{ \
		DEBUG_ASSERTCRASH(s == sizeof(ARGCLASS), ("The wrong operator new is being called; ensure all objects in the hierarchy have MemoryPoolGlue set up correctly")); \
		return MP_GLUE_ALLOCATE(ARGCLASS); \
	} \
public: \
	inline void operator delete(void *p, ARGCLASS##MagicEnum e DECLARE_LITERALSTRING_ARG2) \
	{ \
		free(p); \
	} \
protected: \
	inline void *operator new(size_t s) \
	{ \
		DEBUG_ASSERTCRASH(s == sizeof(ARGCLASS), ("The wrong operator new is being called; ensure all objects in the hierarchy have MemoryPoolGlue set up correctly")); \
		return ::operator new(s); \
	} \
	inline void operator delete(void *p) \
	{ \
		::operator delete(p); \
	} \
private: \
	virtual MemoryPool *getObjectMemoryPool() \
	{ \
		return ARGCLASS::getClassMemoryPool(); \
	} \
public:
#undef MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE
#define MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(ARGCLASS, ARGPOOLNAME) \
	MEMORY_POOL_GLUE_WITHOUT_GCMP(ARGCLASS) \
	GCMP_FIND(ARGCLASS, ARGPOOLNAME)
#include "GameClient/Drawable.h"
#pragma pop_macro("MEMORY_POOL_GLUE_WITHOUT_GCMP")

// USER INCLUDES //////////////////////////////////////////////////////////////

#include "Common/GameType.h"
#include "Common/STLTypedefs.h"
#include "Common/SubsystemInterface.h"

#define _SNOW_H_
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Snow.h
class SnowManager : public SubsystemInterface
{
public:
	SnowManager();
	virtual ~SnowManager();
	virtual void init();
	virtual void reset();
	virtual void updateIniSettings();

private:
	unsigned char m_retailData[ 0x60 ];
};

#define _W3DSNOW_H_
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DSnow.h
class W3DSnowManager : public SnowManager
{
public:
	W3DSnowManager();
	virtual ~W3DSnowManager();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void updateIniSettings();

private:
	unsigned char m_retailData[ 0x34 ];
};

typedef char BFMERetailSnowManagerSizeCheck[ sizeof( SnowManager ) == 0x68 ? 1 : -1 ];
typedef char BFMERetailW3DSnowManagerSizeCheck[ sizeof( W3DSnowManager ) == 0x9c ? 1 : -1 ];

#define __TERRAINVISUAL_H_
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/TerrainVisual.h
class TerrainVisual
{
public:
	virtual void anchor();

private:
	unsigned char m_retailData[ 0x0c ];
};

#define __W3DTERRAINVISUAL_H_
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DTerrainVisual.h
class W3DTerrainVisual : public TerrainVisual
{
public:
	W3DTerrainVisual();
	virtual ~W3DTerrainVisual();

private:
	unsigned char m_retailData[ 0x10 ];
};

typedef char BFMERetailTerrainVisualSizeCheck[ sizeof( TerrainVisual ) == 0x10 ? 1 : -1 ];
typedef char BFMERetailW3DTerrainVisualSizeCheck[ sizeof( W3DTerrainVisual ) == 0x20 ? 1 : -1 ];

#define _IN_GAME_UI_H_
class Drawable;
typedef std::list< Drawable * > DrawableList;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/InGameUI.h
class InGameUI
{
public:
	virtual void anchor();

private:
	char m_data[ 0x13a8 ];
};

#include "Common/ThingTemplate.h"
#include "Common/ThingFactory.h"
#include "Common/ModuleFactory.h"
#include "Common/RandomValue.h"
#include "Common/GlobalData.h"
#include "Common/GameLOD.h"
#include "GameClient/GameClient.h"
#include "GameClient/GameFont.h"
#include "GameClient/ParticleSys.h"
#include "GameClient/RayEffect.h"
#include "W3DDevice/GameClient/W3DAssetManager.h"
#include "W3DDevice/GameClient/W3DView.h"
#include "W3DDevice/GameClient/W3DWater.h"

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);


// The placement delete is inline in the pool-glue macro.  This TU owns the
// retail shared body, so keep its COMDAT emitted even though no constructor in
// this source has an exception path that ODR-uses it.
void (*bfmeDrawablePlacementDeleteAnchor)(void *, Drawable::DrawableMagicEnum) =
	&Drawable::operator delete;

#define __W3DINGAMEUI_H_
class View;
class RenderObjClass;
class HAnimClass;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DInGameUI.h
class W3DInGameUI : public InGameUI
{
public:
	W3DInGameUI();
	virtual ~W3DInGameUI();
	virtual void init();
	virtual void update();
	virtual void reset();
	virtual void draw();

protected:
	virtual View *createView();
	virtual void drawSelectionRegion();
	virtual void drawMoveHints( View *view );
	virtual void drawAttackHints( View *view );
	virtual void drawPlaceAngle( View *view );

private:
	enum { MAX_RETAIL_MOVE_HINTS = 25 };
	RenderObjClass *m_moveHintRenderObj[ MAX_RETAIL_MOVE_HINTS ];
	HAnimClass *m_moveHintAnim[ MAX_RETAIL_MOVE_HINTS ];
	RenderObjClass *m_buildingPlacementAnchor;
	RenderObjClass *m_buildingPlacementArrow;
};

#define __W3DGAMEFONT_H_
class BFMERetailFontLibrary : public FontLibrary
{
public:
	BFME_TABLE_BASE
	BFMERetailFontLibrary();
	BFME_TABLE_SLOT( anchor, BFMERetailFontLibrary, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )

private:
	char m_data[ 24 ];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DGameFont.h
class W3DFontLibrary : public BFMERetailFontLibrary
{
protected:
	Bool loadFontData( GameFont *font );
};

#define __KEYBOARD_H_
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Keyboard.h
class Keyboard : public SubsystemInterface
{
public:
	Keyboard();
	virtual ~Keyboard();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual Bool getCapsState() = 0;

private:
	unsigned char m_retailData[ 0xe14 ];
};

#define __WIN32DIKEYBOARD_H_
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/Win32Device/GameClient/Win32DIKeyboard.h
class DirectInputKeyboard : public Keyboard
{
public:
	DirectInputKeyboard();
	virtual ~DirectInputKeyboard();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual Bool getCapsState();

private:
	unsigned char m_retailData[ 8 ];
};

typedef char BFMERetailKeyboardSizeCheck[ sizeof( Keyboard ) == 0xe1c ? 1 : -1 ];
typedef char BFMERetailDirectInputKeyboardSizeCheck[ sizeof( DirectInputKeyboard ) == 0xe24 ? 1 : -1 ];

#include "W3DDevice/GameClient/W3DGameClient.h"
#include "W3DDevice/GameClient/W3DStatusCircle.h"
#include "W3DDevice/GameClient/W3DScene.h"
#include "W3DDevice/GameClient/W3DShadow.h"
#include "W3DDevice/GameClient/heightmap.h"
#include "WW3D2/Part_emt.h"
#include "WW3D2/HAnim.h"
#include "WW3D2/HTree.h"
#include "WW3D2/AnimObj.h"  ///< @todo superhack for demo, remove!

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ??0W3DGameClient@@QAE@XZ present-unmatched
W3DGameClient::W3DGameClient()
{

}  // end W3DGameClient

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ??1W3DGameClient@@UAE@XZ present-unmatched
W3DGameClient::~W3DGameClient()
{

}  // end ~W3DGameClient

//-------------------------------------------------------------------------------------------------
/** Initialize resources for the w3d game client */
//-------------------------------------------------------------------------------------------------
void W3DGameClient::init( void )
{

	// extending initialization routine
	GameClient::init();

}  // end init

//-------------------------------------------------------------------------------------------------
/** Per frame udpate, note we are extending functionality */
//-------------------------------------------------------------------------------------------------
void W3DGameClient::update( void )
{

	// call base
	GameClient::update();

}  // end update

//-------------------------------------------------------------------------------------------------
/** Reset this device client system.  Note we are extending reset functionality from
	* the device independent client */
//-------------------------------------------------------------------------------------------------
void W3DGameClient::reset( void )
{

	// call base class
	GameClient::reset();

}  // end reset

//-------------------------------------------------------------------------------------------------
/** allocate a new drawable using the thing template for initialization.
	* if we want to have the thing manager actually contain the pools of
	* object and drawable storage it seems OK to have it be friends with the
	* GameLogic/Client for those purposes, or we could put the allocation pools
	* in the GameLogic and GameClient themselves */
//-------------------------------------------------------------------------------------------------
// ?friend_createDrawable@W3DGameClient@@UAEPAVDrawable@@PBVThingTemplate@@W4DrawableStatus@@@Z present-unmatched
class BFMERetailDrawable
{
public:
	BFMERetailDrawable( const ThingTemplate *tmplate, DrawableStatus statusBits, Int unknown );

private:
	unsigned char m_retailData[ 0x3d4 ];
};

Drawable *W3DGameClient::friend_createDrawable( const ThingTemplate *tmplate,
																								DrawableStatus statusBits )
{
	Drawable *draw = NULL;

	// sanity
	if( tmplate == NULL )
		return NULL;
	
	draw = (Drawable *)new BFMERetailDrawable( tmplate, statusBits, -1 );

	return draw;

}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DGameClient::addScorch(const Coord3D *pos, Real radius, Scorches type)
{
	if (TheTerrainRenderObject) 
	{
		Vector3 loc(pos->x, pos->y, pos->z);
		TheTerrainRenderObject->addScorch(loc, radius, type);
	}
}

//-------------------------------------------------------------------------------------------------
/** create an effect that requires a start and end location */
//-------------------------------------------------------------------------------------------------
class BFMEThingFactory : public ThingFactory
{
public:
	Drawable *newDrawable(const ThingTemplate *tmplate, DrawableStatus statusBits, Int drawableID);
};

void W3DGameClient::createRayEffectByTemplate( const Coord3D *start, 
																		 const Coord3D *end, 
																		 const ThingTemplate* tmpl )
{
	Drawable *draw = ((BFMEThingFactory *)TheThingFactory)->newDrawable(tmpl, DRAWABLE_STATUS_NONE, -1);

	if( draw )
	{
		Coord3D pos;

		// add to world, the location of the drawable is at the midpoint of laser
		pos.x = (end->x - start->x) * 0.5f + start->x;
		pos.y = (end->y - start->y) * 0.5f + start->y;
		pos.z = (end->z - start->z) * 0.5f + start->z;
		draw->setPosition( &pos );

		// add this ray effect to the list of ray effects
		TheRayEffects->addRayEffect( draw, start, end );
			
	}  // end if

}  // end createRayEffectByTemplate

//-------------------------------------------------------------------------------------------------
/**  Tell all the drawables what time of day it is now */
//-------------------------------------------------------------------------------------------------
class W3DGameClientWaterShim
{
public:
	__forceinline void setTimeOfDay(TimeOfDay a0) { union { void (*raw)(); void (W3DGameClientWaterShim::*call)(TimeOfDay); } u; u.raw = __identifier("?setTimeOfDay@WaterRenderObjClass@@QAEXW4TimeOfDay@@@Z"); (this->*u.call)(a0); }
};

extern "C" void __identifier("?setTimeOfDay@W3DShadowManager@@QAEXW4TimeOfDay@@@Z")() throw(...);

class W3DGameClientShadowShim
{
public:
	__forceinline void setTimeOfDay(TimeOfDay tod)
	{
		union { void (*symbol)(); void (W3DGameClientShadowShim::*member)(TimeOfDay); } call;
		call.symbol = &__identifier("?setTimeOfDay@W3DShadowManager@@QAEXW4TimeOfDay@@@Z");
		(this->*call.member)(tod);
	}
};

class W3DGameClientDisplayShim
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void slot17() = 0;
	virtual void slot18() = 0;
	virtual void slot19() = 0;
	virtual void slot20() = 0;
	virtual void slot21() = 0;
	virtual void slot22() = 0;
	virtual void slot23() = 0;
	virtual void slot24() = 0;
	virtual void slot25() = 0;
	virtual void slot26() = 0;
	virtual void slot27() = 0;
	virtual void slot28() = 0;
	virtual void slot29() = 0;
	virtual void slot30() = 0;
	virtual void slot31() = 0;
	virtual void slot32() = 0;
	virtual void slot33() = 0;
	virtual void slot34() = 0;
	virtual void slot35() = 0;
	virtual void slot36() = 0;
	virtual void setTimeOfDay(TimeOfDay tod) = 0;
};

void W3DGameClient::setTimeOfDay( TimeOfDay tod )
{
	void *water = TheWaterRenderObj;
	if (water)
		((W3DGameClientWaterShim *)water)->setTimeOfDay(tod);
	void *shadow = TheW3DShadowManager;
	if (shadow)
		((W3DGameClientShadowShim *)shadow)->setTimeOfDay(tod);
	void *display = TheDisplay;
	((W3DGameClientDisplayShim *)display)->setTimeOfDay(tod);
}  // end setTimeOfDay


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DGameClient::setTeamColor(Int red, Int green, Int blue)
{

	W3DStatusCircle::setColor(red, green, blue);

}  // end setTeamColor

//-------------------------------------------------------------------------------------------------
/** temporary entry point for adjusting LOD for development testing. */
//-------------------------------------------------------------------------------------------------
// ?adjustLOD@W3DGameClient@@UAEXH@Z present-unmatched
void W3DGameClient::adjustLOD( Int adj ) 
{
	if (TheGlobalData == NULL) 
		return;

	TheWritableGlobalData->m_textureReductionFactor += adj;

	if (TheWritableGlobalData->m_textureReductionFactor > 4)
		TheWritableGlobalData->m_textureReductionFactor = 4;	//16x less resolution is probably enough.
	if (TheWritableGlobalData->m_textureReductionFactor < 0)
		TheWritableGlobalData->m_textureReductionFactor = 0;

	if (WW3D::Get_Texture_Reduction() != TheWritableGlobalData->m_textureReductionFactor)
	{	WW3D::Set_Texture_Reduction(TheWritableGlobalData->m_textureReductionFactor,32);
		TheGameLODManager->setCurrentTextureReduction(TheWritableGlobalData->m_textureReductionFactor);
		if( TheTerrainRenderObject ) 
  			TheTerrainRenderObject->setTextureLOD( TheWritableGlobalData->m_textureReductionFactor );
	}

}  // end adjustLOD

//-------------------------------------------------------------------------------------------------
/**  Tell the terrain that an object moved, so it can knock down trees or crush grass
		or whatever is appropriate. jba. */
//-------------------------------------------------------------------------------------------------
// ?notifyTerrainObjectMoved@W3DGameClient@@UAEXPAVObject@@@Z present-unmatched
void W3DGameClient::notifyTerrainObjectMoved(Object *obj)
{
	if (TheTerrainRenderObject) {
		TheTerrainRenderObject->unitMoved(obj);
	}

}  // end setTimeOfDay
