// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Source/GameLogic/Object
// stlport
#include <vector>
#include <new>
// class-gate: allow Coord3D BFME's user copy constructor, absent from the canonical header, decides the frame and copy order here
struct Coord3D
{
	Coord3D() {}
	Coord3D( const Coord3D &c ) : x(c.x), y(c.y), z(c.z) {}
	__forceinline void set( float ax, float ay, float az ) { x = ax; y = ay; z = az; }
	__forceinline void add( float ax, float ay ) { x += ax; y += ay; }
	void normalize();
	float x;
	float y;
	float z;
};
#define BFME_HAVE_COORD3D
#include "../../../Include/Common/ScalarTypes.h"

class Player;
enum Relationship { ENEMIES = 0, NEUTRAL = 1, ALLIES = 2 };
#include "../../../Include/Common/Enums/CrushSquishTestType.h"
#include "../../../Include/Common/Enums/KindOfType.h"
typedef unsigned int ObjectID;
const ObjectID INVALID_ID = 0;
#define THING_TU_MEMBERS bool isSignificantlyAboveTerrain() const; bool isKindOf(KindOfType kind) const;
#define OBJECT_TU_MEMBERS Relationship getRelationship(const Object *that) const; Bool canCrushOrSquish(Object *other, CrushSquishTestType test) const; Player *getControllingPlayer() const; int getLayer() const; Bool bfmeIsComputerControlled() const; unsigned char getCrusherLevel() const; const Coord3D *getPosition() const { return &m_cachedPos; } AIUpdateInterface *getAI() const { return m_ai; }
#include "object.h"

#include "../../../../Libraries/Include/Lib/ICoord2D.h"
struct IRegion2D { ICoord2D lo, hi;
	Bool isInRegion(Int x, Int y) const { return x >= lo.x && x <= hi.x && y >= lo.y && y <= hi.y; }
	__forceinline Bool has(Int x, Int y) const { return x >= lo.x && x <= hi.x && y >= lo.y && y <= hi.y; }
	Bool contains(Int x0, Int x1, Int y0, Int y1) const { return x0 >= lo.x && x1 <= hi.x && y0 >= lo.y && y1 <= hi.y; }
};
#include <stdlib.h>
#include <math.h>
#pragma intrinsic(abs, fabs)
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

class PathfindCell;
struct PathfindCellInfo;
extern "C" PathfindCellInfo *__identifier("?g_rva012F1094@@3PAXA");
#define g_bfmePathfindFreeList __identifier("?g_rva012F1094@@3PAXA")
extern int g_rva012F1098;
extern "C" __declspec(dllimport) double __cdecl floor( double );
__forceinline long fast_float2long_round( float value )
{
	long result;
	__asm {
		fld [value]
		fistp [result]
	}
	return result;
}
#define REAL_TO_INT_FLOOR(x) (fast_float2long_round((Real)floor((double)(x))))
extern const float g_bfmeDirectionWeight1285;
extern float g_Rva01095F98;

class Player
{
public:
	unsigned char m_pad[0x2c];
	int m_playerType;
	bool isComputer() const { return m_playerType == 1; }
};

#define SLOT(n) virtual void slot##n();
#define SLOT8(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7)
class AIUpdateInterface
{
public:
	SLOT8(0) SLOT8(1) SLOT8(2) SLOT8(3) SLOT8(4) SLOT8(5)
	SLOT8(6) SLOT8(7) SLOT8(8) SLOT8(9) SLOT8(a) SLOT8(b)
	virtual bool isIdle() const;
	int getIgnoredObstacleID();
};

// Retail compiled bfmeStepE0930 with the lookup body visible.
#include <hash_map>
#define BFME_GAMELOGIC_LOOKUP_VISIBLE
#define ObjectID GameLogicLookupObjectID
#include "../../Common/Thing/GameLogicObjectLookup.h"
#undef ObjectID
extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")

class GlobalData
{
public:
	unsigned char m_pad[0xa88];
	Int m_debugAI;
};
extern GlobalData *TheWritableGlobalData;

class Weapon
{
public:
	bool isGoalPosWithinAttackRange(const Object *, const Coord3D *, const Object *, const Coord3D *, float) const;
	float getAttackDistance(const Object *, const Object *, const Coord3D *) const;
};

class Rva00027BC9Object
{
public:
	void getPosition(Coord3D *);
};

class PathNode
{
public:
	PathNode(const Coord3D *position, PathfindLayerEnum layer)
	{
		m_next = 0;
		m_prev = 0;
		m_nextOpti = 0;
		m_pos.x = position->x; m_pos.y = position->y; m_pos.z = position->z;
		m_layer = layer;
		m_canOptimize = false;
		m_costSoFar = 0x7FFFFFFF;
	}
	PathNode *m_next;
	PathNode *m_prev;
	PathNode *m_nextOpti;
	Coord3D m_pos;
	PathfindLayerEnum m_layer;
	Bool m_canOptimize;
	Int m_costSoFar;
	PathNode *getNext() const { return m_next; }
	void setNextOptimized(PathNode *);
};

void __cdecl operator delete(void *) throw();
class Path
{
	friend class Pathfinder;
public:
	Path();
	__declspec(noinline) void prependNode(const Coord3D *, PathfindLayerEnum);
	PathNode *getFirstNode() { return m_first; }
protected:
	virtual ~Path();
	PathNode *m_first;
	PathNode *m_pathTail;
	Bool m_isOptimized;
	unsigned char m_pad08[0x24 - 0x10];
};
inline void Path::prependNode(const Coord3D *nodePosition, PathfindLayerEnum pathLayer)
{
	PathNode *node = new PathNode(nodePosition, pathLayer);
	PathNode *head = m_first;
	node->m_nextOpti = head;
	node->m_next = head;
	if (head)
		head->m_prev = node;
	m_first = node;
	m_isOptimized = false;
	if (m_pathTail == 0)
		m_pathTail = node;
}

class Rva003D54E0
{
public:
	Int x, y, layer, radius;
	Bool centerInCell, considerTransient;
	Int m_14, m_18, m_1c;
	Bool m_20, m_21;
	Int m_24, allyFixedCount;
	Bool enemyFixed, allyMoving, allyGoal;
	Int m_30;

	__forceinline Rva003D54E0()
	{
		m_1c = 0;
		m_20 = 0; m_21 = 0;
		m_24 = -1;
		allyFixedCount = 0;
		allyMoving = 0; allyGoal = 0; enemyFixed = 0;
		m_30 = 0;
	}
};

class LocomotorSet
{
public:
	unsigned char m_pad[0x10];
	Int m_validLocomotorSurfaces;
	Bool m_downhillOnly;
	Int getValidSurfaces() const { return m_validLocomotorSurfaces; }
	Bool isDownhillOnly() const { return m_downhillOnly; }
};

struct PathfindMovementProfile
{
	__forceinline PathfindMovementProfile(const LocomotorSet &locomotorSet, Bool crush, Int lay, Bool terrain)
	{
		acceptableSurfaces = locomotorSet.getValidSurfaces();
		crusher = crush;
		terrainOnly = terrain;
		layer = lay;
	}
	Int acceptableSurfaces;
	unsigned char crusher;
	unsigned char terrainOnly;
	unsigned char padding[2];
	Int layer;
};

