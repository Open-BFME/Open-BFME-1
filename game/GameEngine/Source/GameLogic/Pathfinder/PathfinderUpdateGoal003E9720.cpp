// cl: /DNDEBUG /MD /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWMath
//
// Pathfinder::updateGoal, retail 0x003E9720 (1305 bytes, ret 0x14).  Marks the cells
// under an object's new goal as its own: aircraft that adjust their destination take
// the aircraft goal, everything else the unit goal on the ground layer, on the bridge
// layer, or on both when the object touches a bridge end.
// The thunk table contradicts the plain name in this signature, so it keeps its address.
#include "coord.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
typedef unsigned int ObjectID;
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

extern const float g_bfmeDirectionWeight1285;
extern const float g_Rva010977E0;
extern const float g_rva01075350;
extern float g_Rva01095F98;
extern "C" __declspec(dllimport) double __cdecl floor(double);
class WWMath { public: static float Floor(float value); };
#define PATHFIND_CELL_SIZE_F 10.0f
#undef REAL_TO_INT_FLOOR
#define REAL_TO_INT_FLOOR(x) (fast_float2long_round(WWMath::Floor(x)))
enum KindOfType { KINDOF_BFME_108 = 108 };

class Overridable
{
public:
	Overridable *getFinalOverride( void );
	void *m_vtable;
	Overridable *m_nextOverride;
};
class ThingTemplate : public Overridable
{
public:
	ThingTemplate *getFinalOverride( void )
	{
		if (m_nextOverride == 0) return this;
		return (ThingTemplate *)m_nextOverride->getFinalOverride();
	}
	unsigned char m_pad08[0xc8 - 0x08];
	Int m_flagsC8;
	unsigned char m_padCC[0xd4 - 0xcc];
	Int m_flagsD4;
	unsigned char m_padD8[0x408 - 0xd8];
	Real m_level;
};

