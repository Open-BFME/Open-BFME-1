// cl: /DNDEBUG /MD /EHsc /DWIN32 /D_WINDOWS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Source/GameLogic/Object /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ?isLocationLegalToBuild@BuildAssistant@@UAE?AW4LegalBuildCode@@PBVCoord3D@@PBVThingTemplate@@MIPAVObject@@PAVPlayer@@@Z: game/GameEngine/Source/Common/System/BuildAssistant.cpp
//
// BuildAssistant::isLocationLegalToBuild, retail 0x000FFE30 (974 bytes, ret 18h).
// Slot 10 of BuildAssistant's table 0x010860D8 (ILT 0x00001267), called with this
// name and signature by the matched buildTiledLocations (0x000FC010). The body is
// Zero Hour's with these BFME differences, all read from retail:
//   - isLocationClearOfObjects (slot 11) returns a flag and takes the one option
//     being tested, not the whole option word;
//   - a NEED_BASE_FOUNDATION template must also pass slot 12, else the result is
//     7. Neither slot 12 nor result 7 has a Zero Hour name;
//   - the shroud option only repeats the builder's player lookup;
//   - the clear-path test has no KINDOF_IMMOBILE exclusion and uses the quick
//     pathfind only when asked;
//   - getLayerForDestination takes a leading object, passed as null.
// Kind names are entries 84, 85 and 104 of the retail name table 0x012AA068. The
// LegalBuildCode names are Zero Hour's for the test that returns each value.

#include "../../../Include/Common/ScalarTypes.h"

typedef unsigned int ObjectID;

#include "../../../../Libraries/Source/WWVegas/WWMath/coord3d.h"
extern "C" void __identifier("?isQuickPathAvailable@AIUpdateInterface@@QBE_NPBUCoord3D@@@Z")() throw(...);
inline Coord3D::Coord3D() {}
inline Coord3D::~Coord3D() {}
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"
#include "../../../Include/Common/Enums/KindOfType.h"

struct Region3D
{
	Coord3D lo;
	Coord3D hi;

	Bool isInRegionNoZ( const Coord3D *query ) const
	{
		return (lo.x < query->x) && (query->x < hi.x)
			&& (lo.y < query->y) && (query->y < hi.y);
	}
};

template <Int NUMBITS>
class BitFlags
{
public:
	enum BogusInitType
	{
		kInit = 0
	};

	BitFlags( BogusInitType, Int idx );

private:
	UnsignedInt m_bits[(NUMBITS + 31) / 32];
};

typedef BitFlags<192> KindOfMaskType;

extern const KindOfMaskType KINDOFMASK_NONE;

class GeometryInfo
{
public:
	GeometryInfo( const GeometryInfo &that );
	virtual ~GeometryInfo();

	Real getMajorRadius() const { return m_majorRadius; }
	void expandFootprint( Real radius );
	Bool bfmeIntersects( const Coord3D &thisPos, Real thisAngle, const GeometryInfo &that,
		const Coord3D &thatPos, Real thatAngle ) const;

private:
	unsigned char m_unmodelled04[0x10 - 0x04];
	Real m_majorRadius;
	unsigned char m_unmodelled14[0x5c - 0x14];
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *m_vptr;
	Overridable *m_nextOverride;
};

enum KindOfWordMask
{
	KINDOF_CANNOT_BUILD_NEAR_SUPPLIES_MASK = 0x00100000,	// word 2, kind 84
	KINDOF_NEED_BASE_FOUNDATION_MASK = 0x00000100			// word 3, kind 104
};

class ThingTemplate : public Overridable
{
public:
	UnsignedInt getKindOfWord( Int word ) const { return m_kindof[word]; }

	const GeometryInfo &getTemplateGeometryInfo() const
	{
		return *reinterpret_cast<const GeometryInfo *>( m_geometryInfo );
	}

private:
	unsigned char m_unmodelled08[0x60 - 0x08];
	unsigned char m_geometryInfo[sizeof( GeometryInfo )];
	unsigned char m_unmodelledBC[0xc8 - 0x60 - sizeof( GeometryInfo )];
	UnsignedInt m_kindof[6];
};

class Player;

class AIUpdateInterface
{
public:
	Bool isPathAvailable( const Coord3D *destination ) const;
	__forceinline Bool isQuickPathAvailable(const Coord3D * a0) const { union { void (*raw)(); Bool (AIUpdateInterface::*call)(const Coord3D *) const; } u; u.raw = __identifier("?isQuickPathAvailable@AIUpdateInterface@@QBE_NPBUCoord3D@@@Z"); return (this->*u.call)(a0); }
};

#define BFME_HAVE_OBJECTID
#define OBJECT_TU_MEMBERS Player *getControllingPlayer() const; \
	AIUpdateInterface *getAIUpdateInterface() const { return (AIUpdateInterface *)m_ai; } \
	const GeometryInfo &getGeometryInfo() const { return *reinterpret_cast<const GeometryInfo *>( m_geometryInfo ); } \
	const Coord3D *getPosition() const { return (const Coord3D *)&m_cachedPos; } \
	Real getOrientation() const { return m_cachedAngle; }