struct PathfindCellInfo
{
public:
	static void allocateCellInfos();
	ICoord2D m_pos;
	PathfindCellInfo *m_nextOpen;
	PathfindCellInfo *m_prevOpen;
	UnsignedShort m_totalCost;
	UnsignedShort m_costSoFar;
	UnsignedInt m_pathParent;
	UnsignedInt m_goalUnitID;
	UnsignedInt m_posUnitID;
	UnsignedInt m_obstacleID;
	UnsignedInt m_flags;
	PathfindCell *m_cell;
	PathfindCellInfo *m_freeNext;
	PathfindCellInfo **m_freePrevLink;
};

inline __declspec(noinline) PathfindCellInfo *__cdecl bfmeAcquirePathfindCellInfo(
	PathfindCellInfo **freeListHead, PathfindCell *pathfindCell, const ICoord2D *cellPosition)
{
	PathfindCellInfo *cellInfoRecord = *freeListHead;
	if (cellInfoRecord->m_freePrevLink != 0)
	{
		*cellInfoRecord->m_freePrevLink = cellInfoRecord->m_freeNext;
		if (cellInfoRecord->m_freeNext != 0)
			cellInfoRecord->m_freeNext->m_freePrevLink = cellInfoRecord->m_freePrevLink;
		cellInfoRecord->m_freePrevLink = 0;
		cellInfoRecord->m_freeNext = 0;
	}
	cellInfoRecord->m_cell = pathfindCell;
	cellInfoRecord->m_pos = *cellPosition;
	cellInfoRecord->m_nextOpen = 0;
	cellInfoRecord->m_prevOpen = 0;
	cellInfoRecord->m_totalCost = 0;
	cellInfoRecord->m_costSoFar = 0;
	cellInfoRecord->m_pathParent = 0;
	cellInfoRecord->m_goalUnitID = 0;
	cellInfoRecord->m_posUnitID = 0;
	cellInfoRecord->m_obstacleID = 0;
	cellInfoRecord->m_flags &= 0xffffffe0;
	++g_rva012F1098;
	return cellInfoRecord;
}


class BfmeThingBRE { public: void bfmeGoBRE(void *what); };
class Gen_003F69E0 { public: void bfmeDetach(); };
class Rva003D49E0 { public: bool get(); };
class Rva003D4CA0 { public: int get(); };

extern "C" void __identifier("?finishReset@Rva003F7380State@@QAEXXZ")() throw(...);
class PathfindCell
{
public:
	PathfindCellInfo *m_info;
	Int m_unused04;
	UnsignedShort m_zone;
	UnsignedShort m_unused0a;
	UnsignedInt m_bits;

	__forceinline void allocateInfo(const ICoord2D *pos)
	{
		if (!m_info)
		{
			if (!g_bfmePathfindFreeList)
				PathfindCellInfo::allocateCellInfos();
			m_info = bfmeAcquirePathfindCellInfo(&g_bfmePathfindFreeList, this, pos);
		}
		else
			m_info->m_prevOpen = 0;
	}
	UnsignedShort getXIndex() const { return (UnsignedShort)m_info->m_pos.x; }
	UnsignedShort getYIndex() const { return (UnsignedShort)m_info->m_pos.y; }
	PathfindLayerEnum getLayer() const { return (PathfindLayerEnum)((m_bits >> 6) & 0x3f); }
	Int getType() const { return m_bits & 7; }
	Int getOccupancy() const { return (m_bits >> 3) & 7; }
	Int getFlags() const { return m_bits & 0x38; }
	unsigned char getAircraftGoalByte() const { return (unsigned char)(m_bits >> 19); }
	unsigned char getPlayerImpassableByte() const { return (unsigned char)(m_bits >> 21); }
	ObjectID getGoalUnit() const { return m_info ? m_info->m_goalUnitID : INVALID_ID; }
	ObjectID getGoalUnit14() const { return m_info ? m_info->m_pathParent : INVALID_ID; }
	ObjectID getGoalAircraft() const { return m_info ? (*(ObjectID *)((char *)m_info + 0x1c)) : INVALID_ID; }
	Bool isObstaclePresent(ObjectID id) const
	{
		if (id != INVALID_ID && m_info && m_info->m_obstacleID == id) return true;
		return false;
	}
	Int getConnectLayer() const { return (m_bits >> 12) & 0x3f; }
	Int getObstacleID() const { return m_info ? m_info->m_obstacleID : 0; }
	Bool hasInfo() const { return m_info != 0; }
	Bool getPinched() const { return (unsigned char)(m_bits >> 18) & 1; }
	Bool getBit24() const { return (unsigned char)(m_bits >> 24) & 1; }
	void setBlockedByAlly(Bool b) { if (b) m_info->m_flags |= 1; else m_info->m_flags &= ~1; }
	UnsignedInt costSoFar(PathfindCell *parent);
	void setParentCell(PathfindCell *parent);
	void putOnClosedList(PathfindCellInfo **list) { rva003F6C30(list); }
	Int getPosUnit() const { return m_info ? m_info->m_goalUnitID : 0; }
	Bool getClosed() const { return m_info ? (m_info->m_flags >> 4) & 1 : false; }
	Bool getOpen() const { return m_info ? (m_info->m_flags >> 3) & 1 : false; }
	PathfindCell *getParentCell() const { if (!m_info) return 0; if (!m_info->m_nextOpen) return 0; return m_info->m_nextOpen->m_cell; }
	__forceinline PathfindCell *getPreviousCell() const { PathfindCell *p; if (m_info && m_info->m_nextOpen) p = m_info->m_nextOpen->m_cell; else p = 0; return p; }
	Int getWaypoint() const { return m_info ? (Int)m_info->m_prevOpen : 0; }
	Bool startPathfind(PathfindCell *);
	__forceinline void rva003F6F10()
	{
		union { void (*symbol)(); void (PathfindCell::*member)(); } call;
		call.symbol = &__identifier("?finishReset@Rva003F7380State@@QAEXXZ");
		(this->*call.member)();
	}
	void rva003F6C30(PathfindCellInfo **head);
};

class PathfindLayer
{
public:
	PathfindCell *getCell(Int cellX, Int cellY);
private:
	char m_unreconstructed[0x44];
};

class BfmeGridAL
{
public:
	void bfmeClearAL();
	void bfmeFillAL();
	unsigned char bfmeNearAL(int, int) const;
};


class Overridable
{
public:
	__declspec(noinline) const Overridable *getFinalOverride() const;
	Int m_unknown00;
	Overridable *m_override;
};
class BfmeOverridable
{
public:
	BfmeOverridable *friend_getFinalOverride( void );

	BfmeOverridable *getFinalOverride( void )
	{
		if (m_override == 0) return this;
		return m_override->friend_getFinalOverride();
	}

	Int m_unknown00;
	BfmeOverridable *m_override;
	unsigned char m_pad08[0xc8 - 0x08];
	Int m_flagsC8;
	unsigned char m_padCC[0xd4 - 0xcc];
	Int m_flagsD4;
	Int m_flagsD8;
	unsigned char m_padDC[0x408 - 0xdc];
	Real m_level;
	unsigned char m_pad40C[0x444 - 0x40c];
	Int m_layerPriority444;
	unsigned char m_pad448[0x4cc - 0x448];
	Bool m_flag4CC;
};