template <int N> class BfmeVirtualSlots : public BfmeVirtualSlots<N - 1> { public: virtual void unused(char (*)[N]) = 0; };
template <> class BfmeVirtualSlots<0> { };
class ContainModuleInterface : public BfmeVirtualSlots<64> { public: virtual UnsignedInt getCount(Int) = 0; };
class AIUpdateInterface : public BfmeVirtualSlots<123>
{
public:
	virtual Bool isDoingGroundMovement() const = 0;
	Bool isAircraftThatAdjustsDestination() const;
};
class Thing { public: Bool isKindOf(KindOfType kind) const; void *m_vtable; ThingTemplate *m_template; };
class Object : public Thing
{
public:
	ThingTemplate *getTemplate(void) const { return m_template; }
	ThingTemplate *getFinal(void) const { if (!m_template) return 0; if (m_template->m_nextOverride) return (ThingTemplate *)m_template->m_nextOverride->getFinalOverride(); return m_template; }
	ObjectID getID(void) const { return m_id; }
	AIUpdateInterface *getAIUpdateInterface(void) const { return m_ai; }
	const ICoord2D *getPathfindGoalCell(void) const { return &m_goal; }
	const ICoord2D *getCurPathfindCell(void) const { return &m_cur; }
	void setPathfindGoalCell(const ICoord2D &cell) { m_goal = cell; }
	void setDestinationLayer(PathfindLayerEnum layer);
	unsigned char m_pad08[0x74 - 0x08];
	ObjectID m_id;
	unsigned char m_pad78[0x9c - 0x78];
	ICoord2D m_goal;
	ICoord2D m_cur;
	unsigned char m_padAC[0xbc - 0xac];
	Real m_boundingCircleRadius;
	unsigned char m_padC0[0x1fc - 0xc0];
	ContainModuleInterface *m_contain;
	void *m_body;
	AIUpdateInterface *m_ai;
	unsigned char m_pad208[0x344 - 0x208];
	unsigned char m_privateStatus;
};
class PathfindCellInfo { public: unsigned char m_pad00[0x14]; ObjectID m_goalUnitID; ObjectID m_posUnitID; };
class PathfindCell
{
public:
	ObjectID getGoalUnit(void) const { return m_info ? m_info->m_goalUnitID : 0; }
	ObjectID getPosUnit(void) const { return m_info ? m_info->m_posUnitID : 0; }
	void setGoalAircraft(ObjectID unitID, const ICoord2D &pos);
	void setGoalUnit(ObjectID unitID, const ICoord2D &pos);
	void setPosUnit(ObjectID unitID, const ICoord2D &pos);
	PathfindCellInfo *m_info;
	unsigned char m_pad04[8];
	unsigned int m_packed;
};
class TerrainLogic : public BfmeVirtualSlots<41> { public: virtual Bool objectInteractsWithBridgeEnd(Object *obj, Int layer) const = 0; };
extern TerrainLogic *TheTerrainLogic;
static __forceinline void setAircraftCell(PathfindCell *cell, Object *obj, Int i, Int j, ICoord2D &cellNdx);
class Pathfinder
{
public:
	void updateGoal003E9720(Object *obj, const Coord3D *newGoalPos, PathfindLayerEnum layer, const char *file, Int line);
	__forceinline void updateAircraftGoal(Object *obj, const Coord3D *newGoalPos, AIUpdateInterface *ai)
	{
		if (!ai) return;
		if (!ai->isAircraftThatAdjustsDestination())
			return;
		ICoord2D goalCell = *obj->getPathfindGoalCell();
		Bool centerInCell;
		Int radius;
		ICoord2D newCell;
		getRadiusAndCenter(obj, radius, centerInCell);
		Int numCellsAbove = radius;
		if (centerInCell) numCellsAbove++;
		if (centerInCell) {
			newCell.x = REAL_TO_INT_FLOOR(newGoalPos->x/PATHFIND_CELL_SIZE_F);
			newCell.y = REAL_TO_INT_FLOOR(newGoalPos->y/PATHFIND_CELL_SIZE_F);
		} else {
			newCell.x = REAL_TO_INT_FLOOR(0.5f+newGoalPos->x/PATHFIND_CELL_SIZE_F);
			newCell.y = REAL_TO_INT_FLOOR(0.5f+newGoalPos->y/PATHFIND_CELL_SIZE_F);
		}
		if (newCell.x==goalCell.x && newCell.y == goalCell.y)
			return;
		obj->setPathfindGoalCell(newCell);
		Int i,j;
		ICoord2D cellNdx;
		for (i=newCell.x-radius; i<newCell.x+numCellsAbove; i++) {
			for (j=newCell.y-radius; j<newCell.y+numCellsAbove; j++) {
				setAircraftCell(getGroundCell(i, j), obj, i, j, cellNdx);
			}
		}
	}
	PathfindCell *getCell(PathfindLayerEnum layer, Int cellX, Int cellY);
	void removeGoal(Object *obj);
	PathfindCell *getGroundCell(Int cellX, Int cellY)
	{
		if (cellX >= m_extentLoX && cellX <= m_extentHiX &&
			cellY >= m_extentLoY && cellY <= m_extentHiY)
			return &m_map[cellX][cellY];
		return 0;
	}
protected:
	void getRadiusAndCenter(const Object *object, Int &radius, Bool &centerInCell);
	unsigned char m_pad00[0x10];
	PathfindCell **m_map;
	Int m_extentLoX;
	Int m_extentLoY;
	Int m_extentHiX;
	Int m_extentHiY;
};
#define FL2(x) (fast_float2long_round((Real)floor((double)(x))))
inline __declspec(noinline) void Pathfinder::getRadiusAndCenter(
	const Object *object, Int &radius, Bool &centerInCell )
{
	Real diameter;
	Int maxRadius = 2;
	ThingTemplate *t1 = object->getTemplate();
	if ((t1 == 0 ? t1 : t1->getFinalOverride())->m_flagsC8 & 0x400) {
		maxRadius = 4;
	} else {
		ThingTemplate *t2 = object->getTemplate();
		if ((t2 == 0 ? t2 : t2->getFinalOverride())->m_flagsD4 & 0x1000) {
			maxRadius = 4;
		}
	}

	diameter = object->m_boundingCircleRadius * 2.0f;
	if (diameter > g_bfmeDirectionWeight1285 && diameter < g_Rva010977E0) {
		diameter = 20.0f;
	}

	if ((object->getTemplate() == 0 ? object->getTemplate() :
		object->getTemplate()->getFinalOverride())->m_level > g_rva01075350) {
		diameter = (object->getTemplate() == 0 ? object->getTemplate() :
		object->getTemplate()->getFinalOverride())->m_level;
	}

	radius = FL2( diameter / 10.0f + g_Rva01095F98 );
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

static __forceinline void setCell(PathfindCell *cell, ObjectID id, Int i, Int j, Bool samePos, ICoord2D &cellNdx)
{
	if (cell) {
		ObjectID goal = cell->getGoalUnit();
		ObjectID pos = cell->getPosUnit();
		if (goal != pos || goal == 0) {
			cellNdx.x = i;
			cellNdx.y = j;
			cell->setGoalUnit(id, cellNdx);
			if (samePos && id != cell->getPosUnit())
				cell->setPosUnit(id, cellNdx);
		}
	}
}
// The barrier keeps retail's null test on the lookup's "outside the map" arm; without
// it VC7.1 jumps from there straight past the test.
static __forceinline void setGroundCell(PathfindCell *cell, ObjectID id, Int i, Int j, Bool samePos, ICoord2D &cellNdx)
{
	_ReadWriteBarrier();
	setCell(cell, id, i, j, samePos, cellNdx);
}
static __forceinline void setAircraftCell(PathfindCell *cell, Object *obj, Int i, Int j, ICoord2D &cellNdx)
{
	if (cell) {
		cellNdx.x = i;
		cellNdx.y = j;
		cell->setGoalAircraft(obj->getID(), cellNdx);
	}
}

void Pathfinder::updateGoal003E9720(Object *obj, const Coord3D *newGoalPos, PathfindLayerEnum layer, const char *file, Int line)
{
	if (obj->m_privateStatus & 1)
		return;
	if (obj->getFinal()->m_flagsD4 & 0x1000) {
		ContainModuleInterface *contain = obj->m_contain;
		if (contain && contain->getCount(0) < 2)
			return;
	}
	if (obj->getFinal()->m_flagsC8 & 4)
		return;
	AIUpdateInterface *ai = obj->getAIUpdateInterface();
	if (!ai) return;
	if (!ai->isDoingGroundMovement()) {
		updateAircraftGoal(obj, newGoalPos, ai);
		return;
	}
	Bool doGround=false;
	Bool doLayer=false;
	if (layer==LAYER_GROUND || layer >= 16) {
		doGround = true;
	} else {
		doLayer = true;
		if (TheTerrainLogic->objectInteractsWithBridgeEnd(obj, layer))
			doGround = true;
	}
	ObjectID id = obj->getID();
	Bool centerInCell;
	Int radius;
	ICoord2D newCell;
	getRadiusAndCenter(obj, radius, centerInCell);
	Int numCellsAbove = radius;
	if (centerInCell) numCellsAbove++;
	if (centerInCell) {
		newCell.x = REAL_TO_INT_FLOOR(newGoalPos->x/PATHFIND_CELL_SIZE_F);
		newCell.y = REAL_TO_INT_FLOOR(newGoalPos->y/PATHFIND_CELL_SIZE_F);
	} else {
		newCell.x = REAL_TO_INT_FLOOR(0.5f+newGoalPos->x/PATHFIND_CELL_SIZE_F);
		newCell.y = REAL_TO_INT_FLOOR(0.5f+newGoalPos->y/PATHFIND_CELL_SIZE_F);
	}
	removeGoal(obj);
	obj->setDestinationLayer(layer);
	obj->setPathfindGoalCell(newCell);
	ICoord2D posCell = *obj->getCurPathfindCell();
	Bool samePos = newCell.x == posCell.x && newCell.y == posCell.y;
	if (obj->isKindOf(KINDOF_BFME_108))
		samePos = false;
	Int i,j;
	ICoord2D cellNdx;
	for (i=newCell.x-radius; i<newCell.x+numCellsAbove; i++) {
		for (j=newCell.y-radius; j<newCell.y+numCellsAbove; j++) {
			if (doLayer)
				setCell(getCell(layer, i, j), id, i, j, samePos, cellNdx);
			if (doGround)
				setGroundCell(getGroundCell(i, j), id, i, j, samePos, cellNdx);
		}
	}
}
