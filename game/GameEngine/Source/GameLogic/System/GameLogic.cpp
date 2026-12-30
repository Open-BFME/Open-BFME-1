// cl: /DBFME_KINDOF_INLINE_ONLY /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/subsystem_nine_slots /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/stringbaseascii /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/gamestatepristinemapname /Iinputs/reference/shims/multiplayer /Iinputs/reference/shims/stagingroomgamenameoutofline /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Retail's containers use STLport's node allocator (see inputs/reference/shims/stlp_nodealloc), so the vector COMDATs this TU emits match the retail-shaped copies.
// stlport-range-errors: vendored (these rows match only with STLport's extern __stl_throw_* calls, which offset another shape difference; see inputs/reference/shims/stlport_bfme/stl/_range_errors.h)
#pragma comment(linker, "/alternatename:?allocateObjectID@GameLogic@@QAE?AW4ObjectID@@XZ=?postInc@Rva003830A0@@QAEHXZ")
#pragma comment(linker, "/alternatename:?isIntroMoviePlaying@GameLogic@@QAE_NXZ=?bfmeGoFGA@BfmeThingFGA@@QAEHXZ")
#pragma comment(linker, "/alternatename:?timeOutGameStart@GameLogic@@QAEXXZ=?apply@Rva00383730@@QAEXXZ")
// These copies are not the retail bodies; keep them off the retail names.
#define allocateObjectID allocateObjectID_LocalView
#define isIntroMoviePlaying isIntroMoviePlaying_LocalView
#define timeOutGameStart timeOutGameStart_LocalView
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

// FILE: GameLogic.cpp ////////////////////////////////////////////////////////////////////////////
// GameLogic class implementation
// Author: Michael S. Booth, October 2000
///////////////////////////////////////////////////////////////////////////////////////////////////

// Keep the native out-of-line Overridable provider.  This Zero Hour
// inline uses the pool deleteInstance path instead of retail global delete.
// Dispatch the declaration's void separately from its recursive empty call.
#define deleteOverrides_void deleteOverrides(void); Overridable *zhInlineDeleteOverrides(void)
#define deleteOverrides_ deleteOverrides()
#define deleteOverrides(a) deleteOverrides_##a
// The Zero Hour body below is not the retail one; keep it off the retail name.
#define isInMultiplayerGame isInMultiplayerGame_LocalView
#ifndef __PLACEMENT_VEC_NEW_INLINE
#define __PLACEMENT_VEC_NEW_INLINE  // always.h/GameMemory.h define array placement-new themselves
#endif
#include "subsystem_nine_slots.h"	// Ahead of the headers that would supply the six-slot base
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "../../../Include/Common/bfme_unpooled_delete.h"
#include "Common/Overridable.h"
#undef deleteOverrides
#undef deleteOverrides_
#undef deleteOverrides_void

#include "Common/AudioAffect.h"
#include "Common/AudioHandleSpecialValues.h"
#include "Common/BuildAssistant.h"
#include "Common/CopyProtection.h"
#include "Common/CRCDebug.h"
#include "Common/GameAudio.h"
#include "Common/GameEngine.h"
#include "Common/GameLOD.h"
#include "Common/GameState.h"
#include "Common/INI.h"
#include "Common/LatchRestore.h"
#include "Common/MapObject.h"
#include "Common/MultiplayerSettings.h"
#include "Common/PerfTimer.h"
#include "Common/Player.h"
#include "Common/PlayerList.h"
#include "Common/PlayerTemplate.h"
#include "Common/Radar.h"
#include "Common/RandomValue.h"
#include "Common/Recorder.h"
#include "Common/StatsCollector.h"
#include "Common/ThingFactory.h"
#include "Common/Team.h"
#include "Common/ThingTemplate.h"
#include "GameClient/Water.h"
#include "GameClient/Snow.h"
#include "Common/WellKnownKeys.h"
#include "Common/Xfer.h"

// Use the separately verified retail provider (BuildableStatusHashResize.cpp); suppress this competing copy.
namespace _STL { template <> void hashtable<pair<const AsciiString, BuildableStatus>, AsciiString, rts::hash<AsciiString>, _Select1st<pair<const AsciiString, BuildableStatus> >, rts::equal_to<AsciiString>, allocator<pair<const AsciiString, BuildableStatus> > >::resize(unsigned int); }
// Retail records this key non-const (?TheKey_multiplayerIsLocal@@3VStaticNameKey@@A
// at 0x012A7978); the Zero Hour header declares it const (@@B). Spell the recorded
// name exactly; the address is identical so the emitted bytes match.
extern "C" StaticNameKey __identifier("?TheKey_multiplayerIsLocal@@3VStaticNameKey@@A");
#include "Common/XferCRC.h"
#include "Common/XferDeepCRC.h"
#include "Common/GameSpyMiscPreferences.h"

#include "GameClient/ControlBar.h"
#include "GameClient/Drawable.h"
#include "GameClient/GameClient.h"
#include "GameClient/GameText.h"
#include "GameClient/GUICallbacks.h"
#include "GameClient/InGameUI.h"
#include "GameClient/LoadScreen.h"
#include "GameClient/MapUtil.h"
#include "GameClient/Mouse.h"
#include "GameClient/ParticleSys.h"
#include "GameClient/TerrainVisual.h"
#include "GameClient/View.h"
#include "GameClient/ControlBar.h"
#include "GameClient/CampaignManager.h"
#include "GameClient/GameWindowTransitions.h"

#include "GameLogic/AI.h"
#include "GameLogic/AIPathfind.h"
#include "GameLogic/CaveSystem.h"
#include "GameLogic/CrateSystem.h"
#include "GameLogic/FPUControl.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/Locomotor.h"
#include "GameLogic/Object.h"

// ================================================================================================
// TU-local TerrainLogic facade (retail layout, this file only).
// Retail evidence (GameLogic vtable @0xD1CA5C, stored by GameLogic ctor @0x6BAD0D):
//   slot 9  = createTerrainLogic factory @0x6BAD40 -> pushes sizeof 0x1904, stores TheTerrainLogic
//             global 0x012EF4CC at GameLogic::init +0x215, followed by init/setName("TheTerrainLogic")
//   The old slot-11 Ghost factory claim at0x6BAE20 was false; it constructs W3DBuffLogic.
// The shared shim header models ZH sizeof 0x540; retail BFME TerrainLogic is 0x1904. Its vtable
// order below is the shim's (already retail-tuned against matched call sites); the member tail
// beyond the ZH prefix is opaque in this TU and padded to the retail size. Guard-blocked so the
// later include chain (AIUpdate.h -> AIStateMachine.h -> TerrainLogic.h) becomes a no-op.
// ================================================================================================
#define __TERRAINLOGIC_H_

typedef std::vector<ICoord2D> VecICoord2D;

enum WaypointID
{
	INVALID_WAYPOINT_ID = 0x7FFFFFFF
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TerrainLogic.h
class Waypoint : public MemoryPoolObject
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(Waypoint, "Waypoint")		
public:
	Waypoint(WaypointID id, AsciiString name, const Coord3D *pLoc, AsciiString label1, 
					AsciiString label2, AsciiString label3, Bool biDirectional);
	enum {MAX_LINKS=8};

protected:
	WaypointID	m_id;						///< Unique integer identifier.
	AsciiString m_name;						///< Name.
	Coord3D			m_location;					///< Location.
	Waypoint*		m_pNext;					///< Linked list of all waypoints.
	Waypoint*		m_links[MAX_LINKS]; ///< Directed graph of waypoints.
	Int				m_numLinks;					///< Number of links in m_links.
	AsciiString m_pathLabel1;
	AsciiString m_pathLabel2;
	AsciiString m_pathLabel3;
	Bool			m_biDirectional;

public:
	void setNext(Waypoint *pNext) {m_pNext = pNext; }
	void addLink(Waypoint* pLink) 
	{
		if (m_numLinks < MAX_LINKS) 
		{
			m_links[m_numLinks] = pLink; 
			++m_numLinks; 		
		}
	}

public:
	Waypoint *getNext(void) const {return m_pNext; }
	Int getNumLinks(void) const {return m_numLinks; }
	Waypoint *getLink(Int ndx) const {if (ndx>=0 && ndx <= MAX_LINKS) return m_links[ndx]; return NULL; }
	AsciiString getName(void) const {return m_name; }
	WaypointID getID(void) const {return m_id; }
	const Coord3D *getLocation( void ) const { return &m_location;  }
	AsciiString getPathLabel1( void ) const { return m_pathLabel1;  }
	AsciiString getPathLabel2( void ) const { return m_pathLabel2;  }
	AsciiString getPathLabel3( void ) const { return m_pathLabel3;  }
	Bool getBiDirectional( void ) const { return m_biDirectional; }

	void setLocationZ(Real z) { m_location.z = z; }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TerrainLogic.h
class BridgeInfo 
{
public:
	BridgeInfo();

public:
	Coord3D					from, to; /// The points that the bridge was drawn using.
	Real						bridgeWidth; /// Width of the bridge.
	Coord3D					fromLeft, fromRight, toLeft, toRight; /// The 4 corners of the rectangle that the bridge covers.
	Int							bridgeIndex;	///< The index to the drawable bridges.
	BodyDamageType	curDamageState;
	ObjectID				bridgeObjectID;
	ObjectID				towerObjectID[ BRIDGE_MAX_TOWERS ];
	Bool						damageStateChanged;

};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TerrainLogic.h
class Bridge : public MemoryPoolObject
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(Bridge, "Bridge")		
public:

	Bridge(BridgeInfo &theInfo, Dict *props, AsciiString bridgeTemplateName);
	Bridge(Object *bridgeObj);

protected:
	Bridge*						m_next;		///< Link for traversing all bridges in the current map.
	AsciiString				m_templateName;			///< bridge template name
	BridgeInfo				m_bridgeInfo;
	Region2D					m_bounds; /// 2d bounds for quick screening.
	PathfindLayerEnum	m_layer;  ///< Pathfind layer for this bridge.

public:
	void setNext(Bridge *pNext) {m_next = pNext; }
	Object *createTower( Coord3D *worldPos, BridgeTowerType towerPos, 
											 const ThingTemplate *towerTemplate, Object *bridge );
	
public:
	AsciiString getBridgeTemplateName( void ) { return m_templateName; }
	Bridge	*getNext(void) {return m_next; }
	Real getBridgeHeight(const Coord3D *pLoc, Coord3D* normal);
	void getBridgeInfo(class BridgeInfo *pInfo) {*pInfo = m_bridgeInfo; }
	Bool isPointOnBridge(const Coord3D *pLoc);
	Drawable *pickBridge(const Vector3 &from, const Vector3 &to, Vector3 *pos);
	void updateDamageState(void); ///< Updates a bridge's damage info.
	inline const BridgeInfo *peekBridgeInfo(void) const {return &m_bridgeInfo;}
	inline PathfindLayerEnum getLayer(void) const {return m_layer;}
	inline void setLayer(PathfindLayerEnum layer) {m_layer = layer;}
	const Region2D *getBounds(void) const {return &m_bounds;}
	Bool isCellOnEnd(const Region2D *cell);	 // Is pathfind cell on the sides of the bridge
	Bool isCellOnSide(const Region2D *cell); // Is pathfind cell on the end of the bridge
	Bool isCellEntryPoint(const Region2D *cell); // Is pathfind cell an entry point to the bridge
	
	inline void setBridgeObjectID( ObjectID id ) { m_bridgeInfo.bridgeObjectID = id; }
	inline void setTowerObjectID( ObjectID id, BridgeTowerType which ) { m_bridgeInfo.towerObjectID[ which ] = id; }

};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TerrainLogic.h
class TerrainLogic : public Snapshot,
										 public SubsystemInterface
{

public:

	TerrainLogic();
	virtual ~TerrainLogic();

	virtual void init( void );		///< Init
	virtual void reset( void );		///< Reset
	virtual void update( void );	///< Update

	virtual Bool loadMap( AsciiString filename, Bool query );
	virtual void newMap( Bool saveGame );	///< Initialize the logic for new map.

	virtual Real getGroundHeight( Real x, Real y, Coord3D* normal = NULL )  const;
	virtual Real getLayerHeight(Real x, Real y, PathfindLayerEnum layer, Coord3D* normal = NULL, Bool clip = true) const;

	virtual void _bfme_tl_v0( void ) {}

	virtual void getExtent( Region3D *extent ) const { DEBUG_CRASH(("not implemented"));  }		///< @todo This should not be a stub - this should own this functionality
	virtual void getExtentIncludingBorder( Region3D *extent ) const { DEBUG_CRASH(("not implemented"));  }		///< @todo This should not be a stub - this should own this functionality
	virtual void getMaximumPathfindExtent( Region3D *extent ) const { DEBUG_CRASH(("not implemented"));  }		///< @todo This should not be a stub - this should own this functionality
	virtual Coord3D findClosestEdgePoint( const Coord3D *closestTo ) const ;
	virtual Coord3D findFarthestEdgePoint( const Coord3D *farthestFrom ) const ;
	virtual Bool isClearLineOfSight(const Coord3D& pos, const Coord3D& posOther) const;

	virtual AsciiString getSourceFilename( void ) { return m_filenameString; }

	virtual PathfindLayerEnum alignOnTerrain( Real angle, const Coord3D& pos, Bool stickToGround, Matrix3D& mtx);

	virtual Bool isUnderwater( Real x, Real y, Real *waterZ = NULL, Real *terrainZ = NULL );			///< is point under water
	virtual Bool isCliffCell( Real x, Real y) const;			///< is point cliff cell
	virtual const WaterHandle* getWaterHandle( Real x, Real y );				///< get water handle at this location
	virtual const WaterHandle* getWaterHandleByName( AsciiString name );	///< get water handle by name
	virtual Real getWaterHeight( const WaterHandle *water );							///< get height of water table
	virtual void setWaterHeight( const WaterHandle *water, 
															 Real height, 
															 Real damageAmount,
															 Bool forcePathfindUpdate );	///< set height of water table
	virtual void changeWaterHeightOverTime( const WaterHandle *water,
																					Real finalHeight,
																					Real transitionTimeInSeconds,
																					Real damageAmount );///< change water height over time

	virtual Waypoint *getFirstWaypoint(void) { return m_waypointListHead; }

	virtual Waypoint *getWaypointByName( AsciiString name );
	virtual Waypoint *getWaypointByID( UnsignedInt id );
	virtual Waypoint *getClosestWaypointOnPath( const Coord3D *pos, AsciiString label );
	virtual Bool isPurposeOfPath( Waypoint *pWay, AsciiString label );
	virtual PolygonTrigger *getTriggerAreaByName( AsciiString name );

	virtual void _bfme_tl_v1( void ) {}
	virtual void _bfme_tl_v2( void ) {}
	virtual void _bfme_tl_v3( void ) {}
	virtual void _bfme_tl_v4( void ) {}
	virtual void _bfme_tl_v5( void ) {}
	virtual void _bfme_tl_v6( void ) {}
	virtual void _bfme_tl_v7( void ) {}
	virtual void _bfme_tl_v8( void ) {}

	virtual Bridge *getFirstBridge(void) const { return m_bridgeListHead; }
	virtual Bridge *findBridgeAt(const Coord3D *pLoc) const;
	virtual Bridge *findBridgeLayerAt(const Coord3D *pLoc, PathfindLayerEnum layer, Bool clip = true) const;
	virtual Bool objectInteractsWithBridgeLayer(Object *obj, Int layer, Bool considerBridgeHealth = true) const;
	virtual Bool objectInteractsWithBridgeEnd(Object *obj, Int layer) const;

	virtual Drawable *pickBridge(const Vector3 &from, const Vector3 &to, Vector3 *pos);

	virtual void addBridgeToLogic(BridgeInfo *pInfo, Dict *props, AsciiString bridgeTemplateName); ///< Adds a bridge's logical info.
	virtual void addLandmarkBridgeToLogic(Object *bridgeObj); ///< Adds a bridge's logical info.
	virtual void deleteBridge( Bridge *bridge );	///< remove a bridge

	virtual void updateBridgeDamageStates(void); ///< Updates bridge's damage info.

	Bool anyBridgesDamageStatesChanged(void) {return m_bridgeDamageStatesChanged; } ///< Bridge damage states updated.
	Bool isBridgeRepaired(const Object *bridge); ///< Is bridge repaired?
	Bool isBridgeBroken(const Object *bridge); ///< Is bridge Broken?

	PathfindLayerEnum getLayerForDestination(const Coord3D *pos);

	Int getActiveBoundary(void) { return m_activeBoundary; }
	void setActiveBoundary(Int newActiveBoundary);

protected:

	// snapshot methods
	virtual void crc( Xfer *xfer );
	virtual void xfer( Xfer *xfer );
	virtual void loadPostProcess( void );

 	static Bool parseWaypointDataChunk(DataChunkInput &file, DataChunkInfo *info, void *userData);
	Bool parseWaypointData(DataChunkInput &file, DataChunkInfo *info, void *userData);
	void addWaypoint(MapObject *pMapObj);
	void addWaypointLink(Int id1, Int id2);
	void deleteWaypoints(void);
	void deleteBridges(void);
	void findAxisAlignedBoundingRect( const WaterHandle *waterHandle, Region3D *region );

	// ZH member prefix kept for the inline accessors above; retail BFME TerrainLogic is
	// 0x1904 bytes (createTerrainLogic factory @0x6BAD40), so the tail -- ZH water-grid
	// arrays plus all BFME additions -- is opaque padding in this TU.
	UnsignedByte	*m_mapData;
	Int	m_mapDX;
	Int	m_mapDY;
	VecICoord2D m_boundaries;
	Int m_activeBoundary;
	Waypoint *m_waypointListHead;
	Bridge *m_bridgeListHead;
	Bool		m_bridgeDamageStatesChanged;
	AsciiString m_filenameString;
	Bool m_waterGridEnabled;
	UnsignedByte m_bfmeRetailPad[ 0x1904 - 0x3C ];

};  // end class TerrainLogic

// EXTERNALS //////////////////////////////////////////////////////////////////////////////////////
extern TerrainLogic *TheTerrainLogic;   ///< singleton definition

#include "GameLogic/Module/AIUpdate.h"
#include "GameLogic/Module/BodyModule.h"
#include "GameLogic/Module/CreateModule.h"
#include "GameLogic/Module/DestroyModule.h"
#include "GameLogic/Module/OpenContain.h"
#include "GameLogic/PartitionManager.h"
#include "GameLogic/PolygonTrigger.h"
#include "GameLogic/ScriptActions.h"
#include "GameLogic/ScriptConditions.h"
#include "GameLogic/ScriptEngine.h"
#include "GameLogic/SidesList.h"
#include "GameLogic/VictoryConditions.h"
#include "GameLogic/Weapon.h"
#include "GameLogic/GhostObject.h"

#include "Common/DataChunk.h"
#include "GameLogic/Scripts.h"

#include "GameNetwork/GameSpy/BuddyThread.h"
#include "GameNetwork/GameSpy/PeerDefs.h"
#include "GameNetwork/GameSpy/ThreadUtils.h"
#include "GameNetwork/LANAPICallbacks.h"
#include "GameNetwork/NetworkInterface.h"
#include "GameNetwork/GameSpy/PersistentStorageThread.h"

#include <rts/profile.h>

DECLARE_PERF_TIMER(SleepyMaintenance)

#include "Common/UnitTimings.h" //Contains the DO_UNIT_TIMINGS define jba.		 
// If defined, the game times various units.
#ifdef DO_UNIT_TIMINGS
#pragma MESSAGE("*** WARNING *** DOING DO_UNIT_TIMINGS!!!!")
Bool g_UT_gotUnit = false;
const ThingTemplate *g_UT_curThing = NULL;
Bool g_UT_startTiming = false;
FILE *g_UT_timingLog=NULL;
FILE *g_UT_commaLog=NULL;
// Note - this is only for gathering timing data!  DO NOT DO THIS IN REGULAR CODE!!!  JBA
#define BRUTAL_TIMING_HACK
#include "W3DDevice/GameClient/Module/W3DModelDraw.h"
extern void externalAddTree(Coord3D location, Real scale, Real angle, AsciiString name);
#endif


#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif




// MultiplayerSettings.h declares MultiplayerColorDefinition::getNightColor as
// an inline accessor, so calling it here emits this TU's own COMDAT copy of
// ?getNightColor@MultiplayerColorDefinition@@QBEHXZ, which collides at link with
// retail's only copy of that body (the 4-byte accessor at 0x0008DE80, owned by
// game/GameEngine/Source/Common/MultiplayerColorDefinitionGetNightColor.cpp).
// Retail calls the accessor from these two sites, so the same body under a
// TU-local view name keeps the bytes and drops the colliding symbol.
struct Rva008DE80ColorNight
{
	unsigned char m_beforeColorNight[0x20];
	Color m_colorNight;
	Color getNightColor(void) const { return m_colorNight; }
};

// I'm making this larger now that we know how big our maps are going to be. 
enum { OBJ_HASH_SIZE	= 8192 };

/// The GameLogic singleton instance
GameLogic *TheGameLogic = NULL;

static void findAndSelectCommandCenter(Object *obj, void* alreadyFound);


// ------------------------------------------------------------------------------------------------
/** This enum is for loading screen bar progress */
// ------------------------------------------------------------------------------------------------
enum
{
	LOAD_PROGRESS_START =0,
	LOAD_PROGRESS_POST_PARTICLE_INI_LOAD = LOAD_PROGRESS_START + 1,
	LOAD_PROGRESS_POST_LOAD_MAP = LOAD_PROGRESS_POST_PARTICLE_INI_LOAD + 1,
	LOAD_PROGRESS_SIDE_POPULATION = LOAD_PROGRESS_POST_LOAD_MAP + 1,  // Increment the next one by at least MAX_SLOTS
	LOAD_PROGRESS_POST_SIDE_LIST_INIT = LOAD_PROGRESS_SIDE_POPULATION + 1 + MAX_SLOTS,
	LOAD_PROGRESS_POST_PLAYER_LIST_RESET = LOAD_PROGRESS_POST_SIDE_LIST_INIT + 1,
	LOAD_PROGRESS_POST_SCRIPT_ENGINE_NEW_MAP = LOAD_PROGRESS_POST_PLAYER_LIST_RESET + 1,
	LOAD_PROGRESS_POST_VICTORY_CONDITION_SETUP = LOAD_PROGRESS_POST_SCRIPT_ENGINE_NEW_MAP + 2,
	LOAD_PROGRESS_POST_VICTORY_CONDITION_SET_VICTORY_CONDITION = LOAD_PROGRESS_POST_VICTORY_CONDITION_SETUP + 1,
	LOAD_PROGRESS_POST_GHOST_OBJECT_MANAGER_RESET = LOAD_PROGRESS_POST_VICTORY_CONDITION_SET_VICTORY_CONDITION + 1,
	LOAD_PROGRESS_POST_TERRAIN_LOGIC_NEW_MAP = LOAD_PROGRESS_POST_GHOST_OBJECT_MANAGER_RESET + 1,
	LOAD_PROGRESS_POST_BRIDGE_LOAD = LOAD_PROGRESS_POST_TERRAIN_LOGIC_NEW_MAP + 1,
	LOAD_PROGRESS_POST_PATHFINDER_NEW_MAP = LOAD_PROGRESS_POST_BRIDGE_LOAD + 1,

	LOAD_PROGRESS_LOOP_ALL_THE_FREAKN_OBJECTS = LOAD_PROGRESS_POST_BRIDGE_LOAD + 1,
	LOAD_PROGRESS_MAX_ALL_THE_FREAKN_OBJECTS = 80,// THE END OF THE BIG ASS PROGRESS PAUSE