struct BfmeMovementPositionInfo
{
	BfmeMovementPositionInfo() {}
	__forceinline BfmeMovementPositionInfo(Int surfaces, char aircraftGoalFlag, Bool computer, Int maxLayer)
	{
		m_surfaces = surfaces;
		m_allowAircraftGoal = aircraftGoalFlag == 0;
		m_computerControlled = computer;
		m_maxLayer = maxLayer - 1;
	}
	Int m_surfaces;
	Bool m_allowAircraftGoal;
	Bool m_computerControlled;
	unsigned char m_pad06[2];
	Int m_maxLayer;
};

struct TCheckMovementInfo
{
	__forceinline TCheckMovementInfo()
	{
		cell.x = 0; cell.y = 0;
		allyFixedCount = 0;
		allyMoving = 0; allyGoal = 0; enemyFixed = 0;
		blockedCells = 0;
	}
	ICoord2D cell;
	Int layer;
	Int radius;
	Bool centerInCell;
	Bool considerTransient;
	Int options;
	Int ignoreID;
	BfmeMovementPositionInfo movement;
	Int allyFixedCount;
	Bool enemyFixed;
	Bool allyMoving;
	Bool allyGoal;
	Int blockedCells;
};

struct ExamineCellsStruct
{
	Int cellCallback(PathfindCell *previousCell, PathfindCell *currentCell, Int cellX, Int cellY);
	unsigned char m_payload[0x30];
};
class Rva003DB760Config;
// The line walk hands this context to the callback as its this pointer.
class Rva003DB820Context : public ExamineCellsStruct
{
public:
	Rva003DB820Context(void *a, Rva003DB760Config *c, char d, int e, Object *o,
		char f, int g, int h);
};

struct Rva003E6EE0Point { Int m_unknown00; ICoord2D m_pos; };
struct Rva003E6EE0Points
{
	Rva003E6EE0Point *m_begin;
	Rva003E6EE0Point *m_end;
	Rva003E6EE0Point *m_capacity;
	Bool empty() const { return m_begin == m_end; }
	const Rva003E6EE0Point &back() const { return *(m_end - 1); }
};

extern "C" void __identifier("?reset@PathfindCellInfoPool@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeCopyIndexed@Gen_003D6400@@QAEXPAVBfmeThingBRE@@@Z")() throw(...);
class Pathfinder
{
public:
	Bool worldToCell(const Coord3D *, ICoord2D *);
	PathfindCell *getCell(PathfindLayerEnum, Int, Int);
	__forceinline PathfindCell *getCellInline( PathfindLayerEnum layer, Int cellX, Int cellY )
	{
		if (cellX >= m_extent.lo.x && cellX <= m_extent.hi.x &&
			cellY >= m_extent.lo.y && cellY <= m_extent.hi.y)
		{
			if (layer > 1 && layer <= 15)
			{
				PathfindCell *cell = m_layers[layer].getCell( cellX, cellY );
				if (cell)
					return cell;
			}
			return &m_map[cellX][cellY];
		}
		return 0;
	}
	__forceinline PathfindCell *getClippedCellInline( PathfindLayerEnum layer, const Coord3D *pos )
	{
		ICoord2D cell;
		worldToCell(pos, &cell);
		return getCellInline(layer, cell.x, cell.y);
	}
	__forceinline void addToOpenList( PathfindCell *cell )
	{
		Int bucket = cell->m_info->m_totalCost >> 7;
		((BfmeThingBRE *)cell)->bfmeGoBRE( &m_bucketHeads034[bucket] );
		if (bucket < m_lowestBucket834)
			m_lowestBucket834 = bucket;
	}
	__forceinline PathfindCell *takeFirstOpen()
	{
		while (m_lowestBucket834 < 512)
		{
			if (m_bucketHeads034[m_lowestBucket834] != 0)
			{
				PathfindCell *cell = m_bucketHeads034[m_lowestBucket834]->m_cell;
				((Gen_003F69E0 *)cell)->bfmeDetach();
				return cell;
			}
			++m_lowestBucket834;
		}
		return 0;
	}
	bool bfmeStepD4F90(void *state, PathfindCell *cell);
	bool bfmeWrapE6E90(Object *, int, int, PathfindLayerEnum, int, bool);
	Bool rva003DF580(const Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer,
		Int iRadius, Bool centerInCell, Int *allyGoalCount, Bool skipUnitCheck);

	bool isAttackViewBlockedByObstacle(const Object *, const Coord3D *, const Object *, const Coord3D *);
	bool bfmeStepE05B0(Object *, ICoord2D *);
	void setDebugPath(Path *);
	Path *rva003EEB90(bool isHuman, int surfaces, Object *obj,
		const Coord3D *from, const Coord3D *to, bool crusher, bool closestOK);
	__forceinline void rva003D5FC0()
	{
		union { void (*symbol)(); void (Pathfinder::*member)(); } call;
		call.symbol = &__identifier("?reset@PathfindCellInfoPool@@QAEXXZ");
		(this->*call.member)();
	}
	void rva003DAE40(PathfindCell *, Object *);
	Int rva003E6EE0(PathfindCell *parentCell, PathfindCell *goalCell, const LocomotorSet &locomotorSet,
		Bool isHuman, Bool centerInCell, Int radius, const ICoord2D &startCellNdx, const Object *obj, Int attackDistance);
	Int iterateCellsAlongLine(const ICoord2D &startCell, const ICoord2D &destinationCell,
		PathfindLayerEnum layer, ExamineCellsStruct *callbackInfo);
	Bool bfmeStepE0930(Object *obj, ICoord2D *info, ICoord2D *start);
	Bool bfmeStepE05B0_003E05B0(Object *obj, ICoord2D *info);
	UnsignedInt rva003DB900(PathfindCell *cell, PathfindCell *goalCell);
	__forceinline void rva003D6400(PathfindCell *cell)
	{
		union { void (*symbol)(); void (Pathfinder::*member)(PathfindCell *); } call;
		call.symbol = &__identifier("?bfmeCopyIndexed@Gen_003D6400@@QAEXPAVBfmeThingBRE@@@Z");
		(this->*call.member)(cell);
	}
	__forceinline PathfindCell *getCell6(Int layer, Int x, Int y) { return getCellInline((PathfindLayerEnum)layer, x, y); }
	Path *buildActualPath(const Object *, int, const Coord3D *, PathfindCell *, Bool, Bool);
private:
	// Slot 2 of the path services table 0x010EE5C8.
	virtual Path *rva003F4190(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from,
		Object *victim, const Coord3D *victimPos, const Weapon *weapon, Bool skipQuick);
protected:
	void getRadiusAndCenter(const Object *, int &, Bool &);
	void adjustCoordToCell(Int, Int, Bool, Coord3D &, PathfindLayerEnum);
private:
	unsigned char m_opaque04[4];
	Bool m_isMapReady;
	unsigned char m_pad09[0x10 - 9];
	PathfindCell **m_map;
	IRegion2D m_extent;
	IRegion2D m_logicalExtent;
	PathfindCellInfo *m_bucketHeads034[512];
	Int m_lowestBucket834;
	PathfindCellInfo *m_closedList;
	Bool m_isTunneling;
	unsigned char m_pad83d[0x844 - 0x83d];
	Int m_ignoreObstacleID;
	unsigned char m_pad848[0x85c - 0x848];
	PathfindLayer m_layers[16];
	BfmeGridAL m_zoneManager;
	unsigned char m_pad0c9d[0x2470c - 0xc9d];
	_STL::vector<Coord3D> m_bfme2470C;
};