#include "object.h"

class Object;
class PartitionFilter
{
public:
	PartitionFilter() : m_next( 0 ) { }
	virtual ~PartitionFilter() { }
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

private:
	PartitionFilter *m_next;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	PartitionFilterAcceptByKindOf( const KindOfMaskType &mustBeSet,
		const KindOfMaskType &mustBeClear );
	virtual ~PartitionFilterAcceptByKindOf() { }
	virtual bool Allow(const Object &) const;

private:
	KindOfMaskType m_mustBeSet;
	KindOfMaskType m_mustBeClear;
};

#include "../../../Include/Common/Enums/DistanceCalculationType.h"

class PartitionManager
{
public:
	Object *getClosestObject( const Coord3D *pos, Real maxDist, int dc,
		PartitionFilter *filters );
};

extern PartitionManager *ThePartitionManager;

class TerrainVisual
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22();
	virtual void addFactionBib( Object *factionBuilding, Bool highlight, Real extra = 0 );
};

extern TerrainVisual *TheTerrainVisual;

class TerrainLogic
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void getExtent( Region3D *extent ) const;
	virtual void v09(); virtual void v10(); virtual void v11();
	virtual void getMaximumPathfindExtent( Region3D *extent ) const;

	PathfindLayerEnum getLayerForDestination( Object *obj, const Coord3D *pos );
};

extern TerrainLogic *TheTerrainLogic;

class GlobalData
{
public:
	unsigned char m_unmodelled000[0xb34];
	Real m_SupplyBuildBorder;
	Real m_allowedHeightVariationForBuilding;
};

extern GlobalData *TheWritableGlobalData;

enum LegalBuildCode
{
	LBC_OK = 0,
	LBC_RESTRICTED_TERRAIN = 1,
	LBC_NOT_FLAT_ENOUGH = 2,
	LBC_OBJECTS_IN_THE_WAY = 3,
	LBC_NO_CLEAR_PATH = 4,
	LBC_TOO_CLOSE_TO_SUPPLIES = 6,
	LBC_7 = 7
};

extern void j_0003673c();	// ILT to BuildAssistant::iterateFootprint

class BuildAssistant
{
public:
	enum LocalLegalToBuildOptions
	{
		TERRAIN_RESTRICTIONS = 0x00000001,
		CLEAR_PATH = 0x00000002,
		NO_OBJECT_OVERLAP = 0x00000004,
		USE_QUICK_PATHFIND = 0x00000008,
		SHROUD_REVEALED = 0x00000010,
		NO_ENEMY_OBJECT_OVERLAP = 0x00000020
	};

	virtual void slot0(); virtual void slot1(); virtual void slot2();
	virtual void slot3(); virtual void slot4(); virtual void slot5();
	virtual void slot6(); virtual void slot7(); virtual void slot8();
	virtual void slot9();
	virtual LegalBuildCode isLocationLegalToBuild( const Coord3D *worldPos,
		const ThingTemplate *build, Real angle, UnsignedInt options,
		Object *builderObject, Player *player );
	virtual Bool isLocationClearOfObjects( const Coord3D *worldPos,
		const ThingTemplate *build, Real angle, Object *builderObject,
		UnsignedInt options, Player *player );
	virtual Bool slot12( const Coord3D *worldPos, const ThingTemplate *build,
		Real angle, Object *builderObject, Player *player );

	// The matched body 0x000FC780 spells its Coord3D parameters with Zero Hour's
	// struct key, so this unit calls it through its retail jump thunk.
	__forceinline void iterateFootprint( const ThingTemplate *build, Real buildOrientation,
		const Coord3D *worldPos, Real sampleResolution,
		void (*func)( const Coord3D *samplePoint, void *userData ), void *funcUserData )
	{
		typedef void (BuildAssistant::*IterateFootprint)( const ThingTemplate *, Real,
			const Coord3D *, Real, void (*)( const Coord3D *, void * ), void * );
		union { void (*raw)(); IterateFootprint member; } call;
		call.raw = j_0003673c;
		(this->*call.member)( build, buildOrientation, worldPos, sampleResolution, func,
			funcUserData );
	}
};

struct SampleBuildData
{
	Region3D mapRegion;
	Bool terrainRestricted;
	Real hiZ;
	Real loZ;
};

// Matched as 0x000FBE90 in BuildAssistant.cpp, where Coord3D is Zero Hour's struct;
// this unit's class key would decorate the name differently.
extern "C" void __cdecl __identifier("?checkSampleBuildLocation@@YAXPBUCoord3D@@PAX@Z")(
	const Coord3D *samplePoint, void *userData );

#define MAP_XY_FACTOR (10.0f)