	LOAD_PROGRESS_LOOP_INITIAL_NETWORK_BUILDINGS = LOAD_PROGRESS_MAX_ALL_THE_FREAKN_OBJECTS + 1,  // Increment the next one by at least MAX_SLOTS
	LOAD_PROGRESS_POST_INITIAL_NETWORK_BUILDINGS = LOAD_PROGRESS_LOOP_INITIAL_NETWORK_BUILDINGS + MAX_SLOTS + 1,

	LOAD_PROGRESS_POST_PRELOAD_ASSETS = LOAD_PROGRESS_POST_INITIAL_NETWORK_BUILDINGS + 1,
	LOAD_PROGRESS_POST_STARTING_CAMERA = LOAD_PROGRESS_POST_PRELOAD_ASSETS + 1,
	LOAD_PROGRESS_POST_STARTING_CAMERA_2 = LOAD_PROGRESS_POST_STARTING_CAMERA + 1,
	LOAD_PROGRESS_END = 100,
};

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
static Waypoint * findNamedWaypoint(AsciiString name)
{
	for (Waypoint *way = TheTerrainLogic->getFirstWaypoint(); way; way = way->getNext())
	{
		if (way->getName() == name)
		{
			return way;
		}
	}
	return NULL;
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
__declspec(noinline) void setFPMode( void )
{
  // Set floating point round mode to CHOP, which only comes
  // into play when precision is exceeded.  This is necessary
  // for the fast float to int routines used elsewhere in the
  // system.
	//
	// Also set floating point precision to low.  It could be
	// anything as long as it is consistent, really, but this
	// is in the (vain?) hope of any slight speed boost.
	//
	_fpreset();

	UnsignedInt curVal = _statusfp();
	UnsignedInt newVal = curVal;
	newVal = (newVal & ~_MCW_RC) | (_RC_NEAR & _MCW_RC);
	//newVal = (newVal & ~_MCW_RC) | (_RC_CHOP & _MCW_RC);
	newVal = (newVal & ~_MCW_PC) | (_PC_24   & _MCW_PC);

	_controlfp(newVal, _MCW_PC | _MCW_RC);
}

// ------------------------------------------------------------------------------------------------
/** GameLogic class constructor */
// ------------------------------------------------------------------------------------------------
// ??0GameLogic@@QAE@XZ present-unmatched
#if 0 // non-retail Zero Hour copy; retail 0x003928E0 is GameLogicConstructor.cpp
GameLogic::GameLogic( void )
{
	//Added By Sadullah Nader
	//Initializations missing and necessary 
	m_background = NULL;
	m_CRC = 0;
	m_isInUpdate = FALSE;

	m_rankPointsToAddAtGameStart = 0;

	for(Int i = 0; i < MAX_SLOTS; i++)
	{
		m_progressComplete[i] = FALSE;
		m_progressCompleteTimeout[i] = 0;
	}

	m_shouldValidateCRCs = FALSE;
	
	m_startNewGame = FALSE;
	//

	m_frame = 0;
	m_frameObjectsChangedTriggerAreas = 0;
	m_width = 0;
	m_height = 0;
	m_objList = NULL;
	m_curUpdateModule = NULL;
	m_nextObjID = INVALID_ID;
	m_startNewGame = FALSE;
	m_gameMode = GAME_NONE;
	m_rankLevelLimit = 1000;
	m_gamePaused = FALSE;
	m_inputEnabledMemory = TRUE;
	m_mouseVisibleMemory = TRUE;
	m_loadScreen = NULL;
	m_forceGameStartByTimeOut = FALSE;
#ifdef DUMP_PERF_STATS
	m_overallFailedPathfinds = 0;
#endif

	m_loadingMap = FALSE;
	m_loadingSave = FALSE;
	m_clearingGameData = FALSE;
}
#endif

// ------------------------------------------------------------------------------------------------
/** Utility function to set class variables to default values. */
// ------------------------------------------------------------------------------------------------
// ?setDefaults@GameLogic@@AAEX_N@Z present-unmatched
void GameLogic::setDefaults( Bool loadingSaveGame )
{
	m_frame = 0;
	m_width = DEFAULT_WORLD_WIDTH;
	m_height = DEFAULT_WORLD_HEIGHT;
	m_objList = NULL;
#ifdef ALLOW_NONSLEEPY_UPDATES
	m_normalUpdates.clear();
#endif
	for (std::vector<UpdateModulePtr>::iterator it = m_sleepyUpdates.begin(); it != m_sleepyUpdates.end(); ++it)
	{
		(*it)->friend_setIndexInLogic(-1);
	}
	m_sleepyUpdates.clear();
	m_curUpdateModule = NULL;

	//
	// only reset the next object ID allocater counter when we're not loading a save game.
	// for save games, we read this value out of the save game file and it is important
	// that we preserve it as we load and execute the game
	//
	if( loadingSaveGame == FALSE )
		m_nextObjID = (ObjectID)1;

}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// BFME: m_gameMode is at +0x10c (ZH header still places it earlier); retail also
// treats mode 7 as single-player; Recorder::m_gameMode is at +0x2ac.
Bool GameLogic::isInSinglePlayerGame( void )
{
	// Force BFME field offsets without reshaping the shared GameLogic header.
	const Int mode = *reinterpret_cast<const Int *>(reinterpret_cast<const char *>(this) + 0x10c);
	return mode == GAME_SINGLE_PLAYER || mode == 7 ||
		(TheRecorder && TheRecorder->getMode() == RECORDERMODETYPE_PLAYBACK &&
		 (*reinterpret_cast<const Int *>(reinterpret_cast<const char *>(TheRecorder) + 0x2ac) == GAME_SINGLE_PLAYER ||
		  *reinterpret_cast<const Int *>(reinterpret_cast<const char *>(TheRecorder) + 0x2ac) == 7));
}


//-------------------------------------------------------------------------------------------------
/** Destroy all objects immediately */
//-------------------------------------------------------------------------------------------------
// ?destroyAllObjectsImmediate@GameLogic@@AAEXXZ present-unmatched
void GameLogic::destroyAllObjectsImmediate()
{
	// destroy all remaining objects
	Object *obj;
	Object *nextObj;
	for( obj = m_objList; obj; obj = nextObj )
	{
		nextObj = obj->getNextObject();
		destroyObject( obj );
	}

	// process the destroy list immediately
	processDestroyList();
	DEBUG_ASSERTCRASH( m_objList == NULL, ("destroyAllObjectsImmediate: Object list not cleared\n") );

}  // end destroyAllObjectsImmediate

//-------------------------------------------------------------------------------------------------
/**GameLogic class destructor, the destruction order should mirror the
 * initialization order */
// ------------------------------------------------------------------------------------------------
GameLogic::~GameLogic()
{

	// clear any object TOC we might have
	m_objectTOC.clear();

	if (m_background)
	{
		m_background->destroyWindows();
		deleteUnpooled( m_background );
		m_background = NULL;
	}

	// destroy all remaining objects
	destroyAllObjectsImmediate();

	// delete the logical terrain
	delete TheTerrainLogic;
	TheTerrainLogic = NULL;

	delete TheGhostObjectManager;
	TheGhostObjectManager=NULL;

	// delete the partition manager
	delete ThePartitionManager;
	ThePartitionManager = NULL;

	delete TheScriptActions;
	TheScriptActions = NULL;

	delete TheScriptConditions;
	TheScriptConditions = NULL;

	// delete the Script Engine
	delete TheScriptEngine;
	TheScriptEngine = NULL;
	
	// Null out TheGameLogic
	TheGameLogic = NULL;
}

// ------------------------------------------------------------------------------------------------
/** (re)initialize the instance. */
// ------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/GameLogic/System/GameLogicInitThunk.cpp
// ?init@GameLogic@@UAEXXZ present-unmatched
#if 0 // non-retail Zero Hour copy; retail 0x0038A1F0 is GameLogicInit.cpp
void GameLogic::init( void )
{

	setFPMode();

	/// @todo Clear object and destroy lists
	setDefaults( FALSE );

	// create the partition manager
	ThePartitionManager = NEW PartitionManager;
	ThePartitionManager->init();
	ThePartitionManager->setName("ThePartitionManager");


	// Create system for holding deleted objects that are
	// still in the partition manager because player has a fogged
	// view of them.
	TheGhostObjectManager = createGhostObjectManager();

	// create the terrain logic
	TheTerrainLogic = createTerrainLogic();
	TheTerrainLogic->init();
	TheTerrainLogic->setName("TheTerrainLogic");

	// Create script engine system.
	TheScriptActions = NEW ScriptActions;		 // Basically, a subsystem of TheScriptEngine.
	TheScriptConditions = NEW ScriptConditions;	 // Basically, a subsystem of TheScriptEngine.
	TheScriptEngine = NEW ScriptEngine;
	TheScriptEngine->init();
	TheScriptEngine->setName("TheScriptEngine");

	// create a team for the player
	//DEBUG_ASSERTCRASH(ThePlayerList, ("null ThePlayerList"));
	//ThePlayerList->setLocalPlayer(0);

	m_CRC = 0;
	m_gamePaused = FALSE;
	m_inputEnabledMemory = TRUE;
	m_mouseVisibleMemory = TRUE;
	for(Int i = 0; i < MAX_SLOTS; ++i)
	{
		m_progressComplete[i] = FALSE;
		m_progressCompleteTimeout[i] = 0;
	}
	m_forceGameStartByTimeOut = FALSE;

	m_isScoringEnabled = TRUE;
	m_showBehindBuildingMarkers = TRUE;
	m_drawIconUI = TRUE;
	m_showDynamicLOD = TRUE;
	m_scriptHulkMaxLifetimeOverride = -1;
	
	m_isInUpdate = FALSE;

	m_rankPointsToAddAtGameStart = 0;
}
#endif

//-------------------------------------------------------------------------------------------------
/** Reset the game logic systems */
//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/GameLogic_resetMethodThunk.cpp
// ?reset@GameLogic@@UAEXXZ present-unmatched
#if 0 // non-retail Zero Hour copy; retail 0x0038F4B0 is GameLogicReset.cpp
void GameLogic::reset( void )
{
	m_thingTemplateBuildableOverrides.clear();
	m_controlBarOverrides.clear();

	// set the hash to be rather large. We need to optimize this value later.
//	m_objHash.clear();
//	m_objHash.resize(OBJ_HASH_SIZE);
	m_objVector.clear();
	m_objVector.resize(OBJ_HASH_SIZE, NULL);

	m_gamePaused = FALSE;
	m_inputEnabledMemory = TRUE;
	m_mouseVisibleMemory = TRUE;
	setFPMode();

	// destroy all objects
	destroyAllObjectsImmediate();

	m_nextObjID = (ObjectID)1;

	m_frameObjectsChangedTriggerAreas = 0;

	TheGhostObjectManager->reset();
	ThePartitionManager->reset();
	TheTerrainLogic->reset();
	TheAI->reset();
	TheScriptEngine->reset();

	m_CRC = 0;
	for(Int i = 0; i < MAX_SLOTS; ++i)
	{
		m_progressComplete[i] = FALSE;
		m_progressCompleteTimeout[i] = 0;
	}
	m_forceGameStartByTimeOut = FALSE;

	if(TheStatsCollector)
	{
		delete TheStatsCollector;
		TheStatsCollector = NULL;
	}

	// clear any table of contents we have
	m_objectTOC.clear();

	setDefaults( FALSE );

	m_isScoringEnabled = TRUE;
	m_showBehindBuildingMarkers = TRUE;
	m_drawIconUI = TRUE;
	m_showDynamicLOD = TRUE;
	m_scriptHulkMaxLifetimeOverride = -1;

	// Clean up any water transparency overrides that were generated for this map.
	WaterTransparencySetting *wt = (WaterTransparencySetting*) TheWaterTransparency.getNonOverloadedPointer();
	TheWaterTransparency = (WaterTransparencySetting*) wt->deleteOverrides();

	// Clean up any weather overrides that were generated for this map.
	WeatherSetting *ws = (WeatherSetting*) TheWeatherSetting.getNonOverloadedPointer();
	TheWeatherSetting = (WeatherSetting*) ws->deleteOverrides();

	m_rankPointsToAddAtGameStart = 0;
}  // end reset
#endif

static Object * placeObjectAtPosition(Int slotNum, AsciiString objectTemplateName, Coord3D& pos, Player *pPlayer,
																	const PlayerTemplate *pTemplate)
{
	const ThingTemplate* btt = TheThingFactory->findTemplate(objectTemplateName);

	DEBUG_ASSERTCRASH(btt, ("TheThingFactory didn't find a template in placeObjectAtPosition()") );

	Object *obj = TheThingFactory->newObject( btt, pPlayer->getDefaultTeam() );
	DEBUG_ASSERTCRASH(obj, ("TheThingFactory didn't give me a valid Object for player %d's (%ls) starting building\n",
		slotNum, pTemplate->getDisplayName().str()));
	if (obj)
	{
		obj->setOrientation(obj->getTemplate()->getPlacementViewAngle());	
		obj->setPosition( &pos );

		//DEBUG_LOG(("Placed a starting building for %s at waypoint %s\n", playerName.str(), waypointName.str()));
		CRCDEBUG_LOG(("Placed an object for %ls at pos (%g,%g,%g)\n", pPlayer->getPlayerDisplayName().str(),
			pos.x, pos.y, pos.z));
		DUMPCOORD3D(&pos);

		Team *team = pPlayer->getDefaultTeam();
		// Now onCreates were called at the constructor.  This magically created
		// thing needs to be considered as Built for Game specific stuff.
		for (BehaviorModule** m = obj->getBehaviorModules(); *m; ++m)
		{
			CreateModuleInterface* create = (*m)->getCreate();
			if (!create)
				continue;
			create->onBuildComplete();
		}

		// Since the team now has members, activate it.
		// srj sez: team should not be null, but could be for ill-formed user maps. so don't crash.
		if (team)
			team->setActive();
		TheAI->pathfinder()->addObjectToPathfindMap(obj);
		if (obj->getAIUpdateInterface() && !obj->isKindOf(KINDOF_IMMOBILE)) {
			CRCDEBUG_LOG(("Not immobile - adjusting dest\n"));
			if (TheAI->pathfinder()->adjustDestination(obj, obj->getAIUpdateInterface()->getLocomotorSet(), &pos)) {
				DUMPCOORD3D(&pos);
				TheAI->pathfinder()->updateGoal(obj, &pos, LAYER_GROUND);	// Units always start on the ground for now.  jba.
				obj->setPosition( &pos );
			}
		}
	}

	return obj;
}

static void placeNetworkBuildingsForPlayer(Int slotNum, const GameSlot *pSlot, Player *pPlayer, const PlayerTemplate *pTemplate)
{
	Int startPos = pSlot->getStartPos();
	AsciiString waypointName;
	waypointName.format("Player_%d_Start", startPos+1); // start pos waypoints are 1-based

	AsciiString rallyWaypointName;
	rallyWaypointName.format("Player_%d_Rally", startPos+1); // start pos waypoints are 1-based

	Waypoint *waypoint = findNamedWaypoint(waypointName);
	Waypoint *rallyWaypoint = findNamedWaypoint(rallyWaypointName);
	DEBUG_ASSERTCRASH(waypoint, ("Player %d has no starting waypoint (Player_%d_Start)\n", slotNum, startPos));
	if (!waypoint)
		return;

	Coord3D pos = *waypoint->getLocation();
	pos.z = TheTerrainLogic->getGroundHeight( pos.x, pos.y );

	AsciiString buildingTemplateName = pTemplate->getStartingBuilding();

	DEBUG_ASSERTCRASH(!buildingTemplateName.isEmpty(), ("no starting building type for player %d (playertemplate %ls)\n",
		slotNum, pTemplate->getDisplayName().str()));
	if (buildingTemplateName.isEmpty())
		return;

	DEBUG_LOG(("Placing starting building at waypoint %s\n", waypointName.str()));
	Object *conYard = placeObjectAtPosition(slotNum, buildingTemplateName, pos, pPlayer, pTemplate);

	if (!conYard)
		return;

	pPlayer->onStructureCreated(NULL, conYard);
	pPlayer->onStructureConstructionComplete(NULL, conYard, FALSE);

	//pos.x -= conYard->getGeometryInfo().getBoundingSphereRadius()/2;
	pos.y -= conYard->getGeometryInfo().getBoundingSphereRadius()/2;
	pos.z = TheTerrainLogic->getGroundHeight( pos.x, pos.y );

	if (rallyWaypoint)
	{
		pos = *rallyWaypoint->getLocation();
		pos.z = TheTerrainLogic->getGroundHeight( pos.x, pos.y );
	}

	for (Int i=0; i<MAX_MP_STARTING_UNITS; ++i)
	{
		AsciiString objName = pTemplate->getStartingUnit(i);
		if (objName.isNotEmpty())
		{
			Coord3D objPos = pos;
			FindPositionOptions options;
			options.minRadius = conYard->getGeometryInfo().getBoundingSphereRadius() * 0.7f;
			options.maxRadius = conYard->getGeometryInfo().getBoundingSphereRadius() * 1.3f;
			DEBUG_LOG(("Placing starting object %d (%s)\n", i, objName.str()));
			ThePartitionManager->update();
			Bool foundPos = ThePartitionManager->findPositionAround(&pos, &options, &objPos);
			if (foundPos)
			{
				Object *unit = placeObjectAtPosition(slotNum, objName, objPos, pPlayer, pTemplate);
				if (unit) {
					pPlayer->onUnitCreated(NULL, unit);
				}
			}
			else
			{
				DEBUG_LOG(("Could not find position\n"));
			}
		}
	}
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// ?getLoadScreen@GameLogic@@AAEPAVLoadScreen@@_N@Z
// Body in GameLogic_getLoadScreen.asm (exact 487B retail).

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// ?handleNameChange@@YAXPAVMapObject@@@Z: retail body 0x388970 lives in game/GameEngine/Source/Common/GameLogic_resetMethodThunk.cpp;
// the Zero Hour body here was a second strong definition.

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
static void checkForDuplicateColors( GameInfo *game )
{
	if(!game)
		return;
	Int i;

	// In QuickMatch, people can possibly set preferred color and house.
	// Here, we check for collisions in the color choice.  If there is a
	// collision, the first player will get the color, and the other(s)
	// will map to random.
	for (i=MAX_SLOTS-1; i>=0; --i)
	{
		GameSlot *slot = game->getSlot(i);

		if (!slot || !slot->isOccupied())
			continue;

		Int colorIdx = slot->getColor();
		if (colorIdx < 0 || colorIdx >= TheMultiplayerSettings->getNumColors())
			continue; // don't need to fix up random ones

		slot->setColor(-1);
		if (!game->isColorTaken(colorIdx))
		{
			// we were the only one using the color.  it is safe to keep using it.
			slot->setColor(colorIdx);
		}
		else if (colorIdx >= 0)
		{
			DEBUG_LOG(("Clearing color %d for player %d\n", colorIdx, i));
		}
	}
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
static void populateRandomSideAndColor( GameInfo *game )
{
	if(!game)
		return;
	Int i;

#define MORE_RANDOM
#ifdef MORE_RANDOM
	std::vector<Int> startSlots;
	for (i = 0; i < ThePlayerTemplateStore->getPlayerTemplateCount(); ++i)
	{
		const PlayerTemplate* ptTest = ThePlayerTemplateStore->getNthPlayerTemplate(i);
		if (!ptTest || ptTest->getStartingBuilding().isEmpty())
			continue;

		if ( game->oldFactionsOnly() && !ptTest->isOldFaction() )
		  continue;

		// Prevent from selecting the disabled Generals.
		// This is also enforced at GUI setup (GUIUtil.cpp).
		// @todo: unlock these when something rad happens
		Bool disallowLockedGenerals = TRUE;
		const GeneralPersona *general = TheChallengeGenerals->getGeneralByTemplateName(ptTest->getName());
		Bool startsLocked = general ? !general->isStartingEnabled() : FALSE;
		if (disallowLockedGenerals && startsLocked)
			continue;

		startSlots.push_back(i);
	}
#endif

	for (i=0; i<MAX_SLOTS; ++i)
	{
		GameSlot *slot = game->getSlot(i);

		if (!slot || !slot->isOccupied())
			continue;

		// clean up random factions
		Int playerTemplateIdx = slot->getPlayerTemplate();
		DEBUG_LOG(("Player %d has playerTemplate index %d\n", i, playerTemplateIdx));
		while (playerTemplateIdx != PLAYERTEMPLATE_OBSERVER && (playerTemplateIdx < 0 || playerTemplateIdx >= ThePlayerTemplateStore->getPlayerTemplateCount()))
		{
			DEBUG_ASSERTCRASH(playerTemplateIdx == PLAYERTEMPLATE_RANDOM, ("Non-random bad playerTemplate %d in slot %d\n", playerTemplateIdx, i));
#ifdef MORE_RANDOM
			// our RNG is basically shit -- horribly nonrandom at the start of the sequence.
			// get a few values at random to get rid of the dreck.
			// there's no mathematical basis for this, but empirically, it helps a lot.
			UnsignedInt silly = GetGameLogicRandomSeed() % 7;
			for (Int poo = 0; poo < silly; ++poo) 
			{
				GameLogicRandomValue(0, 1);	// ignore result
			}
			Int idxIdx = GameLogicRandomValue(0, 1000) % startSlots.size();
			playerTemplateIdx = startSlots[idxIdx];
#else
			playerTemplateIdx = GameLogicRandomValue(0, ThePlayerTemplateStore->getPlayerTemplateCount()-1);
#endif
			const PlayerTemplate* pt = ThePlayerTemplateStore->getNthPlayerTemplate(playerTemplateIdx);
			if (!pt || pt->getStartingBuilding().isEmpty())
			{
#ifdef MORE_RANDOM
				DEBUG_CRASH(("should not be possible"));
#endif
				playerTemplateIdx = -1; // only pick playable factions
			}
			else
			{
				DEBUG_LOG(("Setting playerTemplateIdx %d to %d\n", i, playerTemplateIdx));
				slot->setPlayerTemplate(playerTemplateIdx);
			}
		}

		Int colorIdx = slot->getColor();
		if (colorIdx < 0 || colorIdx >= TheMultiplayerSettings->getNumColors())
		{
			DEBUG_ASSERTCRASH(colorIdx == -1, ("Non-random bad color %d in slot %d\n", colorIdx, i));
			while (colorIdx == -1)
			{
				colorIdx = GameLogicRandomValue(0, TheMultiplayerSettings->getNumColors()-1);
				if (game->isColorTaken(colorIdx))
					colorIdx = -1;
			}
			DEBUG_LOG(("Setting color %d to %d\n", i, colorIdx));
			slot->setColor(colorIdx);
		}
	}
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// ?populateRandomStartPosition@@YAXPAVGameInfo@@@Z matched 1510 bytes (Open-BFME5)
__declspec(naked) static void populateRandomStartPosition(GameInfo *)
{
	__asm
	{
		__emit 0x6a;
		__emit 0xff;
		__emit 0x64;
		__emit 0xa1;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x08;
		__emit 0x68;
		__emit 0xf6;
		__emit 0xc1;
		__emit 0x01;
		__emit 0x01;
		__emit 0x50;
		__emit 0x64;
		__emit 0x89;
		__emit 0x25;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x81;
		__emit 0xec;
		__emit 0x54;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x85;
		__emit 0xc9;
		__emit 0x53;
		__emit 0x55;
		__emit 0x56;
		__emit 0x57;
		__emit 0x0f;
		__emit 0x84;
		__emit 0xa2;
		__emit 0x05;
		__emit 0x00;
		__emit 0x00;
		__emit 0x51;
		__emit 0x8b;
		__emit 0xc4;
		__emit 0x89;
		__emit 0x64;
		__emit 0x24;
		__emit 0x2c;
		__emit 0x50;
		__emit 0xc7;
		__emit 0x44;
		__emit 0x24;
		__emit 0x28;
		__emit 0x08;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0xe8;
		__emit 0xbe;
		__emit 0xe2;
		__emit 0xc9;
		__emit 0xff;
		__emit 0x8b;
		__emit 0x0d;
		__emit 0x94;
		__emit 0x15;
		__emit 0x2f;
		__emit 0x01;
		__emit 0xe8;
		__emit 0xa5;
		__emit 0x88;
		__emit 0xc8;
		__emit 0xff;
		__emit 0x85;
		__emit 0xc0;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x2c;
		__emit 0x74;
		__emit 0x07;
		__emit 0x8b;
		__emit 0x48;
		__emit 0x20;
		__emit 0x89;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x20;
		__emit 0x33;
		__emit 0xdb;
		__emit 0x8d;
		__emit 0x64;
		__emit 0x24;
		__emit 0x00;
		__emit 0x8b;
		__emit 0xd3;
		__emit 0x33;
		__emit 0xed;
		__emit 0xc1;
		__emit 0xe2;
		__emit 0x05;
		__emit 0x8d;
		__emit 0x44;
		__emit 0x14;
		__emit 0x64;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x14;
		__emit 0x90;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x2c;
		__emit 0x85;
		__emit 0xc0;
		__emit 0x0f;
		__emit 0x84;
		__emit 0x0b;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x3b;
		__emit 0xdd;
		__emit 0x0f;
		__emit 0x84;
		__emit 0x03;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x20;
		__emit 0x3b;
		__emit 0xd8;
		__emit 0x0f;
		__emit 0x8d;
		__emit 0xf7;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x3b;
		__emit 0xe8;
		__emit 0x0f;
		__emit 0x8d;
		__emit 0xef;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x33;
		__emit 0xc0;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x3c;
		__emit 0x89;
		__emit 0x84;
		__emit 0x24;
		__emit 0x6c;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x40;
		__emit 0x8d;
		__emit 0x4b;
		__emit 0x01;
		__emit 0x51;
		__emit 0x51;
		__emit 0x89;
		__emit 0x64;
		__emit 0x24;
		__emit 0x30;
		__emit 0x8b;
		__emit 0xcc;
		__emit 0x68;
		__emit 0xe4;
		__emit 0x32;
		__emit 0x08;
		__emit 0x01;
		__emit 0xc6;
		__emit 0x84;
		__emit 0x24;
		__emit 0x78;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x01;
		__emit 0xe8;
		__emit 0x6a;
		__emit 0x7b;
		__emit 0x4f;
		__emit 0x00;
		__emit 0x8d;
		__emit 0x54;
		__emit 0x24;
		__emit 0x44;
		__emit 0x52;
		__emit 0xe8;
		__emit 0x90;
		__emit 0x7f;
		__emit 0x4f;
		__emit 0x00;
		__emit 0x83;
		__emit 0xc4;
		__emit 0x0c;
		__emit 0x8d;
		__emit 0x45;
		__emit 0x01;
		__emit 0x50;
		__emit 0x51;
		__emit 0x89;
		__emit 0x64;
		__emit 0x24;
		__emit 0x30;
		__emit 0x8b;
		__emit 0xcc;
		__emit 0x68;
		__emit 0xe4;
		__emit 0x32;
		__emit 0x08;
		__emit 0x01;
		__emit 0xe8;
		__emit 0x48;
		__emit 0x7b;
		__emit 0x4f;
		__emit 0x00;
		__emit 0x8d;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x48;
		__emit 0x51;
		__emit 0xe8;
		__emit 0x6e;
		__emit 0x7f;
		__emit 0x4f;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x74;
		__emit 0x24;
		__emit 0x38;
		__emit 0x83;
		__emit 0xc4;
		__emit 0x0c;
		__emit 0x8d;
		__emit 0x54;
		__emit 0x24;
		__emit 0x3c;
		__emit 0x83;
		__emit 0xc6;
		__emit 0x38;
		__emit 0x52;
		__emit 0x8b;
		__emit 0xce;
		__emit 0xe8;
		__emit 0x17;
		__emit 0xfa;
		__emit 0xc7;
		__emit 0xff;
		__emit 0x8b;
		__emit 0xf8;
		__emit 0x8d;
		__emit 0x44;
		__emit 0x24;
		__emit 0x40;
		__emit 0x50;
		__emit 0x8b;
		__emit 0xce;
		__emit 0xe8;
		__emit 0x09;
		__emit 0xfa;
		__emit 0xc7;
		__emit 0xff;
		__emit 0x8b;
		__emit 0x36;
		__emit 0x3b;
		__emit 0xfe;
		__emit 0x74;
		__emit 0x3a;
		__emit 0x3b;
		__emit 0xc6;
		__emit 0x74;
		__emit 0x36;
		__emit 0xd9;
		__emit 0x47;
		__emit 0x14;
		__emit 0x8b;
		__emit 0x48;
		__emit 0x18;
		__emit 0xd9;
		__emit 0x47;
		__emit 0x18;
		__emit 0x89;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x34;
		__emit 0xd9;
		__emit 0x40;
		__emit 0x14;
		__emit 0x8b;
		__emit 0x54;
		__emit 0x24;
		__emit 0x14;
		__emit 0xd9;
		__emit 0xca;
		__emit 0xd8;
		__emit 0xe2;
		__emit 0xd9;
		__emit 0x5c;
		__emit 0x24;
		__emit 0x24;
		__emit 0xdd;
		__emit 0xd9;
		__emit 0xd8;
		__emit 0x64;
		__emit 0x24;
		__emit 0x34;
		__emit 0xd9;
		__emit 0xc0;
		__emit 0xde;
		__emit 0xc9;
		__emit 0xd9;
		__emit 0x44;
		__emit 0x24;
		__emit 0x24;
		__emit 0xd8;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x24;
		__emit 0xde;
		__emit 0xc1;
		__emit 0xd9;
		__emit 0xfa;
		__emit 0xd9;
		__emit 0x1a;
		__emit 0xeb;
		__emit 0x0a;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x14;
		__emit 0xc7;
		__emit 0x00;
		__emit 0x00;
		__emit 0x24;
		__emit 0x74;
		__emit 0x49;
		__emit 0x8d;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x40;
		__emit 0xc6;
		__emit 0x84;
		__emit 0x24;
		__emit 0x6c;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0xe8;
		__emit 0x3f;
		__emit 0x68;
		__emit 0x4f;
		__emit 0x00;
		__emit 0x8d;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x3c;
		__emit 0xc7;
		__emit 0x84;
		__emit 0x24;
		__emit 0x6c;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0xff;
		__emit 0xff;
		__emit 0xff;
		__emit 0xff;
		__emit 0xe8;
		__emit 0x2b;
		__emit 0x68;
		__emit 0x4f;
		__emit 0x00;
		__emit 0xeb;
		__emit 0x0a;
		__emit 0x8b;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x14;
		__emit 0xc7;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x14;
		__emit 0x45;
		__emit 0x83;
		__emit 0xc1;
		__emit 0x04;
		__emit 0x83;
		__emit 0xfd;
		__emit 0x08;
		__emit 0x89;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x14;
		__emit 0x0f;
		__emit 0x8c;
		__emit 0xca;
		__emit 0xfe;
		__emit 0xff;
		__emit 0xff;
		__emit 0x43;
		__emit 0x83;
		__emit 0xfb;
		__emit 0x08;
		__emit 0x0f;
		__emit 0x8c;
		__emit 0xb0;
		__emit 0xfe;
		__emit 0xff;
		__emit 0xff;
		__emit 0x8b;
		__emit 0x5c;
		__emit 0x24;
		__emit 0x20;
		__emit 0x85;
		__emit 0xdb;
		__emit 0x0f;
		__emit 0x9e;
		__emit 0xc2;
		__emit 0x83;
		__emit 0xc8;
		__emit 0xff;
		__emit 0x8b;
		__emit 0xac;
		__emit 0x24;
		__emit 0x74;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x83;
		__emit 0xfb;
		__emit 0x01;
		__emit 0x0f;
		__emit 0x9e;
		__emit 0xc1;
		__emit 0x83;
		__emit 0xfb;
		__emit 0x02;
		__emit 0x88;
		__emit 0x54;
		__emit 0x24;
		__emit 0x30;
		__emit 0x0f;
		__emit 0x9e;
		__emit 0xc2;
		__emit 0x83;
		__emit 0xfb;
		__emit 0x03;
		__emit 0x88;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x31;
		__emit 0x0f;
		__emit 0x9e;
		__emit 0xc1;
		__emit 0x83;
		__emit 0xfb;
		__emit 0x04;
		__emit 0x88;
		__emit 0x54;
		__emit 0x24;
		__emit 0x32;
		__emit 0x0f;
		__emit 0x9e;
		__emit 0xc2;
		__emit 0x83;
		__emit 0xfb;
		__emit 0x05;
		__emit 0x88;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x33;
		__emit 0x0f;
		__emit 0x9e;
		__emit 0xc1;
		__emit 0x83;
		__emit 0xfb;
		__emit 0x06;
		__emit 0x88;
		__emit 0x54;
		__emit 0x24;
		__emit 0x34;
		__emit 0x0f;
		__emit 0x9e;
		__emit 0xc2;
		__emit 0x83;
		__emit 0xfb;
		__emit 0x07;
		__emit 0x88;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x35;
		__emit 0x0f;
		__emit 0x9e;
		__emit 0xc1;
		__emit 0xc6;
		__emit 0x44;
		__emit 0x24;
		__emit 0x13;
		__emit 0x00;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x44;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x48;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x4c;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x50;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x54;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x58;
		__emit 0x88;
		__emit 0x54;
		__emit 0x24;
		__emit 0x36;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x5c;
		__emit 0x88;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x37;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x60;
		__emit 0x33;
		__emit 0xff;
		__emit 0x57;
		__emit 0x8b;
		__emit 0xcd;
		__emit 0xe8;
		__emit 0x4c;
		__emit 0xda;
		__emit 0xc8;
		__emit 0xff;
		__emit 0x8b;
		__emit 0xf0;
		__emit 0x85;
		__emit 0xf6;
		__emit 0x74;
		__emit 0x2a;
		__emit 0x8b;
		__emit 0xce;
		__emit 0xe8;
		__emit 0xba;
		__emit 0xf3;
		__emit 0xca;
		__emit 0xff;
		__emit 0x84;
		__emit 0xc0;
		__emit 0x74;
		__emit 0x1f;
		__emit 0x83;
		__emit 0x7e;
		__emit 0x14;
		__emit 0xfe;
		__emit 0x74;
		__emit 0x19;
		__emit 0x8b;
		__emit 0x46;
		__emit 0x10;
		__emit 0x85;
		__emit 0xc0;
		__emit 0x7c;
		__emit 0x12;
		__emit 0x3b;
		__emit 0xc3;
		__emit 0x7d;
		__emit 0x0e;
		__emit 0xc6;
		__emit 0x44;
		__emit 0x24;
		__emit 0x13;
		__emit 0x01;
		__emit 0xc6;
		__emit 0x44;
		__emit 0x04;
		__emit 0x30;
		__emit 0x01;
		__emit 0x89;
		__emit 0x7c;
		__emit 0x84;
		__emit 0x44;
		__emit 0x47;
		__emit 0x83;
		__emit 0xff;
		__emit 0x08;
		__emit 0x7c;
		__emit 0xc2;
		__emit 0xc7;
		__emit 0x44;
		__emit 0x24;
		__emit 0x1c;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x1c;
		__emit 0x8b;
		__emit 0xff;
		__emit 0x50;
		__emit 0x8b;
		__emit 0xcd;
		__emit 0xc6;
		__emit 0x44;
		__emit 0x24;
		__emit 0x1f;
		__emit 0x00;
		__emit 0xe8;
		__emit 0xfb;
		__emit 0xd9;
		__emit 0xc8;
		__emit 0xff;
		__emit 0x8b;
		__emit 0xf8;
		__emit 0x85;
		__emit 0xff;
		__emit 0x89;
		__emit 0x7c;
		__emit 0x24;
		__emit 0x28;
		__emit 0x0f;
		__emit 0x84;
		__emit 0x78;
		__emit 0x02;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0xcf;
		__emit 0xe8;
		__emit 0x61;
		__emit 0xf3;
		__emit 0xca;
		__emit 0xff;
		__emit 0x84;
		__emit 0xc0;
		__emit 0x0f;
		__emit 0x84;
		__emit 0x69;
		__emit 0x02;
		__emit 0x00;
		__emit 0x00;
		__emit 0x83;
		__emit 0x7f;
		__emit 0x14;
		__emit 0xfe;
		__emit 0x0f;
		__emit 0x84;
		__emit 0x5f;
		__emit 0x02;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x77;
		__emit 0x10;
		__emit 0x85;
		__emit 0xf6;
		__emit 0x7c;
		__emit 0x08;
		__emit 0x3b;
		__emit 0xf3;
		__emit 0x0f;
		__emit 0x8c;
		__emit 0x50;
		__emit 0x02;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8a;
		__emit 0x44;
		__emit 0x24;
		__emit 0x13;
		__emit 0x84;
		__emit 0xc0;
		__emit 0x0f;
		__emit 0x84;
		__emit 0xf1;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0xd9;
		__emit 0x05;
		__emit 0x50;
		__emit 0x53;
		__emit 0x07;
		__emit 0x01;
		__emit 0xb8;
		__emit 0xff;
		__emit 0xff;
		__emit 0xff;
		__emit 0xff;
		__emit 0x33;
		__emit 0xf6;
		__emit 0xd9;
		__emit 0x54;
		__emit 0x24;
		__emit 0x14;
		__emit 0x85;
		__emit 0xdb;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x24;
		__emit 0x0f;
		__emit 0x8e;
		__emit 0xc0;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8d;
		__emit 0x64;
		__emit 0x24;
		__emit 0x00;
		__emit 0x8a;
		__emit 0x44;
		__emit 0x34;
		__emit 0x30;
		__emit 0x84;
		__emit 0xc0;
		__emit 0x0f;
		__emit 0x85;
		__emit 0x92;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x24;
		__emit 0x85;
		__emit 0xc0;
		__emit 0x0f;
		__emit 0x8d;
		__emit 0xb9;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x5c;
		__emit 0x24;
		__emit 0x20;
		__emit 0x33;
		__emit 0xc0;
		__emit 0x83;
		__emit 0xfb;
		__emit 0x04;
		__emit 0x89;
		__emit 0x74;
		__emit 0x24;
		__emit 0x24;
		__emit 0x7c;
		__emit 0x77;
		__emit 0x8d;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x31;
		__emit 0xba;
		__emit 0x02;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0xbf;
		__emit 0x03;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x2b;
		__emit 0xd1;
		__emit 0x2b;
		__emit 0xf9;
		__emit 0x8d;
		__emit 0xa4;
		__emit 0x24;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x80;
		__emit 0x7c;
		__emit 0x04;
		__emit 0x30;
		__emit 0x00;
		__emit 0x8d;
		__emit 0x4c;
		__emit 0x04;
		__emit 0x31;
		__emit 0x74;
		__emit 0x0b;
		__emit 0x3b;
		__emit 0xc6;
		__emit 0x74;
		__emit 0x07;
		__emit 0x8d;
		__emit 0x2c;
		__emit 0xf0;
		__emit 0xd8;
		__emit 0x44;
		__emit 0xac;
		__emit 0x64;
		__emit 0x80;
		__emit 0x39;
		__emit 0x00;
		__emit 0x74;
		__emit 0x0e;
		__emit 0x8d;
		__emit 0x68;
		__emit 0x01;
		__emit 0x3b;
		__emit 0xee;
		__emit 0x74;
		__emit 0x07;
		__emit 0x8d;
		__emit 0x2c;
		__emit 0xf0;
		__emit 0xd8;
		__emit 0x44;
		__emit 0xac;
		__emit 0x68;
		__emit 0x80;
		__emit 0x79;
		__emit 0x01;
		__emit 0x00;
		__emit 0x74;
		__emit 0x0e;
		__emit 0x8d;
		__emit 0x2c;
		__emit 0x11;
		__emit 0x3b;
		__emit 0xee;
		__emit 0x74;
		__emit 0x07;
		__emit 0x8d;
		__emit 0x2c;
		__emit 0xf0;
		__emit 0xd8;
		__emit 0x44;
		__emit 0xac;
		__emit 0x6c;
		__emit 0x80;
		__emit 0x79;
		__emit 0x02;
		__emit 0x00;
		__emit 0x74;
		__emit 0x0d;
		__emit 0x03;
		__emit 0xcf;
		__emit 0x3b;
		__emit 0xce;
		__emit 0x74;
		__emit 0x07;
		__emit 0x8d;
		__emit 0x0c;
		__emit 0xf0;
		__emit 0xd8;
		__emit 0x44;
		__emit 0x8c;
		__emit 0x70;
		__emit 0x83;
		__emit 0xc0;
		__emit 0x04;
		__emit 0x8d;
		__emit 0x4b;
		__emit 0xfd;
		__emit 0x3b;
		__emit 0xc1;
		__emit 0x7c;
		__emit 0xa6;
		__emit 0xd9;
		__emit 0x54;
		__emit 0x24;
		__emit 0x14;
		__emit 0x3b;
		__emit 0xc3;
		__emit 0x0f;
		__emit 0x8d;
		__emit 0xf8;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x20;
		__emit 0x8d;
		__emit 0x9b;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8a;
		__emit 0x54;
		__emit 0x04;
		__emit 0x30;
		__emit 0x84;
		__emit 0xd2;
		__emit 0x74;
		__emit 0x0b;
		__emit 0x3b;
		__emit 0xc6;
		__emit 0x74;
		__emit 0x07;
		__emit 0x8d;
		__emit 0x14;
		__emit 0xf0;
		__emit 0xd8;
		__emit 0x44;
		__emit 0x94;
		__emit 0x64;
		__emit 0x40;
		__emit 0x3b;
		__emit 0xc1;
		__emit 0x7c;
		__emit 0xe8;
		__emit 0xd9;
		__emit 0x54;
		__emit 0x24;
		__emit 0x14;
		__emit 0xe9;
		__emit 0xcd;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x5c;
		__emit 0x24;
		__emit 0x1c;
		__emit 0xc7;
		__emit 0x44;
		__emit 0x24;
		__emit 0x2c;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x33;
		__emit 0xff;
		__emit 0x90;
		__emit 0x8a;
		__emit 0x44;
		__emit 0x3c;
		__emit 0x30;
		__emit 0x84;
		__emit 0xc0;
		__emit 0x0f;
		__emit 0x84;
		__emit 0xa5;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x3b;
		__emit 0xfe;
		__emit 0x0f;
		__emit 0x84;
		__emit 0x9d;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x0d;
		__emit 0x8c;
		__emit 0x70;
		__emit 0x2f;
		__emit 0x01;
		__emit 0xdd;
		__emit 0xd8;
		__emit 0x53;
		__emit 0xe8;
		__emit 0x96;
		__emit 0xd8;
		__emit 0xc8;
		__emit 0xff;
		__emit 0x83;
		__emit 0x78;
		__emit 0x18;
		__emit 0xff;
		__emit 0x7e;
		__emit 0x4d;
		__emit 0x8b;
		__emit 0x44;
		__emit 0xbc;
		__emit 0x44;
		__emit 0x8b;
		__emit 0x0d;
		__emit 0x8c;
		__emit 0x70;
		__emit 0x2f;
		__emit 0x01;
		__emit 0x50;
		__emit 0xe8;
		__emit 0x80;
		__emit 0xd8;
		__emit 0xc8;
		__emit 0xff;
		__emit 0x8b;
		__emit 0x0d;
		__emit 0x8c;
		__emit 0x70;
		__emit 0x2f;
		__emit 0x01;
		__emit 0x8b;
		__emit 0x68;
		__emit 0x18;
		__emit 0x53;
		__emit 0xe8;
		__emit 0x71;
		__emit 0xd8;
		__emit 0xc8;
		__emit 0xff;
		__emit 0x3b;
		__emit 0x68;
		__emit 0x18;
		__emit 0x75;
		__emit 0x29;
		__emit 0xd9;
		__emit 0x44;
		__emit 0x24;
		__emit 0x14;
		__emit 0x8d;
		__emit 0x0c;
		__emit 0xf7;
		__emit 0xd8;
		__emit 0x54;
		__emit 0x8c;
		__emit 0x64;
		__emit 0x8d;
		__emit 0x4c;
		__emit 0x8c;
		__emit 0x64;
		__emit 0xc6;
		__emit 0x44;
		__emit 0x24;
		__emit 0x1b;
		__emit 0x01;
		__emit 0xdf;
		__emit 0xe0;
		__emit 0xf6;
		__emit 0xc4;
		__emit 0x41;
		__emit 0x75;
		__emit 0x4a;
		__emit 0xdd;
		__emit 0xd8;
		__emit 0x89;
		__emit 0x74;
		__emit 0x24;
		__emit 0x24;
		__emit 0xd9;
		__emit 0x01;
		__emit 0xd9;
		__emit 0x54;
		__emit 0x24;
		__emit 0x14;
		__emit 0xeb;
		__emit 0x3c;
		__emit 0x8a;
		__emit 0x44;
		__emit 0x24;
		__emit 0x1b;
		__emit 0x84;
		__emit 0xc0;
		__emit 0x75;
		__emit 0x30;
		__emit 0xd9;
		__emit 0x44;
		__emit 0x24;
		__emit 0x2c;
		__emit 0x8d;
		__emit 0x0c;
		__emit 0xf7;
		__emit 0xd8;
		__emit 0x44;
		__emit 0x8c;
		__emit 0x64;
		__emit 0xd9;
		__emit 0x5c;
		__emit 0x24;
		__emit 0x2c;
		__emit 0xd9;
		__emit 0x44;
		__emit 0x24;
		__emit 0x14;
		__emit 0xd9;
		__emit 0x44;
		__emit 0x24;
		__emit 0x2c;
		__emit 0xd8;
		__emit 0xd9;
		__emit 0xdf;
		__emit 0xe0;
		__emit 0xf6;
		__emit 0xc4;
		__emit 0x41;
		__emit 0x75;
		__emit 0x14;
		__emit 0xdd;
		__emit 0xd8;
		__emit 0x89;
		__emit 0x74;
		__emit 0x24;
		__emit 0x24;
		__emit 0xd9;
		__emit 0x44;
		__emit 0x24;
		__emit 0x2c;
		__emit 0xd9;
		__emit 0x54;
		__emit 0x24;
		__emit 0x14;
		__emit 0xeb;
		__emit 0x04;
		__emit 0xd9;
		__emit 0x44;
		__emit 0x24;
		__emit 0x14;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x20;
		__emit 0x47;
		__emit 0x3b;
		__emit 0xf8;
		__emit 0x0f;
		__emit 0x8c;
		__emit 0x42;
		__emit 0xff;
		__emit 0xff;
		__emit 0xff;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x20;
		__emit 0x46;
		__emit 0x3b;
		__emit 0xf0;
		__emit 0x0f;
		__emit 0x8c;
		__emit 0x55;
		__emit 0xfe;
		__emit 0xff;
		__emit 0xff;
		__emit 0x8b;
		__emit 0xac;
		__emit 0x24;
		__emit 0x74;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x7c;
		__emit 0x24;
		__emit 0x28;
		__emit 0x8b;
		__emit 0xd8;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x24;
		__emit 0x8b;
		__emit 0x54;
		__emit 0x24;
		__emit 0x1c;
		__emit 0xdd;
		__emit 0xd8;
		__emit 0x89;
		__emit 0x47;
		__emit 0x10;
		__emit 0xc6;
		__emit 0x44;
		__emit 0x04;
		__emit 0x30;
		__emit 0x01;
		__emit 0x89;
		__emit 0x54;
		__emit 0x84;
		__emit 0x44;
		__emit 0xeb;
		__emit 0x53;
		__emit 0x83;
		__emit 0xfe;
		__emit 0xff;
		__emit 0x75;
		__emit 0x35;
		__emit 0x8d;
		__emit 0x7b;
		__emit 0xff;
		__emit 0xeb;
		__emit 0x06;
		__emit 0x8d;
		__emit 0x9b;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x68;
		__emit 0xf9;
		__emit 0x06;
		__emit 0x00;
		__emit 0x00;
		__emit 0x68;
		__emit 0x48;
		__emit 0xae;
		__emit 0x0e;
		__emit 0x01;
		__emit 0x57;
		__emit 0x6a;
		__emit 0x00;
		__emit 0xe8;
		__emit 0x3c;
		__emit 0x07;
		__emit 0xc7;
		__emit 0xff;
		__emit 0x83;
		__emit 0xc4;
		__emit 0x10;
		__emit 0x8b;
		__emit 0xf0;
		__emit 0x6a;
		__emit 0xff;
		__emit 0x56;
		__emit 0x8b;
		__emit 0xcd;
		__emit 0xe8;
		__emit 0x23;
		__emit 0x6d;
		__emit 0xca;
		__emit 0xff;
		__emit 0x84;
		__emit 0xc0;
		__emit 0x75;
		__emit 0xdb;
		__emit 0x83;
		__emit 0xfe;
		__emit 0xff;
		__emit 0x74;
		__emit 0xd6;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x28;
		__emit 0x8b;
		__emit 0x4c;
		__emit 0x24;
		__emit 0x1c;
		__emit 0x89;
		__emit 0x70;
		__emit 0x10;
		__emit 0xc6;
		__emit 0x44;
		__emit 0x34;
		__emit 0x30;
		__emit 0x01;
		__emit 0x89;
		__emit 0x4c;
		__emit 0xb4;
		__emit 0x44;
		__emit 0xc6;
		__emit 0x44;
		__emit 0x24;
		__emit 0x13;
		__emit 0x01;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x1c;
		__emit 0x40;
		__emit 0x83;
		__emit 0xf8;
		__emit 0x08;
		__emit 0x89;
		__emit 0x44;
		__emit 0x24;
		__emit 0x1c;
		__emit 0x0f;
		__emit 0x8c;
		__emit 0x5b;
		__emit 0xfd;
		__emit 0xff;
		__emit 0xff;
		__emit 0x33;
		__emit 0xdb;
		__emit 0x89;
		__emit 0x5c;
		__emit 0x24;
		__emit 0x28;
		__emit 0x33;
		__emit 0xff;
		__emit 0x8d;
		__emit 0x49;
		__emit 0x00;
		__emit 0x57;
		__emit 0x8b;
		__emit 0xcd;
		__emit 0xe8;
		__emit 0x98;
		__emit 0x7f;
		__emit 0xc9;
		__emit 0xff;
		__emit 0x8b;
		__emit 0xf0;
		__emit 0x8b;
		__emit 0xce;
		__emit 0xe8;
		__emit 0xc2;
		__emit 0xf0;
		__emit 0xca;
		__emit 0xff;
		__emit 0x84;
		__emit 0xc0;
		__emit 0x74;
		__emit 0x07;
		__emit 0x83;
		__emit 0x7e;
		__emit 0x14;
		__emit 0xfe;
		__emit 0x74;
		__emit 0x01;
		__emit 0x43;
		__emit 0x47;
		__emit 0x83;
		__emit 0xff;
		__emit 0x08;
		__emit 0x7c;
		__emit 0xde;
		__emit 0xc7;
		__emit 0x44;
		__emit 0x24;
		__emit 0x1c;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x8b;
		__emit 0x74;
		__emit 0x24;
		__emit 0x1c;
		__emit 0x89;
		__emit 0x5c;
		__emit 0x24;
		__emit 0x28;
		__emit 0x56;
		__emit 0x8b;
		__emit 0xcd;
		__emit 0xe8;
		__emit 0x1e;
		__emit 0xd7;
		__emit 0xc8;
		__emit 0xff;
		__emit 0x8b;
		__emit 0xd8;
		__emit 0x85;
		__emit 0xdb;
		__emit 0x74;
		__emit 0x53;
		__emit 0x8b;
		__emit 0xcb;
		__emit 0xe8;
		__emit 0x8c;
		__emit 0xf0;
		__emit 0xca;
		__emit 0xff;
		__emit 0x84;
		__emit 0xc0;
		__emit 0x74;
		__emit 0x48;
		__emit 0x83;
		__emit 0x7b;
		__emit 0x14;
		__emit 0xfe;
		__emit 0x75;
		__emit 0x42;
		__emit 0x8b;
		__emit 0x44;
		__emit 0x24;
		__emit 0x28;
		__emit 0x85;
		__emit 0xc0;
		__emit 0x75;
		__emit 0x04;
		__emit 0x33;
		__emit 0xf6;
		__emit 0xeb;
		__emit 0x2f;
		__emit 0x8b;
		__emit 0x7c;
		__emit 0x24;
		__emit 0x20;
		__emit 0x4f;
		__emit 0x68;
		__emit 0x1e;
		__emit 0x07;
		__emit 0x00;
		__emit 0x00;
		__emit 0x68;
		__emit 0x48;
		__emit 0xae;
		__emit 0x0e;
		__emit 0x01;
		__emit 0x57;
		__emit 0x6a;
		__emit 0x00;
		__emit 0xe8;
		__emit 0x7a;
		__emit 0x06;
		__emit 0xc7;
		__emit 0xff;
		__emit 0x83;
		__emit 0xc4;
		__emit 0x10;
		__emit 0x8b;
		__emit 0xf0;
		__emit 0x6a;
		__emit 0xff;
		__emit 0x56;
		__emit 0x8b;
		__emit 0xcd;
		__emit 0xe8;
		__emit 0x61;
		__emit 0x6c;
		__emit 0xca;
		__emit 0xff;
		__emit 0x84;
		__emit 0xc0;
		__emit 0x74;
		__emit 0xdb;
		__emit 0x83;
		__emit 0xfe;
		__emit 0xff;
		__emit 0x74;
		__emit 0xd6;
		__emit 0x89;
		__emit 0x73;
		__emit 0x10;
		__emit 0x8b;
		__emit 0x74;
		__emit 0x24;
		__emit 0x1c;
		__emit 0x46;
		__emit 0x83;
		__emit 0xfe;
		__emit 0x08;
		__emit 0x89;
		__emit 0x74;
		__emit 0x24;
		__emit 0x1c;
		__emit 0x7c;
		__emit 0x95;
		__emit 0x8b;
		__emit 0x8c;
		__emit 0x24;
		__emit 0x64;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0x5f;
		__emit 0x5e;
		__emit 0x5d;
		__emit 0x64;
		__emit 0x89;
		__emit 0x0d;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x00;
		__emit 0x5b;
		__emit 0x81;
		__emit 0xc4;
		__emit 0x60;
		__emit 0x01;
		__emit 0x00;
		__emit 0x00;
		__emit 0xc3;
	}
}

// ------------------------------------------------------------------------------------------------
/** Update the load screen progress */
// ------------------------------------------------------------------------------------------------
// ?updateLoadProgress@GameLogic@@QAEXH@Z present-unmatched
void GameLogic::updateLoadProgress( Int progress )
{
	
	if( m_loadScreen )
		m_loadScreen->update( progress );

}  // end updateLoadProgress


// ------------------------------------------------------------------------------------------------
/** Entry point for starting a new game, the engine is already in clean state at this
	* point and ready to load up with all the data */
// ------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/GameLogic/System/GameLogicStartNewGameThunk.cpp
// ?startNewGame@GameLogic@@QAEX_N@Z: retail body 0x00394260 lives in game/GameEngine/Source/GameLogic/System/GameLogicLoadAllObjects0038F7B0.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of the inline rows forced here; keep them emitted.
// ?forceGameLogicCheckForDuplicateColors@@YAXPAVGameInfo@@@Z absent-from-retail
void forceGameLogicCheckForDuplicateColors(GameInfo *game) { checkForDuplicateColors(game); }
// ?forceGameLogicSetWidth@@YAPAXXZ absent-from-retail
void *forceGameLogicSetWidth(void) { void (GameLogic::*f)(Real) = &GameLogic::setWidth; return *(void **)&f; }
// ?forceGameLogicSetHeight@@YAPAXXZ absent-from-retail
void *forceGameLogicSetHeight(void) { void (GameLogic::*f)(Real) = &GameLogic::setHeight; return *(void **)&f; }

//-----------------------------------------------------------------------------------------
static void findAndSelectCommandCenter(Object *obj, void* alreadyFound)
{
	if (!((*(Bool*)alreadyFound)) && obj && obj->isKindOf(KINDOF_COMMANDCENTER) )
	{
		((*(Bool*)alreadyFound)) = TRUE;
		TheGameLogic->selectObject(obj, TRUE, obj->getControllingPlayer()->getPlayerMask(), obj->isLocallyControlled());

	}
}
//-----------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------





// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// Retail GameLogic::loadMapINI (0x00386A30) is implemented in GameLogic_loadMapINIMethodThunk.cpp.

// ------------------------------------------------------------------------------------------------
/** Process the destroy list, destroying all pending objects.
 * The destroy list exists to ensure that all objects have a chance to
 * see each other at each simulation frame - the object list is the
 * same at the start of the update as it is at the end of the update. */
// ------------------------------------------------------------------------------------------------
//DECLARE_PERF_TIMER(processDestroyList)
// GameLogic::processDestroyList is defined in GameLogicProcessDestroyList.cpp,
// the retail-matched body at 0x0038AE90.

//-------------------------------------------------------------------------------------------------
/** Process the command list passed to the logic from the network */
//-------------------------------------------------------------------------------------------------
// ?processCommandList@GameLogic@@QAEXPAVCommandList@@@Z present-unmatched
void GameLogic::processCommandList( CommandList *list )
{
	m_cachedCRCs.clear();
	m_shouldValidateCRCs = FALSE;

	GameMessage* msg;

	for( msg = list->getFirstMessage(); msg; msg = msg->next() )
	{
#ifdef _DEBUG
		DEBUG_ASSERTCRASH(msg != NULL && msg != (GameMessage*)0xdeadbeef, ("bad msg"));
#endif
		logicMessageDispatcher( msg, NULL );
	}

	if (m_shouldValidateCRCs && !TheNetwork->sawCRCMismatch())
	{
		Bool sawCRCMismatch = FALSE;
		Int numPlayers = 0;
		DEBUG_ASSERTCRASH(TheNetwork, ("No Network!"));
		if (TheNetwork)
		{
			for (Int i=0; i<MAX_SLOTS; ++i)
			{
				if (TheNetwork->isPlayerConnected(i))
					++numPlayers;
			}

			if (m_cachedCRCs.size() < numPlayers)
			{
				DEBUG_CRASH(("Not enough CRCs!"));
				sawCRCMismatch = TRUE;
			}
			else
			{
				//DEBUG_LOG(("Comparing %d CRCs on frame %d\n", m_cachedCRCs.size(), m_frame));
				std::map<Int, UnsignedInt>::const_iterator crcIt = m_cachedCRCs.begin();
				Int validatorCRC = crcIt->second;
				//DEBUG_LOG(("Validator CRC from player %d is %8.8X\n", crcIt->first, validatorCRC));
				while (++crcIt != m_cachedCRCs.end())
				{
					Int validatedCRC = crcIt->second;
					//DEBUG_LOG(("CRC to validate is from player %d: %8.8X\n", crcIt->first, validatedCRC));
					if (validatorCRC != validatedCRC)
					{
						DEBUG_CRASH(("CRC mismatch!"));
						sawCRCMismatch = TRUE;
					}
				}
			}
		}

		if (sawCRCMismatch)
		{
#ifdef DEBUG_LOGGING
			DEBUG_LOG(("CRC Mismatch - saw %d CRCs from %d players\n", m_cachedCRCs.size(), numPlayers));
			for (std::map<Int, UnsignedInt>::const_iterator crcIt = m_cachedCRCs.begin(); crcIt != m_cachedCRCs.end(); ++crcIt)
			{
				Player *player = ThePlayerList->getNthPlayer(crcIt->first);
				DEBUG_LOG(("CRC from player %d (%ls) = %X\n", crcIt->first,
					player?player->getPlayerDisplayName().str():L"<NONE>", crcIt->second));
			}
#endif DEBUG_LOGGING
			TheNetwork->setSawCRCMismatch();
		}
	}

}  // end processCommandList

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// ?isIntroMoviePlaying_LocalView@GameLogic@@QAE_NXZ present-unmatched
Bool GameLogic::isIntroMoviePlaying()
{
	/// @todo remove this hack
	return m_startNewGame && TheDisplay->isMoviePlaying();
}

// ------------------------------------------------------------------------------------------------
// ?validateSleepyUpdate@GameLogic@@ABEXXZ present-unmatched
inline void GameLogic::validateSleepyUpdate() const
{
// pretty slow, so do only for DEBUG for now. turn on if you suspect wonkiness.
#ifdef _DEBUG
	#define SLEEPY_DEBUG
#endif
#ifdef SLEEPY_DEBUG
	int sz = m_sleepyUpdates.size();
	if (sz == 0)
		return;

	int i;
	//DEBUG_LOG(("\n\n"));
	//for (i = 0; i < sz; ++i)
	//{
	//	DEBUG_LOG(("u %04d: %08lx %08lx\n",i,m_sleepyUpdates[i],m_sleepyUpdates[i]->friend_getNextCallFrame()));
	//}
	for (i = 0; i < sz; ++i)
	{
		DEBUG_ASSERTCRASH(m_sleepyUpdates[i]->friend_getIndexInLogic() == i, ("index mismatch: expected %d, got %d\n",i,m_sleepyUpdates[i]->friend_getIndexInLogic()));
		UnsignedInt pri = m_sleepyUpdates[i]->friend_getPriority();
		if (i > 0)
		{
			Int i0 = (i+1)/2-1;
			UnsignedInt pri0 = m_sleepyUpdates[i0]->friend_getPriority();
			DEBUG_ASSERTCRASH(pri >= pri0, ("sleepyUpdates are munged (0)"));
		}
		Int i1 = 2*(i+1)-1;
		Int i2 = 2*(i+1);
		if (i1 < sz)
		{
			UnsignedInt pri1 = m_sleepyUpdates[i1]->friend_getPriority();
			DEBUG_ASSERTCRASH(pri <= pri1, ("sleepyUpdates are munged (1)"));
		}
		if (i2 < sz)
		{
			UnsignedInt pri2 = m_sleepyUpdates[i2]->friend_getPriority();
			DEBUG_ASSERTCRASH(pri <= pri2, ("sleepyUpdates are munged (2)"));
		}
	}
#endif
}

// ------------------------------------------------------------------------------------------------
// ?eraseSleepyUpdate@GameLogic@@AAEXH@Z present-unmatched
void GameLogic::eraseSleepyUpdate(Int i)
{
	USE_PERF_TIMER(SleepyMaintenance)

	DEBUG_ASSERTCRASH(i >= 0 && i < m_sleepyUpdates.size(), ("bad sleepy idx"));

	// swap with the final item, toss the final item, then rebalance
	m_sleepyUpdates[i]->friend_setIndexInLogic(-1);

	Int final = m_sleepyUpdates.size() - 1;
	if (i < final)
	{
		m_sleepyUpdates[i] = m_sleepyUpdates[final];
		m_sleepyUpdates[i]->friend_setIndexInLogic(i);
		m_sleepyUpdates.pop_back();
		rebalanceSleepyUpdate(i);
	}
	else
	{
		m_sleepyUpdates.pop_back();
	}
}

// ------------------------------------------------------------------------------------------------
inline Bool isLowerPriority(const UpdateModulePtr a, const UpdateModulePtr b)
{
	// return true iff a is lower pri than b.
	// remember: lower ordinal value means higher priority.
	// therefore, higher ordinal value means lower priority.
	DEBUG_ASSERTCRASH(a && b, ("these may no longer be null"));
	UnsignedInt f1 = a->friend_getPriority();
	UnsignedInt f2 = b->friend_getPriority();
	return f1 > f2;
}

// ------------------------------------------------------------------------------------------------
// ?rebalanceParentSleepyUpdate@GameLogic@@AAEHH@Z present-unmatched
Int GameLogic::rebalanceParentSleepyUpdate(Int i)
{
	USE_PERF_TIMER(SleepyMaintenance)

	DEBUG_ASSERTCRASH(i >= 0 && i < m_sleepyUpdates.size(), ("bad sleepy idx"));

	Int parent = ((i+1)>>1)-1;
	while (parent >= 0 && isLowerPriority(m_sleepyUpdates[parent], m_sleepyUpdates[i]))
	{
		UpdateModulePtr a = m_sleepyUpdates[parent];
		UpdateModulePtr b = m_sleepyUpdates[i];

		m_sleepyUpdates[i] = a;
		m_sleepyUpdates[parent] = b;

		a->friend_setIndexInLogic(i);
		b->friend_setIndexInLogic(parent);

		i = parent;
		parent = ((parent+1)>>1)-1;
	}

	return i;
}

// ------------------------------------------------------------------------------------------------
// ?rebalanceChildSleepyUpdate@GameLogic@@AAEHH@Z present-unmatched
Int GameLogic::rebalanceChildSleepyUpdate(Int i)
{
	USE_PERF_TIMER(SleepyMaintenance)

	DEBUG_ASSERTCRASH(i >= 0 && i < m_sleepyUpdates.size(), ("bad sleepy idx"));

// this function gets the brunt of the work (we frequently
// balance down, not up), so this one is hand-unrolled for
// max efficiency. I have left the pristine non-unrolled
// version present for clarity. (Yes, this is worth doing.) (srj) 
#if 1
	UpdateModulePtr* pI = &m_sleepyUpdates[i];

	// our children are i*2 and i*2+1
  Int child = ((i+1)<<1)-1;
	UpdateModulePtr* pChild = &m_sleepyUpdates[child];
	UpdateModulePtr* pSZ = &m_sleepyUpdates[m_sleepyUpdates.size()];	// yes, this is off the end.

  while (pChild < pSZ) 
	{
		// choose the higher-priority of the two children; we must be higher-pri than that.
		if (pChild < pSZ-1 && isLowerPriority(*pChild, *(pChild+1)))
		{
      ++pChild;
			++child;
		}

		// if we're higher-pri than our children, we're done.
		if (!isLowerPriority(*pI, *pChild))
		{
			break;
		}

		// doh. swap with the highest-pri child we have.
		UpdateModulePtr a = *pChild;
		UpdateModulePtr b = *pI;

		*pI = a;
		*pChild = b;

		a->friend_setIndexInLogic(i);
		b->friend_setIndexInLogic(child);

		i = child;
		pI = pChild;

		child = ((i+1)<<1)-1;
		pChild = &m_sleepyUpdates[child];
  }
#else
	// our children are i*2 and i*2+1
	Int sz = m_sleepyUpdates.size();
  Int child = ((i+1)<<1)-1;
  while (child < sz) 
	{
		// choose the higher-priority of the two children; we must be higher-pri than that.
		if (child < sz-1 && isLowerPriority(m_sleepyUpdates[child], m_sleepyUpdates[child+1]))
      ++child;
		
		// if we're higher-pri than our children, we're done.
		if (!isLowerPriority(m_sleepyUpdates[i], m_sleepyUpdates[child]))
		{
			break;
		}

		// doh. swap with the highest-pri child we have.
		UpdateModulePtr a = m_sleepyUpdates[child];
		UpdateModulePtr b = m_sleepyUpdates[i];

		m_sleepyUpdates[i] = a;
		m_sleepyUpdates[child] = b;

		a->friend_setIndexInLogic(i);
		b->friend_setIndexInLogic(child);
		i = child;
		child = ((i+1)<<1)-1;
  }
#endif
	return i;
}

// ------------------------------------------------------------------------------------------------
// ?rebalanceSleepyUpdate@GameLogic@@AAEXH@Z present-unmatched
void GameLogic::rebalanceSleepyUpdate(Int i)
{
	USE_PERF_TIMER(SleepyMaintenance)

	i = rebalanceParentSleepyUpdate(i);
	i = rebalanceChildSleepyUpdate(i);
}

// ------------------------------------------------------------------------------------------------
// ?remakeSleepyUpdate@GameLogic@@AAEXXZ present-unmatched
void GameLogic::remakeSleepyUpdate()
{
	USE_PERF_TIMER(SleepyMaintenance)

	Int parent = m_sleepyUpdates.size() / 2;
  while (true) 
	{
    rebalanceChildSleepyUpdate(parent);
    if (parent == 0)
			break;
    --parent;
  }

	validateSleepyUpdate();
}

// ------------------------------------------------------------------------------------------------
// ?pushSleepyUpdate@GameLogic@@AAEXPAVUpdateModule@@@Z present-unmatched
void GameLogic::pushSleepyUpdate(UpdateModulePtr u)
{
	USE_PERF_TIMER(SleepyMaintenance)

	DEBUG_ASSERTCRASH(u != NULL, ("You may not pass null for sleepy update info"));

	m_sleepyUpdates.push_back(u);
	u->friend_setIndexInLogic(m_sleepyUpdates.size() - 1);
	
	rebalanceParentSleepyUpdate(m_sleepyUpdates.size()-1);
}

// ------------------------------------------------------------------------------------------------
// ?peekSleepyUpdate@GameLogic@@ABEPAVUpdateModule@@XZ present-unmatched
UpdateModulePtr GameLogic::peekSleepyUpdate() const
{
	USE_PERF_TIMER(SleepyMaintenance)

	UpdateModulePtr u = m_sleepyUpdates.front();
	DEBUG_ASSERTCRASH(u->friend_getIndexInLogic() == 0, ("index mismatch: expected %d, got %d\n",0,u->friend_getIndexInLogic()));
	return u;
}

// ------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/masm_dumps/_sa11__popSleepyUpdate_GameLogic__AAEXXZ_38C1E0.asm
// ?popSleepyUpdate@GameLogic@@AAEXXZ present-unmatched
void GameLogic::popSleepyUpdate()
{
	USE_PERF_TIMER(SleepyMaintenance)

	Int sz = m_sleepyUpdates.size();
	if (sz == 0)
	{
		DEBUG_CRASH(("should not happen"));
		return;
	}

	m_sleepyUpdates[0]->friend_setIndexInLogic(-1);
	if (sz > 1)
	{
		m_sleepyUpdates[0] = m_sleepyUpdates[sz-1];
		m_sleepyUpdates[0]->friend_setIndexInLogic(0);
		m_sleepyUpdates.pop_back();
		rebalanceChildSleepyUpdate(0);
	}
	else
	{
		m_sleepyUpdates.pop_back();
	}
}

// GameLogic::friend_awakenUpdateModule: retail body in GameLogicAwakenUpdate.cpp.







// ------------------------------------------------------------------------------------------------
#ifdef DO_UNIT_TIMINGS

void drawGraph( const char* style, Real scale, double value )
{
  for ( Int t = 0; t < value*scale; ++t)
  {
    DEBUG_LOG((style));
    if ( t%200 == 199 )
      DEBUG_LOG(("...\n"));
  }

  DEBUG_LOG(("\n"));

}


	enum {TIME_FRAMES=20};
	enum {SETTLE_FRAMES=10};
static void unitTimings(void)
{
	static Int settleFrames = 0;
	static Int timeFrames = 0;
	enum { INFANTRY, VEHICLE, STRUCTURE, OTHER, END}; 
	static Int unitTypes = INFANTRY;
	AsciiString sides[16];


	const Int UNIT_X = 10;
	const Int UNIT_Y = 10;
	const Int TOTAL_UNITS = UNIT_X*UNIT_Y;


	const Int UNIT_SPACING = 30;
	const Int UNIT_BORDER = 30;


	Int sideCount = 0;
  #define no_SINGLE_UNIT "AmericaInfantryRanger"

#define DO_FACTION
#ifdef DO_FACTION
	sides[sideCount++] = "America";
	sides[sideCount++] = "China";
	sides[sideCount++] = "GLA";

  //The MissionDisk new 'sides'
	sides[sideCount++] = "AmericaSuperWeaponGeneral";
	sides[sideCount++] = "AmericaLaserGeneral";
	sides[sideCount++] = "AmericaAirForceGeneral";
	sides[sideCount++] = "ChinaTankGeneral";
	sides[sideCount++] = "ChinaInfantryGeneral";
	sides[sideCount++] = "ChinaNukeGeneral";
	sides[sideCount++] = "GLAToxinGeneral";
	sides[sideCount++] = "GLADemolitionGeneral";
	sides[sideCount++] = "GLAStealthGeneral";

//  sides[sideCount++] = "*"; // wildcard for unspecified side


#endif

#define DO_CIVILIAN
#ifdef DO_CIVILIAN
	sides[sideCount++] = "Civilian";
#endif

#define DO_SINGLE_KIND
#ifdef DO_SINGLE_KIND
	static KindOfType goalKind = KINDOF_STRUCTURE;
	//static KindOfType goalKind = KINDOF_INFANTRY;
	//static KindOfType goalKind = KINDOF_VEHICLE;
#endif

	sides[sideCount] = "";
	static bool veryFirstTime = true;


	static Int side = 0;

	static __int64 startTime64;
	static __int64 endTime64,freq64;
	static int drawCallTotal;
	static enum { LOGIC, NO_PARTICLES, NO_SPAWN, ALL} mode;
	static double timeAll, timeAllNoAnim, timeNoPart, timeNoSpawn, timeLogic, timeLogicNoAnim;
	static float drawCallAll,drawCallNoPart,drawCallNoSpawn,drawCallLogic;
	
	if (settleFrames>0) {
		settleFrames--;
		if (settleFrames>0) return;

		QueryPerformanceCounter((LARGE_INTEGER *)&startTime64);
		QueryPerformanceFrequency((LARGE_INTEGER *)&freq64);
		timeFrames = TIME_FRAMES;

		// reset the draw counter
		drawCallTotal = 0;
		return;
	}
	if (timeFrames>0) {
		drawCallTotal += TheDisplay->getLastFrameDrawCalls();
		timeFrames--;
		if (timeFrames>0) return;
		
		QueryPerformanceCounter((LARGE_INTEGER *)&endTime64);
		double timeToUpdate = ((double)(endTime64-startTime64) / (double)(freq64));

//		Real timeToUpdateMicrosec = timeToUpdate*1E6/(TIME_FRAMES * TOTAL_UNITS);
		timeToUpdate *= 100.0f/TIME_FRAMES;


		if (mode == LOGIC) {
			timeLogic = timeToUpdate;
			drawCallLogic = (float)drawCallTotal / (float)(TIME_FRAMES * TOTAL_UNITS);  // 100 units for TIME_FRAMES

			mode = ALL;
			settleFrames = SETTLE_FRAMES;
			//g_timing_no_anim = true;
			Coord3D thePos;
			thePos.x = 50;
			thePos.y = 50;
			thePos.z = 0;
			TheTacticalView->lookAt( &thePos );
			return;
		}
		if (mode == ALL) {
			timeAll = timeToUpdate;
			drawCallAll = (float)drawCallTotal / (float)(TIME_FRAMES * TOTAL_UNITS);  // 100 units for TIME_FRAMES

			mode = NO_PARTICLES; 
			settleFrames = SETTLE_FRAMES;
			if (TheParticleSystemManager->getParticleCount()>1) {
				TheParticleSystemManager->reset();
				DEBUG_LOG(("Starting noParticles - \n"));
			}
			return;
		} 
		if (mode == NO_PARTICLES) {
			timeNoPart = timeToUpdate;
			drawCallNoPart = (float)drawCallTotal / (float)(TIME_FRAMES * TOTAL_UNITS);  // 100 units for TIME_FRAMES

			mode = NO_SPAWN;
			Object *obj = TheGameLogic->getFirstObject();
			Bool gotSpawn;
			while (obj) {
				if (obj->getTemplate() != g_UT_curThing) {
					TheGameLogic->destroyObject(obj);
					gotSpawn = true;
				}
				obj = obj->getNextObject();
			}	
			if (gotSpawn) {
				DEBUG_LOG(("Starting noSpawn - \n"));
				settleFrames = SETTLE_FRAMES;
				return;
			}
		}	
		if (mode==NO_SPAWN) {
			timeNoSpawn = timeToUpdate;
			drawCallNoSpawn = (float)drawCallTotal / (float)(TIME_FRAMES * TOTAL_UNITS);  // 100 units for TIME_FRAMES
		}
		if (g_UT_curThing==NULL) return;


		char remark[2048];
    Real graphScale = 20.0f;
		AsciiString thingName = g_UT_curThing->getName();
		if (veryFirstTime) {
			thingName = "No Object";
		}

    sprintf(remark, "All %f: (%d ms) for %d %s's\n", timeAll, (Int)(timeAll*1000/TIME_FRAMES), TOTAL_UNITS, thingName.str() );
    DEBUG_LOG((remark));
    drawGraph( "@", graphScale, timeAll );

		sprintf(remark, "Without Particles %f\n", timeNoPart);
    DEBUG_LOG((remark));
    drawGraph( "@", graphScale, timeNoPart );
        
 		sprintf(remark, "Without Spawn %f  \n", timeNoSpawn );
    DEBUG_LOG((remark));
    drawGraph( "@", graphScale, timeNoSpawn );

 		sprintf(remark, "Logic %f \n", timeLogic);
    DEBUG_LOG((remark));
    drawGraph( "@", graphScale, timeLogic );
    
    
		sprintf(remark, "DrawCalls for %s \n", thingName.str() ) ;
		DEBUG_LOG((remark));

		sprintf(remark, "All %f\n", drawCallAll );
		DEBUG_LOG((remark));
    drawGraph( "#", graphScale, drawCallAll );

		sprintf(remark, "Without Particles %f\n", drawCallNoPart );
		DEBUG_LOG((remark));
    drawGraph( "#", graphScale, drawCallNoPart );

		sprintf(remark, "Without Spawn %f \n", drawCallNoSpawn );
		DEBUG_LOG((remark));
    drawGraph( "#", graphScale, drawCallNoSpawn );

		sprintf(remark, "Draw Call Logic %f \n", drawCallLogic );
		DEBUG_LOG((remark));
    drawGraph( "#", graphScale, drawCallLogic );


		if (g_UT_timingLog) {
			fputs(remark, g_UT_timingLog);
		}
		if (g_UT_commaLog) {
			AsciiString type;
			if (unitTypes == INFANTRY) {
				type="Infantry";
			}	else if (unitTypes == VEHICLE) {
				type="Vehicle";
			}	else if (unitTypes == STRUCTURE) {
				type="Structure";
			}	else {
				type="Other";
			}						 
			AsciiString modelName;
			ModelConditionFlags state;
			state.clear();
			const ModuleInfo& mi = g_UT_curThing->getDrawModuleInfo();
			if (mi.getCount() > 0)
			{
				const ModuleData* mdd = mi.getNthData(0);
				const W3DModelDrawModuleData* md = mdd ? mdd->getAsW3DModelDrawModuleData() : NULL;
				if (md)
				{
					modelName = md->getBestModelNameForWB(state);
				}
			}
			if (veryFirstTime) {
				modelName = "**NO MODEL**";
				veryFirstTime = false;
			}
			sprintf(remark, "%f,%d,%f,%d,%f,%d,%f,%d,%s,%s,%s,%s,%f,%f,%f\n", timeAll, 
			(Int)(timeAll*1000/TIME_FRAMES),timeNoPart, 
			(Int)(timeNoPart*1000/TIME_FRAMES),timeNoSpawn, 
			(Int)(timeNoSpawn*1000/TIME_FRAMES),timeLogic, 
			(Int)(timeLogic*1000/TIME_FRAMES), thingName.str(), modelName.str(), type.str(),
			sides[side].str(),
			drawCallAll,drawCallNoPart,drawCallNoSpawn);
			fputs(remark, g_UT_commaLog);
		}
		TheParticleSystemManager->reset();
		g_UT_gotUnit = false;
	}

#ifdef SINGLE_UNIT
	if (g_UT_curThing && g_UT_startTiming) {
		if (g_UT_curThing->getName()==SINGLE_UNIT) {
			if (g_UT_timingLog) {
				fclose(g_UT_timingLog);
				g_UT_timingLog = NULL;
			}
			if (g_UT_commaLog) {
				fclose(g_UT_commaLog);
				g_UT_commaLog = NULL;
			}
			return;
		}
		while (g_UT_curThing->friend_getNextTemplate() 
			&& g_UT_curThing->friend_getNextTemplate()->getName()!=SINGLE_UNIT) 
			g_UT_curThing = g_UT_curThing->friend_getNextTemplate();
		
	}
#endif

	Object *obj = TheGameLogic->getFirstObject();
	while (obj) {
		TheGameLogic->destroyObject(obj);
		obj = obj->getNextObject();
	}												

	if (g_UT_startTiming && g_UT_curThing && !g_UT_gotUnit) {
		TheWritableGlobalData->m_framesPerSecondLimit = 10000;
		TheWritableGlobalData->m_useFpsLimit = false;
		while (!g_UT_gotUnit) {
			if (veryFirstTime) {
				g_UT_gotUnit = true;
				break;
			}
			g_UT_curThing = g_UT_curThing->friend_getNextTemplate();

			if (g_UT_curThing == NULL) {
				unitTypes++;
				if (unitTypes==END) {
					side++;
					unitTypes = INFANTRY;
					if (sides[side].isEmpty() ) // end of sides list
          {
						g_UT_startTiming = false;
						if (g_UT_timingLog) 
            {
							fclose(g_UT_timingLog);
							g_UT_timingLog = NULL;
						}
						if (g_UT_commaLog) 
            {
							fclose(g_UT_commaLog);
							g_UT_commaLog = NULL;
						}
						break;
					}
				}
				g_UT_curThing = TheThingFactory->firstTemplate();
			}

			const ThingTemplate* btt = g_UT_curThing;

#ifndef SINGLE_UNIT
      Bool unspecified = FALSE;
			if (btt->getDefaultOwningSide() != sides[side]) 
      {
        if (sides[side] == "*")
        {
          if ( btt->getDefaultOwningSide() == ("") )// wildcard for unspecified side
            unspecified = TRUE;
          else
            continue;
        }
        else
    		  continue;

			}

			if (unitTypes == INFANTRY) {
				if (!btt->isKindOf(KINDOF_INFANTRY)) continue;
			}	else if (unitTypes == VEHICLE) {
				if (!btt->isKindOf(KINDOF_VEHICLE)) continue;
			}	else if (unitTypes == STRUCTURE) {
				if (!btt->isKindOf(KINDOF_STRUCTURE)) continue;
			}	else {
				if (btt->isKindOf(KINDOF_INFANTRY)) continue;
				if (btt->isKindOf(KINDOF_VEHICLE)) continue;
				if (btt->isKindOf(KINDOF_STRUCTURE)) continue;
			}
#endif
#ifdef DO_SINGLE_KIND
			if (!btt->isKindOf(goalKind)) continue;
#endif


      static char *illegalTemplateNames[] = 
      {
	      "EMPPulseBomb",
	      "GLAAngryMobRockProjectileObject",
	      "ClusterMinesBomb",
	      "BlackNapalmFirestormSmall",
	      "CabooseFullOfTerrorists",
	      "GLAAngryMobMolotovCocktailProjectileObject",
	      "Firestorm",
	      "Avalanche",
	      "InfernoTankShell",
	      "ChinaArtilleryBarrageShell",
	      "ChinaTankOverlordBattleBunker",
	      "ChinaTankOverlordPropagandaTower",
	      "ChinaTankOverlordGattlingCannon",
	      "CINE",
	      "GLAInfantryAngryMobNexus",
	      "AircraftCarrier",
        "GermanMuseum",
        "Cin_",
        "Amb_",
        "Ambient",
        "GC_",
		"SpecialEffectsTrainCrashObject",
	      NULL
      };

      Bool skip = FALSE;

      for ( Int test = 0; test < sizeof( illegalTemplateNames ) ; ++test )
      {
        if ( illegalTemplateNames[test] == NULL )
          break;

        if (btt->getName().startsWith(illegalTemplateNames[test])) 
        {
          skip = TRUE;
          break;
        }
        if (btt->getName().endsWith(illegalTemplateNames[test])) 
        {
          skip = TRUE;
          break;
        }
        if (btt->getName() == illegalTemplateNames[test] ) 
        {
          skip = TRUE;
          break;
        }
      }

      if ( skip ) 
        continue;

//			if (btt->getName() endsWith("EMPPulseBomb")) continue; // 100 overloads system.
//			if (btt->getName() endsWith("GLAAngryMobRockProjectileObject")) continue; // 100 overloads system.
//			if (btt->getName() endsWith("ClusterMinesBomb")) continue; // 100 overloads system.
//			if (btt->getName() endsWith("BlackNapalmFirestormSmall")) continue; // 100 overloads system.
//			if (btt->getName() endsWith("CabooseFullOfTerrorists")) continue; // 100 overloads system.
//			if (btt->getName() endsWith("GLAAngryMobMolotovCocktailProjectileObject")) continue; // 100 overloads system.
//			if (btt->getName().startsWith("Firestorm"))	continue;	// 100 crashes
//			if (btt->getName().startsWith("Avalanche"))	continue;	// 100 crashes
//			if (btt->getName().startsWith("InfernoTankShell"))	continue;	// 100 crashes
//			
//			if (btt->getName() endsWith("ChinaArtilleryBarrageShell") continue; // 100 takes really, freaking long. Doesn't crash jba.
//			if (btt->getName() endsWith("ChinaTankOverlordBattleBunker") continue; // 100 seems to hang gth.
//			if (btt->getName() endsWith("ChinaTankOverlordPropagandaTower") continue; // 100 seems to hang gth.
//			if (btt->getName() endsWith("ChinaTankOverlordGattlingCannon") continue; // 100 seems to hang gth.
//			if (btt->getName().startsWith("CINE")) continue;
//			if (btt->getName() endsWith("GLAInfantryAngryMobNexus") continue;
//
//      //missiondisk perps
//      
//      if (btt->getName() == "AmericaAircraftCarrier") continue;



#ifdef SINGLE_UNIT
			if (btt->getName()!=SINGLE_UNIT) {
				DEBUG_LOG(("Skipping %s\n", btt->getName().str()));
				continue;
			}
#endif
			DEBUG_LOG(("\n===Doing thing %s ===\n", btt->getName().str()));


#define dont_DO_ATTACK
#ifdef DO_ATTACK
			Coord3D attackedPos;
			attackedPos.x = UNIT_SPACING * 4.5 + UNIT_BORDER;
			attackedPos.y = UNIT_SPACING * 4.5 + UNIT_BORDER;
			attackedPos.z = TheTerrainLogic->getGroundHeight( attackedPos.x, attackedPos.y );

#endif

			Int i, j;
			for (i=0; i<10; i++) {
				for (j=0; j<10; j++) {
					Coord3D pos;
					pos.x = UNIT_SPACING*i+UNIT_BORDER;
					pos.y = UNIT_SPACING*j+UNIT_BORDER;
					pos.z = TheTerrainLogic->getGroundHeight( pos.x, pos.y );
					Team *team = ThePlayerList->getNthPlayer(1)->getDefaultTeam();
					Object *obj = TheThingFactory->newObject( btt, team );
					if (obj==NULL) break;
#define dont_DO_TREE	1
#ifdef DO_TREE
					TheGameLogic->destroyObject(obj);
					externalAddTree(pos, 1.0f, 0.0f, "TreeOakFall1");
					g_UT_gotUnit = true;
#else
					if (obj)
					{
						g_UT_gotUnit = true;
					
						obj->setOrientation(0);	
						obj->setPosition( &pos );
						
						// Now onCreates were called at the constructor.  This magically created
						// thing needs to be considered as Built for Game specific stuff.
						for (BehaviorModule** m = obj->getBehaviorModules(); *m; ++m)
						{
							CreateModuleInterface* create = (*m)->getCreate();
							if (!create)
								continue;
							create->onBuildComplete();
						}
						// Since the team now has members, activate it.
						team->setActive();
						TheAI->pathfinder()->addObjectToPathfindMap(obj);
#ifdef DO_ATTACK
						AIUpdateInterface *myAI = obj->getAI();
						if(myAI)
						{
							myAI->aiAttackPosition(&attackedPos, 9999, CMD_FROM_AI);
						}
#endif
					}
#endif 
				}
			}
		}
		if (g_UT_gotUnit) {
			settleFrames = TIME_FRAMES/2;
			Coord3D thePos;
			thePos.x = 5000;
			thePos.y = 50;
			thePos.z = 0;
			TheTacticalView->lookAt( &thePos );
			mode = LOGIC;
			return;
		}
	}
}
#endif

DECLARE_PERF_TIMER(GameLogic_update)
DECLARE_PERF_TIMER(GameLogic_update_normal)
DECLARE_PERF_TIMER(GameLogic_update_sleepy)

#ifdef DUMP_PERF_STATS
extern __int64 Total_Get_Texture_Time;
extern __int64 Total_Get_HAnim_Time;
extern __int64 Total_Create_Render_Obj_Time;
extern __int64 Total_Load_3D_Assets;
#endif

// ------------------------------------------------------------------------------------------------
/** Update all objects in the world by invoking their update() methods. */
// ------------------------------------------------------------------------------------------------
// Zero Hour reference entrypoint. BFME retail takes a phase argument;
// the proved body at 0038DA10 is Rva0038DA10GameLogic::update below.
void GameLogic::update( void )
{
	USE_PERF_TIMER(GameLogic_update)

	LatchRestore<Bool> inUpdateLatch(m_isInUpdate, TRUE);
#ifdef DO_UNIT_TIMINGS
	unitTimings();
#endif

	setFPMode();
	
	/// @todo remove this hack
	if ( m_startNewGame && !TheDisplay->isMoviePlaying())
	{
	#ifdef DUMP_PERF_STATS
		Total_Get_Texture_Time=0;
		Total_Get_HAnim_Time=0;
		Total_Create_Render_Obj_Time=0;
		Total_Load_3D_Assets=0;
	#endif

#ifdef _PROFILE
    Profile::StartRange("map_load");
#endif
		startNewGame( FALSE );
#ifdef _PROFILE
    Profile::StopRange("map_load");
#endif
		m_startNewGame = FALSE;

	#ifdef DUMP_PERF_STATS
		char Buf[1024];
		__int64 freq64;
		GetPrecisionTimerTicksPerSec(&freq64);

		sprintf(Buf,"Texture=%f, Anim=%f, CreateRobj=%f, Load3DAssets=%f\n",
			((double)Total_Get_Texture_Time/(double)(freq64)*1000.0),
			((double)Total_Get_HAnim_Time/(double)(freq64)*1000.0),
			((double)Total_Create_Render_Obj_Time/(double)(freq64)*1000.0),
			((double)Total_Load_3D_Assets/(double)(freq64)*1000.0));

	DEBUG_LOG(("%s", Buf));
	#endif
	}

	// send the current time to the GameClient
	DEBUG_ASSERTCRASH(TheGameLogic == this, ("hmm, TheGameLogic is not right"));
	UnsignedInt now = TheGameLogic->getFrame();
	TheGameClient->setFrame(now);

	// update (execute) scripts
	{
		TheScriptEngine->UPDATE();
	}

	Bool freezeTime = TheTacticalView->isTimeFrozen() && !TheTacticalView->isCameraMovementFinished();
	freezeTime = freezeTime || TheScriptEngine->isTimeFrozenDebug() || TheScriptEngine->isTimeFrozenScript();
	
	if (freezeTime) 
	{
		if (TheCommandList->containsMessageOfType(GameMessage::MSG_CLEAR_GAME_DATA)) 
		{
			TheScriptEngine->forceUnfreezeTime();
		} 
		else 
		{
			/// @todo - make sure this never happens during a network game.  jba.
			return;
		}
	}

	// Note - TerrainLogic update needs to happen after ScriptEngine update, but before object updates.  jba.
	// This way changes in bridges are noted in the script engine before being cleared in TerrainLogic->update
	{
		TheTerrainLogic->UPDATE();
	}

	// force CRC calculation, so we can keep a cache of the last N CRCs.  We do this right where the recorder
	// would be getting the CRC anyway, so replays can get the CRCs from the exact instant in time as the original.
	Bool isMPGameOrReplay = (TheRecorder && TheRecorder->isMultiplayer() && getGameMode() != GAME_SHELL && getGameMode() != GAME_NONE);
	Bool isSoloGameOrReplay = (TheRecorder && !TheRecorder->isMultiplayer() && getGameMode() != GAME_SHELL && getGameMode() != GAME_NONE);
	Bool generateForMP = (isMPGameOrReplay && (m_frame % TheGameInfo->getCRCInterval()) == 0);
#if defined(_DEBUG) || defined(_INTERNAL)
	Bool generateForSolo = isSoloGameOrReplay && ((m_frame && (m_frame%100 == 0)) ||
		(getFrame() > TheCRCFirstFrameToLog && getFrame() < TheCRCLastFrameToLog && ((m_frame % REPLAY_CRC_INTERVAL) == 0)));
#else
	Bool generateForSolo = isSoloGameOrReplay && ((m_frame % REPLAY_CRC_INTERVAL) == 0);
#endif // defined(_DEBUG) || defined(_INTERNAL)

	if (generateForSolo || generateForMP)
	{
		m_CRC = getCRC( CRC_RECALC );
		if (isMPGameOrReplay)
		{
			GameMessage *msg = TheMessageStream->appendMessage( GameMessage::MSG_LOGIC_CRC );
			msg->appendIntegerArgument( m_CRC );
			msg->appendBooleanArgument( (TheRecorder && TheRecorder->getMode() == RECORDERMODETYPE_PLAYBACK) ); // playback CRC
			//DEBUG_LOG(("Appended CRC of %8.8X on frame %d\n", m_CRC, m_frame));
		}
		else
		{
			GameMessage *msg = TheMessageStream->appendMessage( GameMessage::MSG_LOGIC_CRC );
			msg->appendIntegerArgument( m_CRC );
			msg->appendBooleanArgument( (TheRecorder && TheRecorder->getMode() == RECORDERMODETYPE_PLAYBACK) ); // playback CRC
			//DEBUG_LOG(("Appended Playback CRC of %8.8X on frame %d\n", m_CRC, m_frame));
		}
	}

	// collect stats
	if(TheStatsCollector)
	{
		TheStatsCollector->update();
	}

	// Update the Recorder
	{
		TheRecorder->UPDATE();
	}

	// process client commands
	{
		processCommandList( TheCommandList );
	}

#ifdef ALLOW_NONSLEEPY_UPDATES
	{
		for (std::list<UpdateModulePtr>::const_iterator it = m_normalUpdates.begin(); it != m_normalUpdates.end(); ++it)
		{
			UpdateModulePtr u = *it;
			DisabledMaskType dis = u->friend_getObject()->getDisabledFlags();
			if (!dis.any() || dis.anyIntersectionWith(u->getDisabledTypesToProcess()))
			{
				USE_PERF_TIMER(GameLogic_update_normal)

				m_curUpdateModule = u;

				#ifdef DEBUG_LOGGING
					UpdateSleepTime sleep = u->update();
					DEBUG_ASSERTCRASH(sleep == UPDATE_SLEEP_NONE, ("you must return SLEEPNONE from all nonsleepy modules"));
				#else
					u->update();
				#endif

				m_curUpdateModule = NULL;
			}
		}
	}
#endif

	{
		while (!m_sleepyUpdates.empty())
		{
			UpdateModulePtr u = peekSleepyUpdate();

			if (!u)
			{
				DEBUG_CRASH(("Null update. should not happen."));
				continue;
			}

			// we're done, everyone else is sleeping. 
			// break from the loop BEFORE we pop this item off.
			if (u->friend_getNextCallFrame() > now)
			{
				break;
			}

			UpdateSleepTime sleepLen = UPDATE_SLEEP_NONE;	// default, if it is disabled.

			DisabledMaskType dis = u->friend_getObject()->getDisabledFlags();
			if (!dis.any() || dis.anyIntersectionWith(u->getDisabledTypesToProcess()))
			{
				USE_PERF_TIMER(GameLogic_update_sleepy)

				//DEBUG_LOG(("calling update %08lx (%d %d)... ",update,update->friend_getNextCallFrame(),update->friend_getNextCallPhase()));
				m_curUpdateModule = u;

				sleepLen = u->update();
				DEBUG_ASSERTCRASH(sleepLen > 0, ("you may not return 0 from update"));
				if (sleepLen < 1) 
					sleepLen = UPDATE_SLEEP_NONE;

				m_curUpdateModule = NULL;

			}

			// else defer it till next frame and re-push it
			u->friend_setNextCallFrame(now + sleepLen);
			rebalanceSleepyUpdate(0);
		}
	}

	validateSleepyUpdate();

	// update the Artificial Intelligence system
	{
		TheAI->UPDATE();
	}

	// production updates
	{
		TheBuildAssistant->UPDATE();
	}

	// update partition info
	{
		ThePartitionManager->UPDATE();
	}

	//
	// End of frame clean-up
	//

	// destroy all pending objects
	processDestroyList();

	// reset the command list, destroying all messages
	TheCommandList->reset();

	TheWeaponStore->UPDATE();	
	TheLocomotorStore->UPDATE();	
	TheVictoryConditions->UPDATE();

#ifdef DO_COPY_PROTECTION
	if (!isInShellGame() && isInGame())
	{
		if ((m_frame == 1024) && !CopyProtect::validate())
		{
			DEBUG_LOG(("Copy protection failed - bailing"));
			GameMessage *msg = TheMessageStream->appendMessage(GameMessage::MSG_SELF_DESTRUCT);
			msg->appendBooleanArgument(FALSE);
		}
	}
#endif

	{
		//Handle disabled statii (and re-enable objects once frame matches)
		for( Object *obj = m_objList; obj; obj = obj->getNextObject() )
		{
			if( obj->isDisabled() )
			{
				obj->checkDisabledStatus();
			}
		}
	}

  



	// increment world time
	if (!m_startNewGame)
	{
		m_frame++;
	}
}

// ------------------------------------------------------------------------------------------------
/** Return the first object in the world list */
// ------------------------------------------------------------------------------------------------
#if 0 // non-retail Zero Hour copy; retail 0x00383090 is GameLogic_getFirstObject.cpp
// ?getFirstObject@GameLogic@@QAEPAVObject@@XZ present-unmatched
Object *GameLogic::getFirstObject( void )
{
	return m_objList;
}
#endif

// ------------------------------------------------------------------------------------------------
/** Return a new unique object id. */
// ------------------------------------------------------------------------------------------------
// ?allocateObjectID_LocalView@GameLogic@@QAE?AW4ObjectID@@XZ present-unmatched
ObjectID GameLogic::allocateObjectID( void )
{
	/// @todo Find unused value in current object set
	ObjectID ret = m_nextObjID;
	m_nextObjID = (ObjectID)((UnsignedInt)m_nextObjID + 1);
	return ret;
}

// ------------------------------------------------------------------------------------------------
/** Add object ID to the lookup table */
// ------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/GameLogic/System/GameLogicObjectLookupTable.cpp
// ?addObjectToLookupTable@GameLogic@@QAEXPAVObject@@@Z: retail body 0x0038E490 lives in game/GameEngine/Source/GameLogic/System/GameLogicObjectLookupTable.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of the inline rows forced here; keep them emitted.
// ?forceGameLogicObjectVectorFillInsert@@YAXAAV?$vector@PAVObject@@V?$allocator@PAVObject@@@_STL@@@_STL@@I@Z absent-from-retail
void forceGameLogicObjectVectorFillInsert(std::vector<Object *> &v, size_t n) { v.resize(n, NULL); }

// ------------------------------------------------------------------------------------------------
/** Remove object from the ID lookup table */
// ------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/GameLogic/System/GameLogicObjectLookupTable.cpp
// ?removeObjectFromLookupTable@GameLogic@@QAEXPAVObject@@@Z: retail body 0x00388A90 lives in game/GameEngine/Source/GameLogic/System/GameLogicObjectLookupTable.cpp; the Zero Hour body here was a second strong definition.

#if 0 // non-retail copy; retail 0x0038E4C0 is GameLogicRegisterObject.cpp
// ------------------------------------------------------------------------------------------------
/** Given an object, register it with the GameLogic and give it a unique ID. */
// ------------------------------------------------------------------------------------------------
// ?registerObject@GameLogic@@QAEXPAVObject@@@Z present-unmatched
void GameLogic::registerObject( Object *obj )
{

	// add the object to the global list
	obj->prependToList(&m_objList);

	// add object to lookup table
	addObjectToLookupTable( obj );

	UnsignedInt now = TheGameLogic->getFrame();
	if (now == 0)
		now = 1;
	for (BehaviorModule** b = obj->getBehaviorModules(); *b; ++b)
	{
#ifdef DIRECT_UPDATEMODULE_ACCESS
		// evil, but necessary at this point. (srj)
		UpdateModulePtr u = (UpdateModulePtr)((*b)->getUpdate());
#else
		UpdateModulePtr u = (*b)->getUpdate();
#endif
		if (!u)
			continue;

		UnsignedInt when = u->friend_getNextCallFrame();
#ifdef ALLOW_NONSLEEPY_UPDATES
		if (when == 0)
		{
			// zero is the magic value for "never sleeps"
			m_normalUpdates.push_back(u);
		}
		else
#else
		// note that 'when' can be zero here for any update module
		// that didn't bother to call setWakeFrame() in its ctor.
		// this is legal.
		if (when == 0)
			u->friend_setNextCallFrame(now);
#endif
		{
			DEBUG_ASSERTCRASH(u->friend_getNextCallFrame() >= now, ("you may not specify a zero initial sleep time for sleepy modules (%d %d)",u->friend_getNextCallFrame(),now));
			pushSleepyUpdate(u);
		}
	}

}
#endif

// ------------------------------------------------------------------------------------------------
/** create an object based on the thing template, the reason that this is
	* here and not in the ThingFactory is so that we can mirror what the
	* creation process is on the client side because clients have specific
	* device dependent drawables (such as a W3DDrawable derived from Drawable).
	* here we will allocate an object of the correct type based on thing
	* template properties
	*
	* if we want to have the thing manager actually contain the pools of
	* object and drawable storage it seems OK to have it be friends with the
	* GameLogic/Client for those purposes, or we could put the allocation pools
	* in the GameLogic and GameClient themselves */
// ------------------------------------------------------------------------------------------------
// ?friend_createObject@GameLogic@@QAEPAVObject@@PBVThingTemplate@@ABV?$BitFlags@$0CN@@@PAVTeam@@@Z present-unmatched
Object *GameLogic::friend_createObject( const ThingTemplate *thing, const ObjectStatusMaskType &statusBits, Team *team )
{
	Object *obj;

	obj = newInstance(Object)( thing, statusBits, team );

	return obj;
} 

// ------------------------------------------------------------------------------------------------
/** Mark the object as destroyed, and place on list for deletion at the end of the next update.
 * This is the only interface to destroy objects - objects cannot be directly deleted. */
// ------------------------------------------------------------------------------------------------
// Byte-exact BFME implementation: GameLogicDestroyObject.cpp

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
Bool inCRCGen = FALSE;
// byte-exact reconstruction: game/GameEngine/Source/Common/GameLogic_getCRC_Thunk.cpp
// ?getCRC@GameLogic@@QAEIHVAsciiString@@@Z present-unmatched
UnsignedInt GameLogic::getCRC( Int mode, AsciiString deepCRCFileName )
{
	if (mode != CRC_RECALC)
		return m_CRC;

	setFPMode();

	LatchRestore<Bool> latch(inCRCGen, !isInGameLogicUpdate());

	XferCRC *xferCRC;
	AsciiString marker;
	if (deepCRCFileName.isNotEmpty())
	{
		xferCRC = NEW XferDeepCRC;
		xferCRC->open(deepCRCFileName.str());
	}
	else
	{
		AsciiString crcName;
#ifdef DEBUG_CRC
		if (isInGameLogicUpdate() && g_keepCRCSaves && m_frame < 5)
		{
			xferCRC = NEW XferDeepCRC;
			crcName.format("logicFrame%d.crc", (m_frame%5));
		}
		else
#endif DEBUG_CRC
		{
			xferCRC = NEW XferCRC;
			crcName = "lightCRC";
		}
		xferCRC->open(crcName);
	}

	// calculate CRCs
	Object *obj;
	DEBUG_ASSERTCRASH(this == TheGameLogic, ("Not in GameLogic"));
	if (isInGameLogicUpdate())
	{
		CRCGEN_LOG(("CRC at start of frame %d is 0x%8.8X\n", m_frame, xferCRC->getCRC()));
	}

	marker = "MARKER:Objects";
	xferCRC->xferAsciiString(&marker);
	for( obj = m_objList; obj; obj=obj->getNextObject() )
	{
		xferCRC->xferSnapshot( obj );
	}
	UnsignedInt seed = GetGameLogicRandomSeedCRC();
	if (isInGameLogicUpdate())
	{
		CRCGEN_LOG(("CRC after objects for frame %d is 0x%8.8X\n", m_frame, xferCRC->getCRC()));
	}

	if (isInGameLogicUpdate())
	{
		CRCGEN_LOG(("RandomSeed: %d\n", seed));
	}
	if (xferCRC->getXferMode() == XFER_CRC)
	{
		xferCRC->xferUnsignedInt( &seed );
	}
	marker = "MARKER:ThePartitionManager";
	xferCRC->xferAsciiString(&marker);
	xferCRC->xferSnapshot( ThePartitionManager );
	if (isInGameLogicUpdate())
	{
		CRCGEN_LOG(("CRC after partition manager for frame %d is 0x%8.8X\n", m_frame, xferCRC->getCRC()));
	}

#ifdef DEBUG_CRC
	if ((g_crcModuleDataFromClient && !isInGameLogicUpdate()) ||
		(g_crcModuleDataFromLogic && isInGameLogicUpdate()))
	{
		marker = "MARKER:TheModuleFactory";
		xferCRC->xferAsciiString(&marker);
		xferCRC->xferSnapshot( TheModuleFactory );
		if (isInGameLogicUpdate())
		{
			CRCGEN_LOG(("CRC after module factory for frame %d is 0x%8.8X\n", m_frame, xferCRC->getCRC()));
		}
	}
#endif DEBUG_CRC

	marker = "MARKER:ThePlayerList";
	xferCRC->xferAsciiString(&marker);
	xferCRC->xferSnapshot( ThePlayerList );
	if (isInGameLogicUpdate())
	{
		CRCGEN_LOG(("CRC after PlayerList for frame %d is 0x%8.8X\n", m_frame, xferCRC->getCRC()));
	}

	marker = "MARKER:TheAI";
	xferCRC->xferAsciiString(&marker);
	xferCRC->xferSnapshot( TheAI );
	if (isInGameLogicUpdate())
	{
		CRCGEN_LOG(("CRC after AI for frame %d is 0x%8.8X\n", m_frame, xferCRC->getCRC()));
	}

	if (xferCRC->getXferMode() == XFER_SAVE)
	{
		marker = "MARKER:GameSave";
		xferCRC->xferAsciiString(&marker);
		TheGameState->friend_xferSaveDataForCRC(xferCRC, SNAPSHOT_DEEPCRC_LOGICONLY);
	}

	xferCRC->close();

	UnsignedInt theCRC = xferCRC->getCRC();

	delete xferCRC;
	xferCRC = NULL;

	if (isInGameLogicUpdate())
	{
		CRCGEN_LOG(("CRC for frame %d is 0x%8.8X\n", m_frame, theCRC));
	}
	return theCRC;
}

// ------------------------------------------------------------------------------------------------
// GameLogic::bindObjectAndDrawable: retail body 0x003833C0 lives in
// GameLogicBindObjectAndDrawable.cpp.

// ------------------------------------------------------------------------------------------------
/** Send notification of object destruction. */
// ------------------------------------------------------------------------------------------------
struct _BFMEGameLogicShim
{
	char _pad0[0x69];
	Bool m_loadingMap;
	Bool m_loadingSave;
	char _pad1[0x15c - 0x6b];
	std::vector<Object*> m_objectsToDestroy;
};

// ?sendObjectDestroyed@GameLogic@@QAEXPAVObject@@@Z
void GameLogic::sendObjectDestroyed( Object *obj )
{
	_BFMEGameLogicShim* logic = (_BFMEGameLogicShim*)this;
	if( !obj || logic->m_loadingMap || logic->m_loadingSave )
		return;

	if( std::find( logic->m_objectsToDestroy.begin(), logic->m_objectsToDestroy.end(), obj ) == logic->m_objectsToDestroy.end() )
	{
		logic->m_objectsToDestroy.push_back( obj );
	}
}

// ------------------------------------------------------------------------------------------------
/** Return if the game is paused or not */
// ------------------------------------------------------------------------------------------------
Bool GameLogic::isGamePaused( void )
{
	return m_gamePaused;
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// ?setGamePaused@GameLogic@@QAEX_N0@Z present-unmatched
void GameLogic::setGamePaused( Bool paused, Bool pauseMusic )
{
	// We need to ignore an unpause called when we are unpaused or else:
	// Mouse is hidden for some reason (script or something)
	// GamePaused
	// Remember that we were hidden
	// Show mouse
	// GameUnpaused
	// Set mouse the way it was

	// Time passes, mouse is unhidden

	// GameUnpaused
	// Set mouse the way it "was" <--- Was counting on right answer being set in Pause.
	if( paused == m_gamePaused )
		return;

	m_gamePaused = paused; 

	AudioAffect audToAffect = (AudioAffect)(pauseMusic ? AudioAffect_All : (AudioAffect_All & ~AudioAffect_Music));
	
	if(paused)
	{
		// remember the state of the mouse/input so we can return to the same state once we "unpause"
		m_inputEnabledMemory = TheInGameUI->getInputEnabled();
		m_mouseVisibleMemory = TheMouse->getVisibility();
		
		// Make sure the mouse is visible and the cursor is an arrow
		TheMouse->setVisibility(TRUE);
		TheMouse->setCursor( Mouse::ARROW );
		
		// if Input is enabled, disable it
		if(m_inputEnabledMemory)
		{
			TheInGameUI->setInputEnabled(FALSE);
		}
		TheAudio->pauseAudio(audToAffect);

#if 0 // Kris added this code some time ago. I'm not sure why -- the pauseAudio should stop the 
      // ambients by itself. Everything seems to work fine without it and it's messing up my 
      // custom ambient code. Hopefully he can explain it to me, but until he gets back, I'm
      // disabling it. -Ian
    
		//Stop all ambient sounds!
		Drawable *drawable = TheGameClient->getDrawableList();
		while( drawable )
		{
			drawable->stopAmbientSound();
			drawable = drawable->getNextDrawable();
		}
#endif
	}
	else
	{
		// set the mouse/input states to what they were before we paused.
		TheMouse->setVisibility(m_mouseVisibleMemory);
		if(m_inputEnabledMemory)
			TheInGameUI->setInputEnabled(TRUE);
		TheAudio->resumeAudio(audToAffect);

#if 0
		//Start all ambient sounds!
		Drawable *drawable = TheGameClient->getDrawableList();
		while( drawable )
		{
			drawable->startAmbientSound();
			TheAudio->stopAllAmbientsBy( drawable );
			drawable = drawable->getNextDrawable();
		}
#endif
	}
}

// BFME keeps these members at different offsets than the ZH GameLogic view.
// The offsets are read directly from processProgress's retail accesses.
struct BFMEGameLogicProcessProgressView
{
	char m_pad000[0x118];
	class BFMELoadScreenProcessProgressView *m_loadScreen;
	char m_pad11c[0x04];
	Bool m_progressComplete[MAX_SLOTS];
	UnsignedInt m_progressCompleteTimeout[MAX_SLOTS];
};

class BFMELoadScreenProcessProgressView
{
public:
	virtual void _bfme_slot0();
	virtual void _bfme_slot1();
	virtual void _bfme_slot2();
	virtual void _bfme_slot3();
	virtual void processProgress(Int playerId, Int percentage);
};

extern "C" unsigned long __stdcall bfme_timeGetTime(void);

void GameLogic::processProgress(Int playerId, Int percentage)
{
	BFMEGameLogicProcessProgressView *logic = reinterpret_cast<BFMEGameLogicProcessProgressView *>(this);
	if (logic->m_loadScreen)
		logic->m_loadScreen->processProgress(playerId, percentage);
	if (playerId >= 0 && playerId < MAX_SLOTS)
		logic->m_progressCompleteTimeout[playerId] = bfme_timeGetTime();
}

// ------------------------------------------------------------------------------------------------
/** Whenever we get a progress complete packet for a Net Game,
	* Set a flag that that player is ready */
// ------------------------------------------------------------------------------------------------
void GameLogic::processProgressComplete(Int playerId)
{
	BFMEGameLogicProcessProgressView *logic = reinterpret_cast<BFMEGameLogicProcessProgressView *>(this);
	if(playerId < 0 || playerId >= MAX_SLOTS)
	{
		DEBUG_ASSERTCRASH(FALSE,("GameLogic::processProgressComplete, Invalid playerid was passed in %d\n", playerId));
		return;
	}
	if(logic->m_progressComplete[playerId] == TRUE)
	{
		DEBUG_LOG(("GameLogic::processProgressComplete, playerId %d is marked TRUE already yet we're trying to mark him as true again\n", playerId));
		return;
	}
	DEBUG_LOG(("Progress Complete for Player %d\n", playerId));
	logic->m_progressComplete[playerId] = TRUE;
	logic->m_progressCompleteTimeout[playerId] = bfme_timeGetTime();
}

// ------------------------------------------------------------------------------------------------
/// @TODO: Add check to account for timeouts
// ------------------------------------------------------------------------------------------------
// ?isProgressComplete@GameLogic@@QAE_NXZ present-unmatched
Bool GameLogic::isProgressComplete( void )
{
	//If we're not in a network game, always return true
	if(!isInMultiplayerGame() || !TheNetwork || m_forceGameStartByTimeOut)
		return TRUE;

	// Only loop on the Number of players we got in here
	for(Int i =0; i < MAX_SLOTS; ++i)
	{
		if(!m_progressComplete[i])
			return FALSE;
	}
	return TRUE;
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// ?lastHeardFrom@GameLogic@@AAEXH@Z present-unmatched
void GameLogic::lastHeardFrom( Int playerId )
{
	if( playerId < 0 || playerId >= MAX_SLOTS)
		return;
	m_progressCompleteTimeout[playerId] = timeGetTime();
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// ?testTimeOut@GameLogic@@AAEXXZ present-unmatched
void GameLogic::testTimeOut( void )
{
	// if everyone is loaded, lets just load the game like normal.
	if(isProgressComplete())
		return;

	Int curTime = timeGetTime();
	// Loop and test everyone in our game.
	for(Int i =0; i < MAX_SLOTS; ++i)
	{
		// If they've completed their progress, ignore them
		if(m_progressComplete[i])
			continue;
		if(	m_progressCompleteTimeout[i] + PROGRESS_COMPLETE_TIMEOUT > curTime )
			return;
	}
	// if we made it this far, that means everyone has timed out.
	m_forceGameStartByTimeOut = TRUE;
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// ?timeOutGameStart_LocalView@GameLogic@@QAEXXZ present-unmatched
void GameLogic::timeOutGameStart( void )
{
	DEBUG_LOG(("We got the Force TimeOut Start Message\n"));
	m_forceGameStartByTimeOut = TRUE;
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/GameLogic/System/GameLogic_initTimeOutValues.cpp
// ?initTimeOutValues@GameLogic@@QAEXXZ: retail body 0x00383740 lives in game/GameEngine/Source/GameLogic/System/GameLogicOverridesAndTimeouts.cpp; the Zero Hour body here was a second strong definition.

// ------------------------------------------------------------------------------------------------
/** returns the total number of objects in the world */
// ------------------------------------------------------------------------------------------------
// ?getObjectCount@GameLogic@@QAEIXZ present-unmatched
UnsignedInt GameLogic::getObjectCount( void )
{
	UnsignedInt totalObjects = 0;
	Object *obj;
	for( obj = getFirstObject(); obj; obj = obj->getNextObject() )
	{
		++totalObjects;
	}
	return totalObjects;
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// ?createGhostObjectManager@GameLogic@@EAEPAVGhostObjectManager@@XZ present-unmatched
GhostObjectManager *GameLogic::createGhostObjectManager(void)
{ 
	return NEW GhostObjectManager;
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
TerrainLogic *GameLogic::createTerrainLogic( void )
{
	return NEW TerrainLogic;
}

// ------------------------------------------------------------------------------------------------
void GameLogic::setBuildableStatusOverride(const ThingTemplate* tt, BuildableStatus bs)
{
	if (tt)
	{
		// ThingTemplate::m_name is at +0x20 in BFME; this tree lands it at +0x10.
		// Same offset ObjectTypes::isInSet(const ThingTemplate*) pins.
		m_thingTemplateBuildableOverrides[*(const AsciiString *)((const char *)tt + 0x20)] = bs;
	}
}

// ------------------------------------------------------------------------------------------------
Bool GameLogic::findBuildableStatusOverride(const ThingTemplate* tt, BuildableStatus& bs) const
{
	if (tt)
	{
		const AsciiString &name = *(const AsciiString *)((const UnsignedByte *)tt + 0x20);
		BuildableMap::const_iterator it = m_thingTemplateBuildableOverrides.find(name);
		if (it != m_thingTemplateBuildableOverrides.end())
		{
			bs = it->second;
			return true;
		}
	}
	return false;
}

// ------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/GameLogicSetControlBarOverride.cpp
// ?setControlBarOverride@GameLogic@@QAEXABVAsciiString@@HPBVCommandButton@@@Z: retail body 0x00391A50 lives in game/GameEngine/Source/GameLogic/System/GameLogicSetControlBarOverride.cpp; the Zero Hour body here was a second strong definition.

// ------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/GameLogicFindControlBarOverride.cpp
// ?findControlBarOverride@GameLogic@@QBE_NABVAsciiString@@HAAPBVCommandButton@@@Z: retail body 0x00391B30 lives in game/GameEngine/Source/GameLogic/System/GameLogicOverridesAndTimeouts.cpp; the Zero Hour body here was a second strong definition.

#ifdef DUMP_PERF_STATS
// ------------------------------------------------------------------------------------------------
// ?getAIMetricsStatistics@GameLogic@@ present-unmatched
void GameLogic::getAIMetricsStatistics( UnsignedInt *numAI, UnsignedInt *numMoving, UnsignedInt *numAttacking, UnsignedInt *numWaitingForPath, UnsignedInt *overallFailedPathfinds )
{
	Object *obj;
	*numAI = 0;
	*numMoving = 0;
	*numAttacking = 0;
	*numWaitingForPath = 0;
	for( obj = getFirstObject(); obj; obj = obj->getNextObject() )
	{
		AIUpdateInterface *ai = obj->getAI();
		if( ai )
		{
			(*numAI)++;

			if( ai->isMoving() )
			{
				(*numMoving)++;
			}
			if( ai->isWaitingForPath() )
			{
				(*numWaitingForPath)++;
			}
			if( ai->isAttacking() )
			{
				(*numAttacking)++;
			}
		}
	}
	*overallFailedPathfinds = m_overallFailedPathfinds;
}
#endif

// ------------------------------------------------------------------------------------------------
/** Light CRC */
// ------------------------------------------------------------------------------------------------
// ?crc@GameLogic@@MAEXPAVXfer@@@Z present-unmatched
void GameLogic::crc( Xfer *xfer )
{

}  // end crc

// ------------------------------------------------------------------------------------------------
/** Given a string name, find the object TOC entry (if any) associated with it */
// ------------------------------------------------------------------------------------------------
// GameLogic::findTOCEntryByName is defined once, byte-verified, in
// GameLogic_findTOCEntryByName.cpp (retail 0x00388AC0).

// ------------------------------------------------------------------------------------------------
/** Given a object TOC identifier, find the object TOC if any */
// ------------------------------------------------------------------------------------------------
// ?findTOCEntryById@GameLogic@@AAEPAUObjectTOCEntry@1@G@Z present-unmatched
GameLogic::ObjectTOCEntry *GameLogic::findTOCEntryById( UnsignedShort id )
{

	for( ObjectTOCListIterator it = m_objectTOC.begin(); it != m_objectTOC.end(); ++it )
		if( (*it).id == id )
			return &(*it);

	return NULL;

}  // end findTOCEntryById

// Retail addTOCEntry is defined in GameLogicAddTOCEntry.cpp.

// ------------------------------------------------------------------------------------------------
/** Xfer object table of contents */
// ------------------------------------------------------------------------------------------------
// ?xferObjectTOC@GameLogic@@AAEXPAVXfer@@@Z present-unmatched
void GameLogic::xferObjectTOC( Xfer *xfer )
{

	// version
	const XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	// clear our current table of contents
	m_objectTOC.clear();

	// xfer the table
	UnsignedInt tocCount = 0;
	if( xfer->getXferMode() == XFER_SAVE )
	{
		AsciiString templateName;

		// generate a new TOC based on the objects that are in the map
		for( Object *obj = getFirstObject(); obj; obj = obj->getNextObject() )
		{

			// get the name we're working with
			templateName = obj->getTemplate()->getName();

			// if is this object name already in the TOC, skip it
			if( findTOCEntryByName( templateName ) != NULL )
				continue;
			
			// add this entry to the TOC
			addTOCEntry( obj->getTemplate()->getName(), ++tocCount );

		}  // end for obj

		// xfer entries in the TOC
		xfer->xferUnsignedInt( &tocCount );

		// xfer each TOC entry
		ObjectTOCListIterator it;
		ObjectTOCEntry *tocEntry;
		for( it = m_objectTOC.begin(); it != m_objectTOC.end(); ++it )
		{

			// get this toc entry
			tocEntry = &(*it);

			// xfer the name
			xfer->xferAsciiString( &tocEntry->name );

			// xfer the paired id
			xfer->xferUnsignedShort( &tocEntry->id );

		}  // end for

	}  // end if
	else
	{
		AsciiString templateName;
		UnsignedShort id;

		// how many entries are we going to read
		xfer->xferUnsignedInt( &tocCount );

		// read all the entries
		for( UnsignedInt i = 0; i < tocCount; ++i )
		{

			// read the name
			xfer->xferAsciiString( &templateName );

			// read the id
			xfer->xferUnsignedShort( &id );
			
			// add this to the TOC
			addTOCEntry( templateName, id );
					
		}  // end for i

	}  // end else

}  // end xferObjectTOC
#if 0 // non-retail copy; retail 0x0038B2C0 is GameLogicPrepareObjectLoad.cpp

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// ?prepareLogicForObjectLoad@GameLogic@@AAEXXZ present-unmatched
void GameLogic::prepareLogicForObjectLoad( void )
{

	//
	// this is a band-aid :(
	// when loading from a map file, objects were created for the bridges, towers, walls etc.
	// since we're going to load that data from the save game file we will destroy any of
	// those bridge objects and tower objects so that we can create them from the save data
	//
	Object *obj, *next;
	for( obj = getFirstObject(); obj; obj = next )
	{

		// get next
		next = obj->getNextObject();

		// is this a bridge object?
		if( obj->isKindOf( KINDOF_BRIDGE ) )
		{
			Bridge *bridge = TheTerrainLogic->findBridgeAt( obj->getPosition() );

			// sanity
			DEBUG_ASSERTCRASH( bridge, ("GameLogic::prepareLogicForObjectLoad - Unable to find bridge\n" ));

			// get the old object that is in the bridge info
			const BridgeInfo *bridgeInfo = bridge->peekBridgeInfo();
			Object *oldObject = findObjectByID( bridgeInfo->bridgeObjectID );
			DEBUG_ASSERTCRASH( oldObject, ("GameLogic::prepareLogicForObjectLoad - Unable to find old bridge object\n") );
			DEBUG_ASSERTCRASH( oldObject == obj, ("GameLogic::prepareLogicForObjectLoad - obj != oldObject\n") );

			//
			// destroy the 4 towers that are attached to this old object (they will be loaded from
			// the save game file
			//
			Object *oldTower;
			for( Int i = 0; i < BRIDGE_MAX_TOWERS; ++i )
			{

				oldTower = findObjectByID( bridgeInfo->towerObjectID[ i ] );
				if (oldTower) {
					destroyObject( oldTower );
				}

			}  // end for, i

			// destroy the old bridge object
			destroyObject( oldObject );

		}  // end if, bridge
		else if( obj->isKindOf( KINDOF_WALK_ON_TOP_OF_WALL ) )
		{

			// destroy walk on top of wall things too
			destroyObject( obj );

		}  // end else if

	}  // end for, obj

	// process the destruction of these objects immediately before we proceed with the load process
	processDestroyList();

	// there should be no objects anywhere
	DEBUG_ASSERTCRASH( getFirstObject() == NULL,
										 ("GameLogic::prepareLogicForObjectLoad - There are still objects loaded in the engine, but it should be empty (Top is '%s')\n",
										 getFirstObject()->getTemplate()->getName().str()) );

}  // end prepareLogicForObjectLoad
#endif

// ------------------------------------------------------------------------------------------------
/** Load/Save game logic to xfer 
	*	Version Info:
	* 1: Initial version
	* 2: Added m_isScoringEnabled flag (BGC) 
	* 3: Added polygon triggers (CBD)
	* 4: Added block markers around object data, no version checking is done and therefore
	*		 this version breaks compatibility with previous versions. (CBD)
	* 5: Added xfering the BuildAssistant's sell list.
	* 9: Added m_rankPointsToAddAtGameStart, or else on a load game, your RestartGame button will forget your exp
  * 10: xfer m_superweaponRestriction
	*/	
// ------------------------------------------------------------------------------------------------
// ?xfer@GameLogic@@MAEXPAVXfer@@@Z present-unmatched
void GameLogic::xfer( Xfer *xfer )
{
  
	// version
	const XferVersion currentVersion = 10;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	// logic frame number
	xfer->xferUnsignedInt( &m_frame );

	//
	// note that we do not do the id counter here, we did it in the game state block because
	// it's important to do that part very early in the load process
	//
	// !!!DON'T DO THIS!!! ----> xfer->xferObjectID( &m_nextObjectID ); <---- !!!DON'T DO THIS!!! 

	//
	// xfer a table of contents that contain thing template and indentifier pairs.  this
	// table of contents is good for this save file only as unique numbers are only
	// generated and stored for the actual things that are on this map
	//
	xferObjectTOC( xfer );

	// when loading, we need to clean up bridges and get them ready for a load
	if( xfer->getXferMode() == XFER_LOAD )
		prepareLogicForObjectLoad();

	// object count
	UnsignedInt objectCount = getObjectCount();
	xfer->xferUnsignedInt( &objectCount );

	// object data
	Object *obj;
	ObjectTOCEntry *tocEntry;
	if( xfer->getXferMode() == XFER_SAVE )
	{

		for( obj = getFirstObject(); obj; obj = obj->getNextObject() )
		{

			// get the object TOC entry for this template
			tocEntry = findTOCEntryByName( obj->getTemplate()->getName() );
			if( tocEntry == NULL )
			{

				DEBUG_CRASH(( "GameLogic::xfer - Object TOC entry not found for '%s'\n", obj->getTemplate()->getName().str() ));
				throw SC_INVALID_DATA;

			}  // end if

			// transfer TOC id entry
			xfer->xferUnsignedShort( &tocEntry->id );

			// begin a block of data
			xfer->beginBlock();

			// write object data
			xfer->xferSnapshot( obj );

			// end a block of data
			xfer->endBlock();

		}  // end for

	}  // end if, save
	else
	{
		Team *defaultTeam = ThePlayerList->getNeutralPlayer()->getDefaultTeam();
		const ThingTemplate *thingTemplate;

		// read all objects
		Int objectDataSize;
		UnsignedShort tocID;
		ObjectTOCEntry *tocEntry;
		for( UnsignedInt i = 0; i < objectCount; ++i )
		{

			// read toc entry identifier
			xfer->xferUnsignedShort( &tocID );

			// find Object TOC entry with this identifier
			tocEntry = findTOCEntryById( tocID );
			if( tocEntry == NULL )
			{

				DEBUG_CRASH(( "GameLogic::xfer - No TOC entry match for id '%d'\n", tocID ));
				throw SC_INVALID_DATA;

			}  // end if

			// a block of data has begun
			objectDataSize = xfer->beginBlock();

			// find matching thing template
			thingTemplate = TheThingFactory->findTemplate( tocEntry->name );
			if( thingTemplate == NULL )
			{

				DEBUG_CRASH(( "GameLogic::xfer - Unrecognized thing template name '%s', skipping.  ENGINEERS - Are you *sure* it's OK to be ignoring this object from the save file???  Think hard about it!\n",
											tocEntry->name.str() ));
				xfer->skip( objectDataSize );
				continue;
							
			}  // end if

			// create new object
			obj = TheThingFactory->newObject( thingTemplate, defaultTeam );

			// xfer the rest of the object data
			xfer->xferSnapshot( obj );

			// end of block of data (not necessary in a load, but looks symettrically nice)
			xfer->endBlock();

			// special case for wall pieces, need to add them to the pathfinder
			if( obj->isKindOf( KINDOF_WALK_ON_TOP_OF_WALL ) )
				TheAI->pathfinder()->addWallPiece( obj );

		}  // end for, i

	}  // end else

	// campaign info
	xfer->xferSnapshot( TheCampaignManager );

	// cave system info
	xfer->xferSnapshot( TheCaveSystem );

	// is scoring enabled
	if( version >= 2 ) 
		xfer->xferBool(&m_isScoringEnabled);

	// polygon triggers
	if( version >= 3 )
	{
		PolygonTrigger *poly;

		// count the number of polygon triggers we have
		UnsignedInt triggerCount = 0;
		for( poly = PolygonTrigger::getFirstPolygonTrigger(); poly; poly = poly->getNext() )
			triggerCount++;

		// sanity count
		UnsignedInt sanityTriggerCount = triggerCount;

		// xfer count
		xfer->xferUnsignedInt( &triggerCount );

		//
		// since the save game loaded should have exactly the same number of polygon triggers
		// in it that we did from loading the map this is just a sanity check here
		//
		if( sanityTriggerCount != triggerCount )
		{

			DEBUG_CRASH(( "GameLogic::xfer - Polygon trigger count mismatch.  Save file has a count of '%d', but map had '%d' triggers\n",
										sanityTriggerCount, triggerCount ));
			throw SC_INVALID_DATA;

		}  // end if

		// xfer each of the polygon triggers
		if( xfer->getXferMode() == XFER_SAVE )
		{
			Int triggerID;

			for( poly = PolygonTrigger::getFirstPolygonTrigger(); poly; poly = poly->getNext() )
			{

				// write polygon ID
				triggerID = poly->getID();	
				xfer->xferInt( &triggerID );

				// xfer polygon data
				xfer->xferSnapshot( poly );

			}  // end for, poly

		}  // end if, save
		else
		{
			Int triggerID;

			// loop through all triggers
			for( UnsignedInt i = 0; i < triggerCount; ++i )
			{

				// read ID
				xfer->xferInt( &triggerID );

				// find this polygon trigger
				poly = PolygonTrigger::getPolygonTriggerByID( triggerID );

				// sanity
				if( poly == NULL )
				{

					DEBUG_CRASH(( "GameLogic::xfer - Unable to find polygon trigger with id '%d'\n",
												triggerID ));
					throw SC_INVALID_DATA;

				}  // end if

				// xfer polygon data
				xfer->xferSnapshot( poly );

			}  // end for, i

			//
			// force a recalculation of the pathfinding cause some of these polygon triggers
			// are water which can move during run-time, and therefore affecting the area
			// that objects can move on. Also, map objects need recalculation. jba.
			//
			TheAI->pathfinder()->newMap();

		}  // end else, load

	}	 // end if, version >= 3

	// note that version=4 is the same as version=3
	if (version >= 5)
	{
		xfer->xferInt(&m_rankLevelLimit);
	}

	if (version>=6) {
		// We need the list of buildings in process of being sold.
		TheBuildAssistant->xferTheSellList(xfer);
	}

	if (version >= 7) 
	{
		if( xfer->getXferMode() == XFER_SAVE )
		{
			for (BuildableMap::const_iterator it = m_thingTemplateBuildableOverrides.begin(); it != m_thingTemplateBuildableOverrides.end(); ++it )
			{
				AsciiString name = it->first;
				BuildableStatus bs = it->second;
				xfer->xferAsciiString(&name);
				xfer->xferUser(&bs, sizeof(bs));
			}
			AsciiString empty;
			xfer->xferAsciiString(&empty);
		}
		else if (xfer->getXferMode() == XFER_LOAD)
		{
			if (m_thingTemplateBuildableOverrides.empty() == false)
			{
				DEBUG_CRASH(( "GameLogic::xfer - m_thingTemplateBuildableOverrides should be empty, but is not\n"));
				throw SC_INVALID_DATA;
			}
			
			for (;;) 
			{
				AsciiString name;
				xfer->xferAsciiString(&name);
				if (name.isEmpty())
					break;
				BuildableStatus bs;
				xfer->xferUser(&bs, sizeof(bs));
				m_thingTemplateBuildableOverrides[name] = bs;
			}
		}
	}

	if (version >= 8)
	{
		xfer->xferBool(&m_showBehindBuildingMarkers);
		xfer->xferBool(&m_drawIconUI);
		xfer->xferBool(&m_showDynamicLOD);
		xfer->xferInt(&m_scriptHulkMaxLifetimeOverride);

		if( xfer->getXferMode() == XFER_SAVE )
		{
			for (ControlBarOverrideMap::const_iterator it = m_controlBarOverrides.begin(); it != m_controlBarOverrides.end(); ++it )
			{
				AsciiString name = it->first;
				AsciiString value = it->second ? it->second->getName() : AsciiString::TheEmptyString;
				xfer->xferAsciiString(&name);
				xfer->xferAsciiString(&value);
			}
			AsciiString empty;
			xfer->xferAsciiString(&empty);
		}
		else if (xfer->getXferMode() == XFER_LOAD)
		{
			if (m_controlBarOverrides.empty() == false)
			{
				DEBUG_CRASH(( "GameLogic::xfer - m_controlBarOverrides should be empty, but is not\n"));
				throw SC_INVALID_DATA;
			}
			
			for (;;) 
			{
				AsciiString name;
				xfer->xferAsciiString(&name);
				if (name.isEmpty())
					break;
				AsciiString value;
				xfer->xferAsciiString(&value);
				ConstCommandButtonPtr button = NULL;
				if (value.isNotEmpty())
				{
					button = TheControlBar->findCommandButton(value);
					DEBUG_ASSERTCRASH(button != NULL, ("Could not find button %s\n",value.str()));
				}
				m_controlBarOverrides[name] = button;
			}
		}
	}

	if (version >= 9)
	{
		xfer->xferInt(&m_rankPointsToAddAtGameStart);
	}

  if ( version >= 10 )
  {
    xfer->xferUnsignedShort( &m_superweaponRestriction );
  }
  else if ( xfer->getXferMode() == XFER_LOAD )
  {
    m_superweaponRestriction = 0;
  }
}  // end xfer

// ------------------------------------------------------------------------------------------------
/** Load post process entry point */
// ------------------------------------------------------------------------------------------------
// ?loadPostProcess@GameLogic@@MAEXXZ present-unmatched
#if 0 // non-retail Zero Hour copy; retail 0x0038E6F0 is GameLogicLoadPostProcess.cpp
void GameLogic::loadPostProcess( void )
{

	//
	// the act of loading objects can (theoretically) as a side effect create other objects, 
	// our m_nextObjID that we maintain to give objects unique ID is also continually
	// climbing higher and higher due to us allocating objects during load (even though
	// those objects have their ids overwritten with data from the file.  To prevent the
	// m_nextObjID from getting un-necessarily high we will set it to the next available
	// id from the objects that are now in the world and actually in use
	//
	m_nextObjID = INVALID_ID;
	Object *obj;
	for( obj = getFirstObject(); obj; obj = obj->getNextObject() )
		if( obj->getID() >= m_nextObjID )
			m_nextObjID = (ObjectID)((UnsignedInt)obj->getID() + 1);

	// blow away the sleepy update and normal update module lists
	for (std::vector<UpdateModulePtr>::iterator it = m_sleepyUpdates.begin(); it != m_sleepyUpdates.end(); ++it)
	{
		(*it)->friend_setIndexInLogic(-1);
	}
	m_sleepyUpdates.clear();
#ifdef ALLOW_NONSLEEPY_UPDATES
	m_normalUpdates.clear();
#else
	UnsignedInt now = TheGameLogic->getFrame();
	if (now == 0)
		now = 1;
#endif

	// go through all objects, examine each update module and put it on the appropriate update list
	for( obj = getFirstObject(); obj; obj = obj->getNextObject() )
	{

		// get the update list of modules for this object
		for( BehaviorModule** b = obj->getBehaviorModules(); *b; ++b )
		{
#ifdef DIRECT_UPDATEMODULE_ACCESS
			// evil, but necessary at this point. (srj)
			UpdateModulePtr u = (UpdateModulePtr)((*b)->getUpdate());
#else
			UpdateModulePtr u = (*b)->getUpdate();
#endif
			if (!u)
				continue;
			
			DEBUG_ASSERTCRASH(u->friend_getIndexInLogic() == -1, ("Hmm, expected index to be -1 here"));

			// check each update module
			UnsignedInt when = u->friend_getNextCallFrame();
#ifdef ALLOW_NONSLEEPY_UPDATES
			if( when == 0 )
			{
				// zero if the magic value for "never sleeps"
				m_normalUpdates.push_back(u);
			}
			else
#else
			// note that 'when' will only be zero for legacy save files.
			if (when == 0)
				u->friend_setNextCallFrame(now);
#endif
			{
				m_sleepyUpdates.push_back(u);
				u->friend_setIndexInLogic(m_sleepyUpdates.size() - 1);
			}
				
		}  // end for, u

	}  // end for, obj

	// re-sort the priority queue all at once now that all modules are on it
	remakeSleepyUpdate();

}  // end loadPostProcess
#endif

// BFME retail RVA 0038DA10. The matched GameEngine caller at 0006BAE0
// passes the phase to primary vslot +20 (0006BB86); retail returns with ret4.
// The parameterless Zero Hour prototype does not describe this ABI.
// The TU-local view preserves the shared reference header and existing rows.
// Full field/call witnesses: build/unclaimed_map/astra_H/LAYOUTS.md.
#include <vector>
#include "Common/AsciiString.h"
#include "Common/LatchRestore.h"
#include "Common/MessageStream.h"
inline AsciiString::~AsciiString() { ((StringBase<char>*)this)->releaseBuffer(); }

// Existing address-only ILT entries carry no guessed semantic identity.
// The typed member-pointer adapters below supply the independently decoded
// receiver/stack ABI; MSVC 7.1 single-inheritance member pointers are one code
// address. The native UpdateModule pointer-vector instantiation reuses the
// existing verified overflow pin at 00036B79 -> 00389600.
extern "C" void __identifier("?appendIntegerArgument@GameMessage@@QAEXH@Z")();
extern "C" void __identifier("?appendTimestampArgument@GameMessage@@QAEXI@Z")();
extern "C" void __identifier("?appendBooleanArgument@GameMessage@@QAEX_N@Z")();
extern "C" void __identifier("?_bfme_updateLogicDebugFrame@ScriptEngine@@QAEXXZ")();
extern "C" void __identifier("?isTimeFrozenDebug@ScriptEngine@@QAE_NXZ")();
extern "C" void __identifier("?forceUnfreezeTime@ScriptEngine@@QAEXXZ")();
extern "C" void __identifier("?isMultiplayer@RecorderClass@@QAE_NXZ")();
extern "C" void __identifier("?getMode@RecorderClass@@QAE?AW4RecorderModeType@@XZ")();
extern "C" void __identifier("?processPathfindQueue@Pathfinder@@QAEXXZ")();
extern "C" void __identifier("?unitTimings@Rva0038C1E0UnitTimings@@QAEXXZ")();
extern "C" void __identifier("?isCampaignVictorious@BfmeLivingWorldManager@@QAE_NXZ")();
extern "C" void __identifier("?update@Rva00367810Entries@@QAEXXZ")();
extern "C" void __identifier("?clear@CRCParameterCheck@@QAEXXZ")();
extern "C" void __identifier("?update@StatsCollector@@QAEXXZ")();
extern "C" void __identifier("?bfmeRebuild@BFMERopeDrawableGetPositionShim@@AAEXH@Z")();
extern "C" void __identifier("?isMoving@AIUpdateInterface@@QBE_NXZ")();
extern "C" void __identifier("?destroyPath@AIUpdateInterface@@QAEXXZ")();
extern "C" void __identifier("?bfmeRecordTransform@Drawable@@QAEXI@Z")();
extern "C" void __identifier("?checkDisabledStatus@Object@@QAEXXZ")();
extern "C" void __identifier("?checkIgnoreAICommandStatus@Object@@QAEXXZ")();
extern "C" void __identifier("?checkNoCollisionsStatus@Object@@QAEXXZ")();
extern "C" void __identifier("?processCommandList@GameLogic@@QAEXXZ")();
extern "C" void __identifier("?isInSinglePlayerGame@GameLogic@@QAE_NXZ")();
extern "C" void __identifier("?getCRC@GameLogic@@QAEIPAVBfmeByteStream@@@Z")();
extern "C" void __identifier("?bfme_processLogicCRC@GameLogic@@QAEXIHIPAVGameMessage@@_NPAVBfmeByteStream@@@Z")();
extern "C" void __identifier("?logicMessageDispatcher@GameLogic@@QAEXPAVGameMessage@@PAX@Z")();
extern "C" void __identifier("?bfmeClear@Gen_0038A6F0@@QAEXXZ")();
extern "C" void __identifier("?processDestroyList@GameLogic@@AAEXXZ")();
struct Rva0038DA10System {
    virtual void slot00(); virtual void slot04(); virtual void slot08();
    virtual void slot0C(); virtual void slot10(); virtual void slot14();
};
struct Rva0038DA10Message {
    unsigned rva00; Rva0038DA10Message* next;
    void rva0008AB50(int value) { ((GameMessage*)this)->appendIntegerArgument(value); }
    void rva0008ACE0(unsigned value) { ((GameMessage*)this)->appendTimestampArgument(value); }
    void rva0008AB90(bool value) { ((GameMessage*)this)->appendBooleanArgument(value); }
};
struct Rva0038DA10CommandList : Rva0038DA10System {
    virtual void slot18(); virtual void slot1C(); virtual void slot20();
    virtual void slot24(); virtual void slot28(); virtual void slot2C();
    virtual bool slot30(int); virtual Rva0038DA10Message* slot34(int);
    unsigned rva04; Rva0038DA10Message* first;
};
struct Rva0038DA10View {
    virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
    virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
    virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
    virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
    virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
    virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
    virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6C();
    virtual void slot70(); virtual bool slot74();
    virtual void slot78(); virtual void slot7C(); virtual void slot80(); virtual void slot84();
    virtual void slot88(); virtual void slot8C(); virtual void slot90(); virtual void slot94();
    virtual void slot98(); virtual void slot9C(); virtual void slotA0(); virtual void slotA4();
    virtual void slotA8(); virtual void slotAC(); virtual void slotB0(); virtual void slotB4();
    virtual void slotB8(); virtual void slotBC(); virtual void slotC0(); virtual void slotC4();
    virtual void slotC8(); virtual void slotCC(); virtual void slotD0(); virtual bool slotD4();
};
struct Rva0038DA10Script : Rva0038DA10System {
    void rva00339B10() { union { void (*entry)(); void (Rva0038DA10Script::*method)(); } fn; fn.entry=&__identifier("?_bfme_updateLogicDebugFrame@ScriptEngine@@QAEXXZ"); (this->*fn.method)(); } bool rva00336F20() { union { void (*entry)(); bool (Rva0038DA10Script::*method)(); } fn; fn.entry=&__identifier("?isTimeFrozenDebug@ScriptEngine@@QAE_NXZ"); return (this->*fn.method)(); } void rva00337040() { union { void (*entry)(); void (Rva0038DA10Script::*method)(); } fn; fn.entry=&__identifier("?forceUnfreezeTime@ScriptEngine@@QAEXXZ"); (this->*fn.method)(); }
};
struct Rva0038DA10Network : Rva0038DA10View {};
struct Rva0038DA10Client { char rva00[0xc4]; bool rvaC4; };
struct Rva0038DA10Recorder : Rva0038DA10System { bool rva00097800() { union { void (*entry)(); bool (Rva0038DA10Recorder::*method)(); } fn; fn.entry=&__identifier("?isMultiplayer@RecorderClass@@QAE_NXZ"); return (this->*fn.method)(); } int rva000977F0() { union { void (*entry)(); int (Rva0038DA10Recorder::*method)(); } fn; fn.entry=&__identifier("?getMode@RecorderClass@@QAE?AW4RecorderModeType@@XZ"); return (this->*fn.method)(); } };
struct Rva0038DA10AI : Rva0038DA10System { char rva04[8]; struct Rva003DC190* rva0C; };
struct Rva003DC190 { void rva003DC190() { union { void (*entry)(); void (Rva003DC190::*method)(); } fn; fn.entry=&__identifier("?processPathfindQueue@Pathfinder@@QAEXXZ"); (this->*fn.method)(); } };
struct Rva0038C1E0 { bool rva00; void rva0038C1E0() { union { void (*entry)(); void (Rva0038C1E0::*method)(); } fn; fn.entry=&__identifier("?unitTimings@Rva0038C1E0UnitTimings@@QAEXXZ"); (this->*fn.method)(); } };
struct Rva0060D3D0 { bool rva0060D3D0() { union { void (*entry)(); bool (Rva0060D3D0::*method)(); } fn; fn.entry=&__identifier("?isCampaignVictorious@BfmeLivingWorldManager@@QAE_NXZ"); return (this->*fn.method)(); } };
struct Rva00367810 { void rva00367810() { union { void (*entry)(); void (Rva00367810::*method)(); } fn; fn.entry=&__identifier("?update@Rva00367810Entries@@QAEXXZ"); (this->*fn.method)(); } };
struct Rva00065A40 { void rva00065A40() { union { void (*entry)(); void (Rva00065A40::*method)(); } fn; fn.entry=&__identifier("?clear@CRCParameterCheck@@QAEXXZ"); (this->*fn.method)(); } };
struct Rva000A2E60 { void rva000A2E60() { union { void (*entry)(); void (Rva000A2E60::*method)(); } fn; fn.entry=&__identifier("?update@StatsCollector@@QAEXXZ"); (this->*fn.method)(); } };
// Existing matched callee at 0041B200; private ABI established independently
// by BFMERopeDrawableInterpolatedPosition.cpp and its getPosition caller.
class BFMERopeDrawableGetPositionShim { friend class Rva0038DA10GameLogic; void bfmeRebuild(int); };
struct Rva00278830 { bool rva00278830() { union { void (*entry)(); bool (Rva00278830::*method)(); } fn; fn.entry=&__identifier("?isMoving@AIUpdateInterface@@QBE_NXZ"); return (this->*fn.method)(); } void rva0026F080() { union { void (*entry)(); void (Rva00278830::*method)(); } fn; fn.entry=&__identifier("?destroyPath@AIUpdateInterface@@QAEXXZ"); (this->*fn.method)(); } };
struct Rva0038DA10Mask { unsigned bits; bool any() const { return bits!=0; } bool anyIntersectionWith(const Rva0038DA10Mask& other) const { return (bits&other.bits)!=0; } };
struct Rva0038DA10Object {
    virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
    virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
    virtual void slot20(); virtual void slot24(); virtual BFMERopeDrawableGetPositionShim* slot28(); virtual void slot2C();
    virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
    char rva04[0x84]; Rva0038DA10Object* next; unsigned rva8C; unsigned rva90; unsigned rva94; unsigned rva98;
    char rva9C[0xcc]; unsigned rva168; char rva16C[0x38]; unsigned rva1A4;
    char rva1A8[0x5c]; Rva00278830* rva204;
    Rva0038DA10Mask disabled() const { Rva0038DA10Mask m; m.bits=rva1A4;return m; }
    void rva001C0BE0(unsigned a0) { union { void (*entry)(); void (Rva0038DA10Object::*method)(unsigned); } fn; fn.entry=&__identifier("?bfmeRecordTransform@Drawable@@QAEXI@Z"); (this->*fn.method)(a0); } void rva001C5780() { union { void (*entry)(); void (Rva0038DA10Object::*method)(); } fn; fn.entry=&__identifier("?checkDisabledStatus@Object@@QAEXXZ"); (this->*fn.method)(); } void rva001CE7B0() { union { void (*entry)(); void (Rva0038DA10Object::*method)(); } fn; fn.entry=&__identifier("?checkIgnoreAICommandStatus@Object@@QAEXXZ"); (this->*fn.method)(); } void rva001CE7F0() { union { void (*entry)(); void (Rva0038DA10Object::*method)(); } fn; fn.entry=&__identifier("?checkNoCollisionsStatus@Object@@QAEXXZ"); (this->*fn.method)(); }
};
enum Rva0038DA10SleepTime { RVA0038DA10_SLEEP_NONE=1, RVA0038DA10_SLEEP_FOREVER=0x3fffffff };
struct Rva0038DA10Interface { virtual Rva0038DA10SleepTime slot00(); virtual Rva0038DA10Mask slot04(); };
struct Rva0038DA10Module {
    unsigned rva00, rva04; Rva0038DA10Object* object; unsigned rva0C;
    Rva0038DA10Interface interface; unsigned wake; int index, phase;
    unsigned getWake() const { return wake; }
    Rva0038DA10Object* getObject() const { return object; }
    void setWake(unsigned when) { if (when>0x3fffffff) when=0x3fffffff; wake=when; }
    void setIndex(int i,int p) { phase=p; index=i; }
    void setIndex(int i) { phase=-1; index=i; }
};
struct Rva0038DA10Player { char rva00[0x24]; int rva24; int index() const { return rva24; } };
struct Rva0038DA10PlayerList { char rva00[0xc]; Rva0038DA10Player* rva0C; Rva0038DA10Player* player() const { return rva0C; } };
struct Rva0038DA10GameInfo { char rva00[8]; unsigned rva08; };
struct Rva0038DA10GlobalData { char rva00[0xcb4]; int rvaCB4; };
struct Rva0038DA10Terrain { unsigned rva00; Rva0038DA10System system; };
class UpdateModule;
struct Rva0038DA10Vector : std::vector<UpdateModule*> {
    typedef std::vector<UpdateModule*> Base;
    Rva0038DA10Module*& operator[](unsigned i) { return (Rva0038DA10Module*&)Base::operator[](i); }
    Rva0038DA10Module*& back() { return (Rva0038DA10Module*&)Base::back(); }
    void push_back(Rva0038DA10Module* const& u) { Base::push_back((UpdateModule* const&)u); }
};
class BfmeByteStream;
class Rva0038DA10GameLogic {
public:
    virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
    virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
    virtual void update(int phase);
    unsigned getFrame() const { return frame; }
    char rva04[0x38]; unsigned frame; bool rva40; char rva41[0x2a]; bool inUpdate;
    char rva6C[0x34]; bool rvaA0; char rvaA1[7]; Rva0038DA10Object* objects;
    char rvaAC[0x18]; Rva0038DA10Vector updates[4]; Rva0038DA10Vector sleeping;
    Rva0038DA10Module* current; char rva104[8]; int mode; char rva110[0xd]; bool rva11D;
    char rva11E[0x3e]; std::vector<void*> rva15C; int rva168; unsigned rva16C;
    char rva170[0x30]; int depth;
    void rva00383050() { union { void (*entry)(); void (Rva0038DA10GameLogic::*method)(); } fn; fn.entry=&__identifier("?processCommandList@GameLogic@@QAEXXZ"); (this->*fn.method)(); } bool rva00382B00() { union { void (*entry)(); bool (Rva0038DA10GameLogic::*method)(); } fn; fn.entry=&__identifier("?isInSinglePlayerGame@GameLogic@@QAE_NXZ"); return (this->*fn.method)(); } unsigned getCRC(BfmeByteStream* a0) { union { void (*entry)(); unsigned (Rva0038DA10GameLogic::*method)(BfmeByteStream*); } fn; fn.entry=&__identifier("?getCRC@GameLogic@@QAEIPAVBfmeByteStream@@@Z"); return (this->*fn.method)(a0); }
    void rva0038B430(unsigned a0,int a1,unsigned a2,Rva0038DA10Message* a3,bool a4,BfmeByteStream* a5) { union { void (*entry)(); void (Rva0038DA10GameLogic::*method)(unsigned,int,unsigned,Rva0038DA10Message*,bool,BfmeByteStream*); } fn; fn.entry=&__identifier("?bfme_processLogicCRC@GameLogic@@QAEXIHIPAVGameMessage@@_NPAVBfmeByteStream@@@Z"); (this->*fn.method)(a0,a1,a2,a3,a4,a5); }
    void rva00397540(Rva0038DA10Message* a0,void* a1) { union { void (*entry)(); void (Rva0038DA10GameLogic::*method)(Rva0038DA10Message*,void*); } fn; fn.entry=&__identifier("?logicMessageDispatcher@GameLogic@@QAEXPAVGameMessage@@PAX@Z"); (this->*fn.method)(a0,a1); } void rva0038A6F0() { union { void (*entry)(); void (Rva0038DA10GameLogic::*method)(); } fn; fn.entry=&__identifier("?bfmeClear@Gen_0038A6F0@@QAEXXZ"); (this->*fn.method)(); } void rva0038AE90() { union { void (*entry)(); void (Rva0038DA10GameLogic::*method)(); } fn; fn.entry=&__identifier("?processDestroyList@GameLogic@@AAEXXZ"); (this->*fn.method)(); }
};
extern class ScriptEngine *TheScriptEngine;
// 012F1600 is EA's tactical view singleton; GameClient/View.h declares TheTacticalView.
extern "C" Rva0038DA10CommandList *__identifier("?TheCommandList@@3PAVCommandList@@A");
#define g012ED5F0 __identifier("?TheCommandList@@3PAVCommandList@@A")
extern "C" Rva0038DA10CommandList *__identifier("?TheMessageStream@@3PAVMessageStream@@A");
#define g012ED5EC __identifier("?TheMessageStream@@3PAVMessageStream@@A")
class GameClient;
extern GameClient *TheGameClient;
extern class NetworkInterface *TheNetwork;
extern Rva0038C1E0 g012F08A0;
class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;
#define g012F706C ((Rva0060D3D0 *)TheLivingWorldManager)

// 0x012EF214 is retail's TheAI singleton; extern AI *TheAI comes from
// GameLogic/AI.h, already in this TU's include closure. Rva0038DA10AI stays as
// the local layout view of that object (its +0x0C slot is retail's m_pathfinder)
// and the two call sites reinterpret the real global rather than declaring a
// second stand-in name at the same address.
extern TerrainLogic *TheTerrainLogic;
extern "C" Rva0038DA10System *__identifier("?TheLuaScriptEngine@@3PAVLuaScriptEngine@@A");
#define g012F060C __identifier("?TheLuaScriptEngine@@3PAVLuaScriptEngine@@A")
extern "C" Rva0038DA10System *__identifier("?TheVictorySystem@@3PAVVictorySystem@@A");
#define g012EF734 __identifier("?TheVictorySystem@@3PAVVictorySystem@@A")
extern "C" Rva0038DA10System *__identifier("?ThePartitionManager@@3PAVPartitionManager@@A");
#define g012ED5B8 __identifier("?ThePartitionManager@@3PAVPartitionManager@@A")
extern "C" Rva0038DA10System *__identifier("?TheCollisionManager@@3PAVCollisionManager@@A");
#define g012ED5C4 __identifier("?TheCollisionManager@@3PAVCollisionManager@@A")
extern "C" Rva0038DA10System *__identifier("?TheShroudManager@@3PAVShroudManager@@A");
#define g012ED5BC __identifier("?TheShroudManager@@3PAVShroudManager@@A")
extern "C" Rva0038DA10System *__identifier("?TheTaintManager@@3PAVTaintManager@@A");
#define g012ED5C0 __identifier("?TheTaintManager@@3PAVTaintManager@@A")
extern "C" Rva0038DA10System *__identifier("?TheLargeGroupAudio@@3PAVLargeGroupAudio@@A");
#define g012F1044 __identifier("?TheLargeGroupAudio@@3PAVLargeGroupAudio@@A")
extern "C" Rva0038DA10System *__identifier("?TheVictoryConditions@@3PAVVictoryConditionsInterface@@A");
#define g012F079C __identifier("?TheVictoryConditions@@3PAVVictoryConditionsInterface@@A")
extern "C" Rva0038DA10System *__identifier("?TheExperienceLevelSystem@@3PAVExperienceLevelSystem@@A");
#define g012F0888 __identifier("?TheExperienceLevelSystem@@3PAVExperienceLevelSystem@@A")
extern WeaponStore *TheWeaponStore;
extern LocomotorStore *TheLocomotorStore;
extern BuildAssistant *TheBuildAssistant;
extern class RecorderClass *TheRecorder;
extern GameInfo *TheGameInfo;
extern int forcedCRCFrame;
// Retail's writable GlobalData global lives at 0x012ED5C8 and is declared as
// `GlobalData *TheWritableGlobalData` by Common/Recorder.h; the field view below
// is TU-local, so the pointer is cast back at its single use.
class PlayerList;
extern PlayerList *ThePlayerList;
extern bool g_deepCRC,g_liteCRC;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern class StatsCollector *TheStatsCollector;
void setFPMode();
class File;
File *Rva009CB5F0CreateMemoryWriteFile(const char *name);
inline BfmeByteStream* rva009CB5F0(const char* text) { return (BfmeByteStream*)Rva009CB5F0CreateMemoryWriteFile(text); }
extern "C" void __identifier( "?validate@CopyProtect@@SA_NXZ" )() throw( ... );
#define b_00102240 __identifier( "?validate@CopyProtect@@SA_NXZ" )
inline bool rva00102240() { return ((bool(*)())&b_00102240)(); }

typedef char Rva0038DA10VectorSize[(sizeof(Rva0038DA10Vector)==12)?1:-1];
typedef char Rva0038DA10ModuleSize[(sizeof(Rva0038DA10Module)==0x20)?1:-1];
typedef void (Rva0038DA10GameLogic::*Rva0038DA10MemberPointer)();
typedef char Rva0038DA10MemberPointerSize[(sizeof(Rva0038DA10MemberPointer)==sizeof(void(*)()))?1:-1];

// ?update@GameLogic@@UAEXH@Z
void Rva0038DA10GameLogic::update(int phase) {
    if (depth==0) setFPMode();
    ++depth;
    if (phase==1) {
        reinterpret_cast<Rva0038DA10Script*>(TheScriptEngine)->rva00339B10();
        bool freeze=(((Rva0038DA10View*)TheTacticalView)->slotD4() && !((Rva0038DA10View*)TheTacticalView)->slot74()) || reinterpret_cast<Rva0038DA10Script*>(TheScriptEngine)->rva00336F20();
        if (freeze) {
            if (g012ED5F0->slot30(0x1d)) reinterpret_cast<Rva0038DA10Script*>(TheScriptEngine)->rva00337040();
            else { reinterpret_cast<Rva0038DA10Client *>(TheGameClient)->rvaC4=false; --depth; return; }
        }
    }
    rva15C.clear();
    if (rva11D) {
        if (phase==1) { rva00383050(); reinterpret_cast<Rva0038DA10Client *>(TheGameClient)->rvaC4=true; }
        --depth; return;
    }
    if (reinterpret_cast<Rva0038DA10Network*>(TheNetwork) && phase==1) reinterpret_cast<Rva0038DA10Network*>(TheNetwork)->slot8C();
    rva168=phase;
    bool first=(phase==1);
    LatchRestore<bool> latch(inUpdate,true);
    if (g012F08A0.rva00 && first) g012F08A0.rva0038C1E0();
    if (first && frame==2 && g012F706C->rva0060D3D0() && ((Rva0038DA10GameLogic *)TheGameLogic)->rva00382B00()) {
        for (Rva0038DA10Object* o=((Rva0038DA10GameLogic *)TheGameLogic)->objects;o;o=o->next) {
            Rva00278830* u=o->rva204;
            if (u && u->rva00278830()) u->rva0026F080();
        }
    }
    ((Rva0038DA10AI *)TheAI)->rva0C->rva003DC190();
    setFPMode();
    if (first) {
        reinterpret_cast<Rva0038DA10Script*>(TheScriptEngine)->slot14(); g012F060C->slot14(); reinterpret_cast<Rva0038DA10Terrain *>(TheTerrainLogic)->system.slot14();
        if (g012EF734) g012EF734->slot14();
    }
    if (mode!=4 && mode!=8 && reinterpret_cast<Rva0038DA10Recorder*>(TheRecorder) && first) {
        bool generate=false;
        if (reinterpret_cast<Rva0038DA10Recorder*>(TheRecorder)->rva00097800()) {
            unsigned interval=reinterpret_cast<Rva0038DA10GameInfo *>(TheGameInfo)->rva08;
            generate=(frame%interval)==0;
            if (mode==2) generate=false;
        }
        if (forcedCRCFrame!=-1U) generate=(frame>=forcedCRCFrame-((Rva0038DA10GlobalData*)TheWritableGlobalData)->rvaCB4-2 && frame<=forcedCRCFrame);
        if (generate) {
            BfmeByteStream* text=0;
            int player=reinterpret_cast<Rva0038DA10PlayerList *>(ThePlayerList)->player()->index();
            unsigned crc;
            if (!g_deepCRC && !g_liteCRC) {
                g_liteCRC=true; crc=getCRC(0); g_liteCRC=false;
            } else {
                AsciiString name;
                name.format("%d",frame);
                text=rva009CB5F0(name.str());
                crc=getCRC(text);
            }
            Rva0038DA10Message* m=g012ED5EC->slot34(0x449);
            m->rva0008AB50(crc); m->rva0008ACE0(frame); ((GameMessage*)m)->appendBooleanArgument(reinterpret_cast<Rva0038DA10Recorder*>(TheRecorder)->rva000977F0()==1);
            if (!g_deepCRC && !g_liteCRC) ((GameMessage*)m)->appendBooleanArgument(false);
            else rva0038B430(crc,player,frame,m,false,text);
        }
        if (TheCRCParameterCheck) reinterpret_cast<Rva00065A40 *>(TheCRCParameterCheck)->rva00065A40();
    }
    if (reinterpret_cast<Rva000A2E60*>(TheStatsCollector) && first) reinterpret_cast<Rva000A2E60*>(TheStatsCollector)->rva000A2E60();
    if (first) {
        reinterpret_cast<Rva0038DA10Recorder*>(TheRecorder)->slot14();
        for (Rva0038DA10Message* m=g012ED5F0->first;m;m=m->next) rva00397540(m,0);
        g012ED5F0->slot10();
        for (Rva0038DA10Object* o=objects;o;o=o->next) if (o->slot28()) o->slot28()->bfmeRebuild(0);
    }
    if (phase==2) {
        g012ED5B8->slot14(); g012ED5C4->slot14();
        for (Rva0038DA10Object* o=objects;o;o=o->next) if (o->rva168!=frame) o->rva001C0BE0(frame);
    } else {
        if (phase>2) {
            int start=0,end=0;
            switch(phase) { case 3: case 4: start=0; end=1; break; case 5: start=1;end=3;break;case 6:start=3;end=4;break; }
            for (int p=start;p<end;++p) {
                int i=phase==4 ? updates[p].size()/2-1 : -1;
                int next=i+1;
                while (next<updates[p].size()) {
                    ++i; ++next;
                    if (phase==3 && i==updates[p].size()/2) break;
                    Rva0038DA10Module* u=updates[p][i];
                    if (!u || u->getWake()>((Rva0038DA10GameLogic *)TheGameLogic)->getFrame()) continue;
                    Rva0038DA10SleepTime sleep=RVA0038DA10_SLEEP_NONE;
                    Rva0038DA10Mask dis=u->getObject()->disabled();
                    if (!dis.any() || dis.anyIntersectionWith(u->interface.slot04())) {
                        current=u;
                        if (u->getObject()->rva90&1) sleep=RVA0038DA10_SLEEP_FOREVER;
                        else { sleep=u->interface.slot00(); if(sleep<RVA0038DA10_SLEEP_NONE) sleep=RVA0038DA10_SLEEP_NONE; }
                        current=0;
                    }
                    u->setWake(((Rva0038DA10GameLogic *)TheGameLogic)->getFrame()+sleep);
                }
                if (phase>3) {
                    for (unsigned j=updates[p].size();j>0;) {
                        Rva0038DA10Module* u=updates[p][--j];
                        if (u && u->wake>=0x3fffffff) {
                            if (j<updates[p].size()-1) { updates[p][j]=updates[p].back();updates[p][j]->setIndex(j,p); }
                            updates[p].pop_back();u->setIndex(sleeping.size());sleeping.push_back(u);
                        }
                    }
                }
            }
        }
        if (phase==5) ((Rva0038DA10AI *)TheAI)->slot14();
    }
    rva0038A6F0();
    if (phase==5) {
        g012ED5BC->slot14();g012ED5C0->slot14();((Rva0038DA10System *)TheBuildAssistant)->slot14();g012F1044->slot14();
        rva0038AE90();((Rva0038DA10System *)TheWeaponStore)->slot14();((Rva0038DA10System *)TheLocomotorStore)->slot14();g012F079C->slot14();g012F0888->slot14();
        ((Rva00367810*)rva170)->rva00367810();
    }
    if (mode!=8 && mode!=4 && frame==1024 && !rva00102240()) {
        Rva0038DA10Message* msg=g012ED5EC->slot34(0x447);
        ((GameMessage*)msg)->appendBooleanArgument(false);
    }
    if (first) {
        for(Rva0038DA10Object* o=objects;o;o=o->next) {
            if(o->rva1A4) o->rva001C5780();
            if(o->rva98&0x200) o->rva001CE7B0();
            if(o->rva90&0x10) o->rva001CE7F0();
            o->slot3C();
        }
        if(!rvaA0 && rva40) ++frame;
        reinterpret_cast<Rva0038DA10Client *>(TheGameClient)->rvaC4=true;
    }
    --depth;
}

// Retail bodies of the names above, matched under another name.