inline __declspec(noinline) void Pathfinder::getRadiusAndCenter( const Object *object, Int &radius, Bool &centerInCell )
{
	Real diameter;
	Int maxRadius = 2;
	BfmeOverridable *t1 = reinterpret_cast<BfmeOverridable *>(object->m_template);
	if ((t1 == 0 ? t1 : t1->getFinalOverride())->m_flagsC8 & 0x400) {
		maxRadius = 4;
	} else {
		BfmeOverridable *t2 = reinterpret_cast<BfmeOverridable *>(object->m_template);
		if ((t2 == 0 ? t2 : t2->getFinalOverride())->m_flagsD4 & 0x1000) {
			maxRadius = 4;
		}
	}

	diameter = reinterpret_cast<const float *>(object->m_geometryInfo)[4] * 2.0f;
	if (diameter > g_bfmeDirectionWeight1285 && diameter < 20.0f) {
		diameter = 20.0f;
	}

	if ((reinterpret_cast<BfmeOverridable *>(object->m_template) == 0 ? reinterpret_cast<BfmeOverridable *>(object->m_template) :
		reinterpret_cast<BfmeOverridable *>(object->m_template)->getFinalOverride())->m_level > 0.0f) {
		diameter = (reinterpret_cast<BfmeOverridable *>(object->m_template) == 0 ? reinterpret_cast<BfmeOverridable *>(object->m_template) :
		reinterpret_cast<BfmeOverridable *>(object->m_template)->getFinalOverride())->m_level;
	}

	radius = REAL_TO_INT_FLOOR( diameter / 10.0f + g_Rva01095F98 );
	centerInCell = false;
	if (radius == 0) radius++;
	if (radius & 1) {
		centerInCell = true;
	}
	radius /= 2;
	if (radius > maxRadius) {
		radius = maxRadius;
		centerInCell = true;
	}
}


inline __declspec(noinline) Bool Pathfinder::worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex)
{
	cellIndex->x = REAL_TO_INT_FLOOR(worldPosition->x/10);
	cellIndex->y = REAL_TO_INT_FLOOR(worldPosition->y/10);
	Bool overflow = false;
	if (cellIndex->x < m_extent.lo.x) {overflow = true; cellIndex->x = m_extent.lo.x;}
	if (cellIndex->y < m_extent.lo.y) {overflow = true; cellIndex->y = m_extent.lo.y;}
	if (cellIndex->x > m_extent.hi.x) {overflow = true; cellIndex->x = m_extent.hi.x;}
	if (cellIndex->y > m_extent.hi.y) {overflow = true; cellIndex->y = m_extent.hi.y;}
	return overflow;
}



class TerrainLogic
{
public:
	SLOT(00) SLOT(01) SLOT(02) SLOT(03) SLOT(04) SLOT(05)
	virtual float getGroundHeight(float x, float y, Coord3D *normal) const;
	virtual float getLayerHeight(float x, float y, PathfindLayerEnum layer, Coord3D *normal = 0, bool clip = true) const;
	SLOT(08) SLOT(09) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39) SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46)
	virtual Bool slot47(const Coord3D *pos);
};
extern TerrainLogic *TheTerrainLogic;


class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern bool Glo012F0239;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(CRCParameterCheck *, const char *, ...);

#define CHECKDEST_LOG(args) \
	do { if (Glo012F0239 && TheCRCParameterCheck) bfmeRetailCritterDesyncLog args; } while (0)

extern "C" void __identifier("?bfmeIsComputerControlled@Object@@QBE_NXZ")() throw(...);
extern void j_0001a36b();
extern void j_00024c99();
extern void j_0003251f();
extern void j_000420aa();

class Rva003DF580Call {};
template<class P> __forceinline P rva003DF580Pmf(void (*f)())
{
	union { void (*raw)(); P member; } u;
	u.raw = f;
	return u.member;
}
#define RVA003DF580_CALL(T,obj,fn) (((Rva003DF580Call*)(obj))->*rva003DF580Pmf<T>(fn))

inline const Overridable *Overridable::getFinalOverride() const
{
	if (m_override) return m_override->getFinalOverride();
	return this;
}
struct Rva003DF580AsciiData { char m_pad[8]; char m_chars[1]; };
struct Rva003DF580Template : public Overridable
{
	char m_pad08[0x20 - 8];
	Rva003DF580AsciiData *m_name;
	char m_pad24[0xc8 - 0x24];
	unsigned int m_flagsC8;
	unsigned int m_flagsCC;
	unsigned int m_flagsD0;
	unsigned int m_flagsD4;
	const char *getNameStr() const { return m_name ? m_name->m_chars : ""; }
};
static __forceinline Rva003DF580Template *DFT(const Object *o)
{
	const Overridable *t = *(Overridable * volatile *)&o->m_template;
	if (t && t->m_override) t = t->m_override->getFinalOverride();
	return (Rva003DF580Template *)t;
}
typedef Bool (Rva003DF580Call::*Rva001BE410)() const;
typedef Int (Rva003DF580Call::*Rva0026F940)();
typedef Bool (Rva003DF580Call::*Rva00271450)() const;
typedef Bool (Rva003DF580Call::*Rva001CC790)(const Object *, Int) const;
typedef Bool (Rva003DF580Call::*Rva000A2CF0)(Int) const;

extern Int g_Va012B49FC[];
inline __declspec(noinline) bool Pathfinder::bfmeStepD4F90( void *movementInfo, PathfindCell *toCell )
{
	PathfindMovementProfile *info = (PathfindMovementProfile *)movementInfo;
	if (toCell == 0)
		return false;
	UnsignedInt word = toCell->m_bits;
	if (((unsigned char)(word >> 21) & 1) != 0 && info->terrainOnly != 0)
		return false;
	Int type = word & 7;
	switch (type)
	{
	case 3:
		goto typeThree;
	case 4:
		break;
	default:
		goto common;
	}
	{
		Int obstacleID = toCell->m_info != 0 ? toCell->m_info->m_obstacleID : 0;
		if (obstacleID != m_ignoreObstacleID)
			goto common;
		goto passable;
	}
common:
	if ((g_Va012B49FC[type] & info->acceptableSurfaces) == 0)
		return false;
	if (info->crusher != 0 && ((unsigned char)(word >> 20) & 1) != 0)
		return false;
	if (info->layer < 0)
		goto passable;
	if ((Int)((word >> 22) & 3) > info->layer)
		return false;
passable:
	return true;
typeThree:
	if ((word & 0xfc0) != 0x40)
		return false;
	goto common;
}

#define TMPL(o) (reinterpret_cast<BfmeOverridable *>((o)->m_template) == 0 ? reinterpret_cast<BfmeOverridable *>((o)->m_template) : reinterpret_cast<BfmeOverridable *>((o)->m_template)->getFinalOverride())


static __forceinline void setCell(ICoord2D &c, Int x, Int y) { c.x = x; c.y = y; }
static __forceinline void checkCellFlags(Pathfinder *self, Object *object, PathfindCell *cell,
                                         TCheckMovementInfo *state)
{
	if (cell->getType() == 5)
		++state->blockedCells;
	if (((unsigned char)(cell->m_bits >> 21) & 1) != 0 && object->bfmeIsComputerControlled())
		++state->blockedCells;
	if ((state->options & 8) != 0)
	{
		Int requestedLayer = state->layer;
		Int cellLayer = cell->getLayer();
		if (requestedLayer != cellLayer &&
		    ((requestedLayer == 1 && cellLayer != 16) ||
		     (requestedLayer >= 17 && requestedLayer <= 64 && cellLayer != 16)))
			++state->blockedCells;
	}
	if ((state->options & 4) != 0 && !self->bfmeStepD4F90((void *)&state->movement, cell))
		++state->blockedCells;
}