// ?isLocationLegalToBuild@BuildAssistant@@UAE?AW4LegalBuildCode@@PBVCoord3D@@PBVThingTemplate@@MIPAVObject@@PAVPlayer@@@Z
LegalBuildCode BuildAssistant::isLocationLegalToBuild( const Coord3D *worldPos,
	const ThingTemplate *build, Real angle, UnsignedInt options,
	Object *builderObject, Player *player )
{
	/* You just can't never build off the map, regardless of options.  jba. */
	Region3D mapExtent;
	TheTerrainLogic->getMaximumPathfindExtent( &mapExtent );
	if (!mapExtent.isInRegionNoZ( worldPos ))
		return LBC_RESTRICTED_TERRAIN;

	if (options & SHROUD_REVEALED)
	{
		if (builderObject && builderObject->getControllingPlayer())
			builderObject->getControllingPlayer();
	}

	if (options & NO_OBJECT_OVERLAP)
	{
		if (!isLocationClearOfObjects( worldPos, build, angle, builderObject, NO_OBJECT_OVERLAP, player ))
			return LBC_OBJECTS_IN_THE_WAY;
	}

	if (options & NO_ENEMY_OBJECT_OVERLAP)
	{
		if (!isLocationClearOfObjects( worldPos, build, angle, builderObject, NO_ENEMY_OBJECT_OVERLAP, player ))
			return LBC_OBJECTS_IN_THE_WAY;
	}

	if (build->getKindOfWord( 3 ) & KINDOF_NEED_BASE_FOUNDATION_MASK)
	{
		if (!slot12( worldPos, build, angle, builderObject, player ))
			return LBC_7;
	}

	if ((build->getKindOfWord( 2 ) & KINDOF_CANNOT_BUILD_NEAR_SUPPLIES_MASK) && TheWritableGlobalData->m_SupplyBuildBorder > 0.0f)
	{
		Real range = build->getTemplateGeometryInfo().getMajorRadius() + TheWritableGlobalData->m_SupplyBuildBorder * 2;
		Object *tooClose = ThePartitionManager->getClosestObject( worldPos, range, FROM_CENTER_3D,
			&PartitionFilterAcceptByKindOf( KindOfMaskType( KindOfMaskType::kInit, KINDOF_SUPPLY_SOURCE ), KINDOFMASK_NONE ) );
		if (tooClose != 0)
		{
			// see if it would collide with an expanded version
			GeometryInfo tooCloseGeom = tooClose->getGeometryInfo();
			tooCloseGeom.expandFootprint( TheWritableGlobalData->m_SupplyBuildBorder );
			if (build->getTemplateGeometryInfo().bfmeIntersects( *worldPos, angle, tooCloseGeom,
				*tooClose->getPosition(), tooClose->getOrientation() ))
			{
				TheTerrainVisual->addFactionBib( tooClose, true, TheWritableGlobalData->m_SupplyBuildBorder );
				return LBC_TOO_CLOSE_TO_SUPPLIES;
			}
		}
	}

	if ((options & CLEAR_PATH) && builderObject)
	{
		AIUpdateInterface *ai = builderObject->getAIUpdateInterface();
		if (ai == 0)
			return LBC_NO_CLEAR_PATH;

		if (options & USE_QUICK_PATHFIND)
		{
			if (ai->isQuickPathAvailable( worldPos ) == false)
				return LBC_NO_CLEAR_PATH;
		}
		else
		{
			if (ai->isPathAvailable( worldPos ) == false)
				return LBC_NO_CLEAR_PATH;
		}
	}

	if (options & TERRAIN_RESTRICTIONS)
	{
		Region3D terrainExtent;
		TheTerrainLogic->getExtent( &terrainExtent );

		if (TheTerrainLogic->getLayerForDestination( 0, worldPos ) != LAYER_GROUND)
			return LBC_RESTRICTED_TERRAIN;

		SampleBuildData sampleData;
		TheTerrainLogic->getExtent( &sampleData.mapRegion );
		sampleData.terrainRestricted = false;
		sampleData.hiZ = terrainExtent.lo.z;
		sampleData.loZ = terrainExtent.hi.z;

		// quick check at triple resolution
		iterateFootprint( build, angle, worldPos, 3 * MAP_XY_FACTOR,
			__identifier("?checkSampleBuildLocation@@YAXPBUCoord3D@@PAX@Z"), &sampleData );
		if (sampleData.terrainRestricted == true)
			return LBC_RESTRICTED_TERRAIN;
		if (sampleData.hiZ - sampleData.loZ > TheWritableGlobalData->m_allowedHeightVariationForBuilding)
			return LBC_NOT_FLAT_ENOUGH;

		// careful check at full resolution
		iterateFootprint( build, angle, worldPos, MAP_XY_FACTOR,
			__identifier("?checkSampleBuildLocation@@YAXPBUCoord3D@@PAX@Z"), &sampleData );
		if (sampleData.terrainRestricted == true)
			return LBC_RESTRICTED_TERRAIN;
		if (sampleData.hiZ - sampleData.loZ > TheWritableGlobalData->m_allowedHeightVariationForBuilding)
			return LBC_NOT_FLAT_ENOUGH;
	}

	return LBC_OK;
}