static __forceinline Bool canPassThrough(Object *object, Object *unit, Bool isAlly)
{
	if (isAlly && object->isKindOf((KindOfType)0x73) && unit->isKindOf((KindOfType)0x73))
		return true;
	if (object->isKindOf((KindOfType)0x7c) && unit->isKindOf(KINDOF_INFANTRY))
		return true;
	return false;
}

static __forceinline Bool checkCellUnits(Object *object, PathfindCell *cell, TCheckMovementInfo *state,
                                         Int &lastID)
{
	Int occupancy = cell->getOccupancy();
	if (occupancy == 0)
		return true; // Nobody is here, so it's ok.
	if (occupancy == 1 || occupancy == 4)
		state->allyGoal = 1;
	Int id = cell->getGoalUnit();
	if (id == object->m_id || id == state->ignoreID || id == lastID)
		return true;
	lastID = id;
	Object *unit = TheBfmeGameLogic->findObjectByID(id);
	if (unit == 0)
		return true;

	Bool consider = false;
	Bool isAlly;
	if (occupancy == 2 || occupancy == 4)
	{
		isAlly = object->getRelationship(unit) == ALLIES;
		if (isAlly)
			state->allyMoving = 1;
		if (state->considerTransient)
			consider = true;
	}
	if (occupancy == 3)
		isAlly = object->getRelationship(unit) == ALLIES;
	else if (!consider)
		return true;

	if (canPassThrough(object, unit, isAlly))
		return true;
	if (isAlly)
	{
		if (*(Int *)((char *)unit + 0x204) == 0 || (state->options & 2) != 0)
			return false; // can't path through not-idle units.
		state->allyFixedCount = 1;
		return true;
	}
	if (object->canCrushOrSquish(unit, (CrushSquishTestType)2))
		return true;
	if ((state->options & 1) != 0)
		return false;
	state->enemyFixed = 1;
	return true;
}

// ?bfmeStepE0930@Pathfinder@@QAE_NPAVObject@@PAUICoord2D@@1@Z
// PathfinderStepE0930.cpp owns retail 0x003E0930. This equal copy, from Open-BFME-2's
// PathfinderCheckMovementOverlap.cpp, shows the caller what the call touches.
__declspec(noinline) inline Bool Pathfinder::bfmeStepE0930(Object *object, ICoord2D *stateView, ICoord2D *otherCell)
{
	TCheckMovementInfo *state = (TCheckMovementInfo *)stateView;
	state->allyFixedCount = 0;
	state->allyMoving = 0;
	state->allyGoal = 0;
	state->enemyFixed = 0;
	state->blockedCells = 0;

	Int adjustedSpan = state->radius;
	if (state->centerInCell)
		++adjustedSpan;

	Int lastID = 0;
	for (Int x = state->cell.x - state->radius; x < state->cell.x + adjustedSpan; ++x)
	{
		Bool inOtherX = x >= otherCell->x - state->radius && x < otherCell->x + adjustedSpan;
		for (Int y = state->cell.y - state->radius; y < state->cell.y + adjustedSpan; ++y)
		{
			PathfindCell *cell = getCell6(state->layer, x, y);
			if (cell == 0)
				return false; // off the map, so can't place here.
			if (inOtherX && y >= otherCell->y - state->radius && y < otherCell->y + adjustedSpan)
			{
				checkCellFlags(this, object, cell, state);
			}
			else
			{
				checkCellFlags(this, object, cell, state);
				if (!checkCellUnits(object, cell, state, lastID))
					return false;
			}
		}
	}
	return true;
}


inline __declspec(noinline) Bool Pathfinder::rva003DF580(const Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer,
	Int iRadius, Bool centerInCell, Int *allyGoalCount, Bool skipUnitCheck)
{
	CHECKDEST_LOG((TheCRCParameterCheck,
		"          Pathfinder::CheckDestination called with: obj=%s(%d), cell=%d,%d, layer=%d, iRadius=%d, centerInCell=%s",
		DFT(obj)->getNameStr(), (ObjectID)obj->m_id, cellX, cellY, layer, iRadius,
		centerInCell ? "TRUE" : "FALSE"));

	Bool ursurpAllyGoalCells = false;
	Bool canPathThroughInfantry = false;
	if (DFT(obj)->m_flagsD4 & 0x1000)
	{
		CHECKDEST_LOG((TheCRCParameterCheck, "          horde"));
		if (layer == LAYER_GROUND && !skipUnitCheck)
		{
			CHECKDEST_LOG((TheCRCParameterCheck, "          layer is LAYER_GROUND"));
			Coord3D pos;
			pos.x = ((Real)cellX + 0.5f) * 10.0f;
			pos.y = ((Real)cellY + 0.5f) * 10.0f;
			pos.z = TheTerrainLogic->getLayerHeight(pos.x, pos.y, LAYER_GROUND);
			if (TheTerrainLogic->slot47(&pos))
			{
				CHECKDEST_LOG((TheCRCParameterCheck, "          narrow passage area"));
				iRadius = 1;
				centerInCell = true;
			}
		}
		else
		{
			CHECKDEST_LOG((TheCRCParameterCheck, "          layer != LAYER_GROUND, layer=%d", layer));
			iRadius = 1;
			centerInCell = true;
		}
		ursurpAllyGoalCells = true;
	}
	else if (DFT(obj)->m_flagsD4 & 0x10000000)
	{
		CHECKDEST_LOG((TheCRCParameterCheck, "          I'm a path through infantry kindof"));
		canPathThroughInfantry = true;
		ursurpAllyGoalCells = true;
	}

	if ((DFT(obj)->m_flagsD0 & 0x2000000) &&
		(DFT(obj)->m_flagsC8 & 0x100) &&
		layer != LAYER_GROUND)
	{
		iRadius = 1;
		centerInCell = false;
	}

	Int numCellsAbove = iRadius;
	if (centerInCell) ++numCellsAbove;

	if (RVA003DF580_CALL(Rva001BE410, obj, __identifier("?bfmeIsComputerControlled@Object@@QBE_NXZ"))())
	{
		CHECKDEST_LOG((TheCRCParameterCheck, "          human controlled"));
		if (!m_logicalExtent.contains(cellX - iRadius, cellX + numCellsAbove, cellY - iRadius, cellY + numCellsAbove))
		{
			CHECKDEST_LOG((TheCRCParameterCheck, "            returning false"));
			return false;
		}
	}

	Bool checkForAircraft = false;
	ObjectID ignoreId = INVALID_ID;
	ObjectID objID = INVALID_ID;
	Int i, j;
	AIUpdateInterface *ai = obj->getAI();
	if (ai)
	{
		CHECKDEST_LOG((TheCRCParameterCheck, "          I have an AI"));
		ignoreId = RVA003DF580_CALL(Rva0026F940, obj->getAI(), j_0001a36b)();
		checkForAircraft = RVA003DF580_CALL(Rva00271450, obj->getAI(), j_00024c99)();
		objID = (ObjectID)obj->m_id;
	}
	*allyGoalCount = 0;

	CHECKDEST_LOG((*(CRCParameterCheck *volatile *)&TheCRCParameterCheck,
		"          BEGIN cell iteration (deep innards), i from %d to %d, j from %d to %d",
		cellX - iRadius, cellX + numCellsAbove, cellY - iRadius, cellY + numCellsAbove));

	for (i = cellX - iRadius; i < cellX + numCellsAbove; i++)
	{
		for (j = cellY - iRadius; j < cellY + numCellsAbove; j++)
		{
			PathfindCell *cell = getCellInline(layer, i, j);
			if (cell)
			{
				if (checkForAircraft)
				{
					if (!(cell->getAircraftGoalByte() & 1)) continue;
					if (cell->getGoalAircraft() == objID) continue;
					CHECKDEST_LOG((TheCRCParameterCheck, "          checkForAircraft=TRUE, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getType() == 5)
				{
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is CELL_IMPASSABLE, return false: i=%d, j=%d", i, j));
					return false;
				}
				if ((cell->getPlayerImpassableByte() & 1) && RVA003DF580_CALL(Rva001BE410, obj, __identifier("?bfmeIsComputerControlled@Object@@QBE_NXZ"))())
				{
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is playerImpassable and obj is human controlled, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getType() == 2)
				{
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is CELL_CLIFF, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getType() == 4)
				{
					if (cell->isObstaclePresent(ignoreId))
						continue;
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is CELL_OBSTACLE, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getType() == 5)
				{
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is CELL_IMPASSABLE, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getType() == 6)
				{
					CHECKDEST_LOG((TheCRCParameterCheck, "          cell is CELL_IMPASSABLE, return false: i=%d, j=%d", i, j));
					return false;
				}
				if (cell->getFlags() == 0)
					continue;
				ObjectID goalUnitID = cell->getGoalUnit14();
				if (goalUnitID == objID)
					continue;
				else if (ignoreId == goalUnitID)
					continue;
				else if (goalUnitID != INVALID_ID)
				{
					if (skipUnitCheck)
						continue;
					Object *unit = TheBfmeGameLogic->findObjectByID(goalUnitID);
					if (unit)
					{
						if (obj->getRelationship(unit) == ALLIES)
						{
							if (!ursurpAllyGoalCells)
							{
								CHECKDEST_LOG((TheCRCParameterCheck, "          cell is !ursurpAllyGoalCells, return false: i=%d, j=%d", i, j));
								return false;
							}
							(*allyGoalCount)++;
							continue;
						}
						if (cell->getFlags() == 0x18)
						{
							if (!RVA003DF580_CALL(Rva001CC790, obj, j_000420aa)(unit, 2))
							{
								if (!canPathThroughInfantry)
								{
									CHECKDEST_LOG((TheCRCParameterCheck, "          !canPathThroughInfantry, return false: i=%d, j=%d", i, j));
									return false;
								}
								if (!RVA003DF580_CALL(Rva000A2CF0, unit, j_0003251f)(8))
								{
									CHECKDEST_LOG((TheCRCParameterCheck, "          Sorry no luck (not infantry), return false: i=%d, j=%d", i, j));
									return false;
								}
							}
						}
					}
				}
			}
			else
			{
				CHECKDEST_LOG((TheCRCParameterCheck, "          OFF THE MAP, return false: i=%d, j=%d", i, j));
				return false;
			}
		}
	}
	return true;
}

inline __declspec(noinline) Int Pathfinder::rva003E6EE0(PathfindCell *parentCell, PathfindCell *goalCell, const LocomotorSet &locomotorSet,
	Bool isHuman, Bool centerInCell, Int radius, const ICoord2D &startCellNdx, const Object *obj, Int attackDistance)
{
	ICoord2D newCellCoord;
	Bool canPathThroughUnits = false;
	if (obj->getAI())
		canPathThroughUnits = *((Bool *)obj->getAI() + 0x328);
	if (!m_isTunneling && !locomotorSet.isDownhillOnly() && goalCell)
	{
		ICoord2D start;
		ICoord2D &end = newCellCoord;
		setCell(start, parentCell->getXIndex(), parentCell->getYIndex());
		if ((*(Rva003E6EE0Points *)&m_bfme2470C).empty())
			setCell(end, goalCell->getXIndex(), goalCell->getYIndex());
		else
			setCell(end, (*(Rva003E6EE0Points *)&m_bfme2470C).back().m_pos.x, (*(Rva003E6EE0Points *)&m_bfme2470C).back().m_pos.y);
		if (!(start.x & 3) && !(start.y & 3))
		{
			iterateCellsAlongLine(start, end, (PathfindLayerEnum)parentCell->getLayer(),
				&Rva003DB820Context(this, (Rva003DB760Config *)&locomotorSet,
					centerInCell, radius, (Object *)obj, isHuman, (Int)goalCell,
					(*(Rva003E6EE0Points *)&m_bfme2470C).empty() ? attackDistance : 0));
		}
	}

	Int cellCount = 0;
	// expand search to neighboring orthogonal cells
	static Int deltaX[] = { 1, 0, -1, 0, 1, -1, -1, 1 };
	static Int deltaY[] = { 0, 1, 0, -1, 1, 1, -1, -1 };
	const Int numNeighbors = 8;
	const Int firstDiagonal = 4;
	PathfindCell *newCell;
	const Int adjacent[5] = { 0, 1, 2, 3, 0 };
	Bool neighborFlags[8];

	TCheckMovementInfo info;
	info.layer = parentCell->getLayer();
	info.centerInCell = centerInCell;
	info.radius = radius;
	info.options = 12;
	info.ignoreID = obj->getAI() ? obj->getAI()->getIgnoredObstacleID() : 0;
	info.considerTransient = true;
	{
		const Int priority = TMPL(obj)->m_layerPriority444;
		char flag = TMPL(obj)->m_flag4CC;
		Bool computer = obj->bfmeIsComputerControlled();
		info.movement = BfmeMovementPositionInfo(locomotorSet.getValidSurfaces(), flag, computer, priority);
	}

	for (Int i = 0; i < numNeighbors; i++)
	{
		neighborFlags[i] = false;
		// determine neighbor cell to try
		Int x = parentCell->getXIndex() + deltaX[i];
		Int y = parentCell->getYIndex() + deltaY[i];
		setCell(newCellCoord, x, y);

		// get the neighboring cell
		newCell = getCell6(parentCell->getLayer(), newCellCoord.x, newCellCoord.y);
		// check if cell is on the map
		if (newCell == 0)
			continue;

		// check if this neighbor cell is already on the open (waiting to be tried)
		// or closed (already tried) lists
		if (newCell->getClosed() || newCell->getOpen())
			continue;

		if (newCell->getLayer() != parentCell->getLayer() && !(info.movement.m_surfaces & 0x40)
			&& newCell->getLayer() != parentCell->getConnectLayer()
			&& newCell->getConnectLayer() != parentCell->getLayer()
			&& (parentCell->getConnectLayer() != 16 || newCell->getConnectLayer() != parentCell->getConnectLayer()))
			continue;

		if (isHuman)
		{
			// check if new cell is in logical map. (computer can move off logical map)
			if (newCellCoord.x < m_logicalExtent.lo.x) continue;
			if (newCellCoord.y < m_logicalExtent.lo.y) continue;
			if (newCellCoord.x > m_logicalExtent.hi.x) continue;
			if (newCellCoord.y > m_logicalExtent.hi.y) continue;
		}

		if (i >= firstDiagonal)
		{
			// make sure one of the adjacent sides is open.
			if (!neighborFlags[adjacent[i - 4]] && !neighborFlags[adjacent[i - 3]])
				continue;
		}

		// do the gravity check here
		if (locomotorSet.isDownhillOnly())
		{
			Coord3D fromPos;
			fromPos.x = parentCell->getXIndex() * 10;
			fromPos.y = parentCell->getYIndex() * 10;
			fromPos.z = TheTerrainLogic->getGroundHeight(fromPos.x, fromPos.y, 0);

			Coord3D toPos;
			toPos.x = newCellCoord.x * 10;
			toPos.y = newCellCoord.y * 10;
			toPos.z = TheTerrainLogic->getGroundHeight(toPos.x, toPos.y, 0);

			if (fromPos.z < toPos.z)
				continue;
		}

		Bool movementValid = bfmeStepD4F90(&info.movement, newCell);
		Bool tunnelingValid = false;
		if (m_isTunneling)
			tunnelingValid = newCell->getLayer() == parentCell->getLayer();

		Bool dozerHack = false;
		if (!movementValid)
		{
			if (obj->isKindOf(KINDOF_DOZER))
			{
				if (newCell->getType() == 4)
				{
					Object *obstacle = TheBfmeGameLogic->findObjectByID(newCell->getObstacleID());
					if (obstacle && obj->getRelationship(obstacle) != ENEMIES)
						dozerHack = true;
				}
			}
			if (!dozerHack && !tunnelingValid)
			{
				newCell->allocateInfo(&newCellCoord);
				newCell->putOnClosedList(&m_closedList);
				continue;
			}
		}
		if (!dozerHack)
			neighborFlags[i] = true;

		info.cell = newCellCoord;
		if (!bfmeStepE0930((Object *)obj, &info.cell, (ICoord2D *)&startCellNdx))
		{
			if (!tunnelingValid && !obj->isKindOf(KINDOF_HORDE))
			{
				newCell->allocateInfo(&newCellCoord);
				newCell->putOnClosedList(&m_closedList);
				continue;
			}
			++info.blockedCells;
		}
		else if (movementValid)
		{
			//Note to self - only turn off tunneling after check for movement.jba.
			m_isTunneling = false;
		}

		if (info.blockedCells > 0 && obj->isKindOf(KINDOF_HORDE))
		{
			Int savedRadius = info.radius;
			Bool savedCenter = info.centerInCell;
			info.radius = 1;
			info.centerInCell = true;
			Bool ok = bfmeStepE05B0_003E05B0((Object *)obj, &info.cell);
			info.radius = savedRadius;
			info.centerInCell = savedCenter;
			if (!ok)
				continue;
			++info.blockedCells;
		}

		if (!newCell->hasInfo())
			++cellCount;
		newCell->allocateInfo(&newCellCoord);

		UnsignedInt newCostSoFar = 0;
		PathfindCell *goal = goalCell;
		Int dx = goal ? abs(newCellCoord.x - goal->getXIndex()) : 3;
		Int dy = goal ? abs(newCellCoord.y - goal->getYIndex()) : 3;
		if (newCell->getType() == 2 && !newCell->getPinched())
		{
			Coord3D fromPos;
			fromPos.x = parentCell->getXIndex() * 10;
			fromPos.y = parentCell->getYIndex() * 10;
			fromPos.z = TheTerrainLogic->getGroundHeight(fromPos.x, fromPos.y, 0);

			Coord3D toPos;
			toPos.x = newCellCoord.x * 10;
			toPos.y = newCellCoord.y * 10;
			toPos.z = TheTerrainLogic->getGroundHeight(toPos.x, toPos.y, 0);

			if (fabs(fromPos.z - toPos.z) < 10.0f)
				newCostSoFar = 7 * 14;
		}
		else if (newCell->getPinched())
		{
			if (dx + dy > 3)
				newCostSoFar = 10;
		}
		newCell->setBlockedByAlly(false);
		if (info.allyFixedCount != 0)
		{
			newCostSoFar += 14;
			if (!canPathThroughUnits)
				newCell->setBlockedByAlly(true);
		}
		Int costRemaining = 0;
		if (goalCell)
		{
			costRemaining = rva003DB900(newCell, goalCell);
			if (attackDistance && info.allyGoal)
				newCostSoFar += 30;
		}
		if ((newCell->getLayer() == 1 || newCell->getLayer() >= 16)
			&& !m_zoneManager.bfmeNearAL(newCellCoord.x, newCellCoord.y)
			&& !newCell->getBit24())
			newCostSoFar += 1000;
		if (newCell->getType() == 4)
		{
			if (newCell->getObstacleID() != m_ignoreObstacleID)
				newCostSoFar += 1000;
		}
		newCostSoFar += info.blockedCells * 10;
		if (m_isTunneling && !bfmeStepD4F90(&info.movement, newCell))
			newCostSoFar += 100;
		if (newCell->getBit24())
			newCostSoFar >>= 1;
		newCostSoFar += newCell->costSoFar(parentCell);
		newCell->m_info->m_costSoFar = (UnsignedShort)newCostSoFar;
		// keep track of path we're building - point back to cell we moved here from
		newCell->setParentCell(parentCell);
		if (m_isTunneling)
			costRemaining = 0; // find the closest valid cell.
		newCell->m_info->m_totalCost = newCell->m_info->m_costSoFar + costRemaining;
		// insert newCell in the open list
		this->rva003D6400(newCell);
	}
	return cellCount;
}

// Zero Hour's Pathfinder::findAttackPath: finds a path to a cell from which
// the weapon reaches the victim. It first tries straight steps toward the
// target, then searches outward cell by cell. The name keeps the address,
// because no retail string or symbol names this function.
Path *Pathfinder::rva003F4190(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from,
	Object *victim, const Coord3D *victimPos, const Weapon *weapon, Bool skipQuick)
{
	if (!m_isMapReady)
		return 0;

	Bool isCrusher = (signed char)obj->getCrusherLevel() > 0;
	Int radius;
	Bool centerInCell;
	getRadiusAndCenter(obj, radius, centerInCell);

	Int priority = TMPL(obj)->m_layerPriority444;
	Bool flag = TMPL(obj)->m_flag4CC;
	Bool computer = obj->bfmeIsComputerControlled();
	BfmeMovementPositionInfo movement(locomotorSet.getValidSurfaces(), flag, computer, priority);

	Bool isHuman = true;
	if (obj->getControllingPlayer() && obj->getControllingPlayer()->m_playerType == 1)
		isHuman = false;

	if (skipQuick)
		goto noQuick;
	{
		Coord3D curPos = *obj->getPosition();
		Coord3D goalPos = victim ? *victim->getPosition() : *victimPos;
		Coord3D delta;
		delta.set(goalPos.x - curPos.x, goalPos.y - curPos.y, 0);
		delta.normalize();
		delta.x *= 10.0f;
		delta.y *= 10.0f;
		for (Int i = 1; i < 10; i++)
		{
			Coord3D testPos = curPos;
			Real step = (Real)i;
			testPos.x += delta.x * step * 0.5f;
			testPos.y += delta.y * step * 0.5f;
			ICoord2D cellNdx;
			worldToCell(&testPos, &cellNdx);
			if (isHuman && (cellNdx.x < m_logicalExtent.lo.x || cellNdx.y < m_logicalExtent.lo.y ||
				cellNdx.x > m_logicalExtent.hi.x || cellNdx.y > m_logicalExtent.hi.y))
				break;
			PathfindCell *aCell = getCell((PathfindLayerEnum)obj->getLayer(), cellNdx.x, cellNdx.y);
			if (!aCell)
				break;
			if (!bfmeStepD4F90(&movement, aCell))
				break;
			if (!bfmeWrapE6E90(obj, cellNdx.x, cellNdx.y, (PathfindLayerEnum)obj->getLayer(), radius, centerInCell))
				break;
			if (weapon->isGoalPosWithinAttackRange(obj, &testPos, victim, victimPos, 10.0f))
			{
				if (!isAttackViewBlockedByObstacle(obj, &testPos, victim, victimPos))
				{
					Path *path = new Path;
					path->prependNode(&testPos, (PathfindLayerEnum)obj->getLayer());
					path->prependNode(&curPos, (PathfindLayerEnum)obj->getLayer());
					path->getFirstNode()->setNextOptimized(path->getFirstNode()->getNext());
					if (TheWritableGlobalData->m_debugAI == 1)
						setDebugPath(path);
					return path;
				}
			}
		}
	}
	noQuick:;

	Coord3D goal = *victimPos;
	if (victim && (TMPL(victim)->m_flagsD8 & 0x200000))
		reinterpret_cast<Rva00027BC9Object *>(victim)->getPosition(&goal);

	m_bfme2470C.clear();
	m_zoneManager.bfmeClearAL();
	Path *hPat = rva003EEB90(
		isHuman, locomotorSet.getValidSurfaces(), obj, from, &goal, isCrusher, true);
	if (hPat)
	{
		hPat->Path::~Path();
		::operator delete(hPat);
	}
	else
		m_zoneManager.bfmeFillAL();

	Int cellCount = 0;
	Int attackDistance = (Int)weapon->getAttackDistance(obj, victim, victimPos) + 30;

	ICoord2D startCellNdx;
	Coord3D objPos = *obj->getPosition();
	if (centerInCell)
	{
		objPos.x += 5.0f;
		objPos.y += 5.0f;
	}
	worldToCell(&objPos, &startCellNdx);
	PathfindCell *parentCell = getClippedCellInline((PathfindLayerEnum)obj->getLayer(), &objPos);
	if (!parentCell)
		return 0;
	if (!obj->getAI())
		return 0;
	const PathfindCell *startCell = parentCell;
	parentCell->allocateInfo(&startCellNdx);
	parentCell->startPathfind(0);

	ICoord2D victimCellNdx;
	worldToCell(victim ? victim->getPosition() : victimPos, &victimCellNdx);
	PathfindCell *goalCell = getCellInline((PathfindLayerEnum)1, victimCellNdx.x, victimCellNdx.y);
	if (goalCell == 0)
		return 0;
	goalCell->allocateInfo(&victimCellNdx);
	addToOpenList(parentCell);

	PathfindCell *closestCell = 0;
	Int closestDistance = 9999999;
	Bool checkLOS = false;
	if (!victim)
		checkLOS = true;
	if (victim && !victim->isSignificantlyAboveTerrain())
		checkLOS = true;

	while ((parentCell = takeFirstOpen()) != 0)
	{
		Coord3D cellCenter;
		adjustCoordToCell(parentCell->getXIndex(), parentCell->getYIndex(), centerInCell, cellCenter, parentCell->getLayer());
		Int distance;
		if (!parentCell->getWaypoint() && weapon->isGoalPosWithinAttackRange(obj, &cellCenter, victim, victimPos, 10.0f) &&
			rva003DF580(obj, parentCell->getXIndex(), parentCell->getYIndex(), parentCell->getLayer(),
				radius, centerInCell, &distance, false))
		{
			Bool viewBlocked = false;
			if (checkLOS)
				viewBlocked = isAttackViewBlockedByObstacle(obj, &cellCenter, victim, victimPos);
			if (startCell == parentCell)
				viewBlocked = true;
			else
			{
				Coord3D cellPos;
				adjustCoordToCell(parentCell->getXIndex(), parentCell->getYIndex(), centerInCell, cellPos, parentCell->getLayer());
				Real dx = cellPos.x - objPos.x;
				Real dy = cellPos.y - objPos.y;
				if (dx * dx + dy * dy < 25.0f)
					viewBlocked = true;
			}
			if (!viewBlocked && distance > 1)
			{
				viewBlocked = true;
				if (distance < closestDistance)
				{
					closestCell = parentCell;
					closestDistance = distance;
				}
			}
			if (!viewBlocked)
			{
				parentCell->rva003F6C30(&m_closedList);
				if (obj->isKindOf(KINDOF_CAVALRY))
				{
					PathfindCell *lastBlocked = 0;
					PathfindCell *cur = parentCell;
					Int cellLimit = 12;
					do
					{
						if (--cellLimit < 0)
							break;

						Int x = (Int)(UnsignedShort)cur->m_info->m_pos.x;
						Int y = (Int)(UnsignedShort)cur->m_info->m_pos.y;
						UnsignedInt layer = (UnsignedInt)cur->m_bits >> 6;
						Rva003D54E0 info;
						info.x = x;
						info.centerInCell = centerInCell;
						AIUpdateInterface *ai = obj->getAI();
						info.y = y;
						layer &= 0x3f;
						info.layer = layer;
						info.radius = radius;
						info.considerTransient = false;
						info.m_14 = 1;
						info.m_18 = ai ? ai->getIgnoredObstacleID() : 0;
						PathfindCell *cell = getCell((PathfindLayerEnum)layer, x, info.y);
						Bool unitIdle = false;
						if (cell)
						{
							Object *unit = TheBfmeGameLogic->findObjectByID(cell->getPosUnit());
							if (unit && unit->getAI() && unit->getAI()->isIdle())
								unitIdle = true;
						}
						Bool checkMovement = bfmeStepE05B0(obj, (ICoord2D *)&info);
						Bool blockedByAllies = info.allyFixedCount != 0 || info.allyGoal;
						if (unitIdle)
							blockedByAllies = false;
						if (!checkMovement || blockedByAllies)
							lastBlocked = cur;
						cur = cur->getPreviousCell();
					} while (cur);

					if (lastBlocked)
					{
						parentCell = lastBlocked;
						if (lastBlocked->getParentCell())
							parentCell = (PathfindCell *)((Rva003D4CA0 *)lastBlocked)->get();
					}
				}
				Path *path = buildActualPath(obj, locomotorSet.getValidSurfaces(), obj->getPosition(), parentCell, centerInCell, false);
				if (goalCell->m_info && !goalCell->getClosed() && !goalCell->getOpen())
					goalCell->rva003F6F10();
				rva003D5FC0();
				return path;
			}
		}
		parentCell->rva003F6C30(&m_closedList);
		if (cellCount < 2500)
		{
			if (!skipQuick)
				rva003DAE40(parentCell, obj);
			cellCount += rva003E6EE0(parentCell, goalCell, locomotorSet, isHuman, centerInCell,
				radius, startCellNdx, obj, attackDistance);
		}
	}
	if (closestCell)
	{
		Path *path = buildActualPath(obj, locomotorSet.getValidSurfaces(), obj->getPosition(), closestCell, centerInCell, false);
		rva003D5FC0();
		return path;
	}
	m_isTunneling = false;
	if (goalCell->m_info && !goalCell->getClosed() && !((Rva003D49E0 *)goalCell)->get())
		goalCell->rva003F6F10();
	rva003D5FC0();
	return 0;
}
