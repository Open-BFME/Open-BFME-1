// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// AIUpdateInterface::computePath, retail 0x00274E30, 3472 bytes.
//
// Finds a path to a destination. A path through a portal is kept, a flying
// unit or a move off the map gets a straight line, and so does a move whose
// straight line is passable. Everything else asks the path services for a
// path, then for the closest path when there is none. With a new path the unit
// may ask allies to move out of the way; stuck without one, it stops where it
// stands and tries again in five frames.
//
// Zero Hour's method with BFME's additions and its desync traces. The statement
// order follows the Open BFME 2 twin (AIUpdateInterface_computePath.cpp).
// BFME 1 differs: the path services take no retry flag, a layer from 2 to 15
// rules out the straight line, and the map test looks at the unit as well.
// The trace macros are plain blocks because a do while (0) around them changes
// which values retail keeps in registers. The name carries the address because
// retail's thunk table rejects the Zero Hour signature.
//
// getFinalOverride, isKindOf, test, testStatus and isInRegionNoZ are visible
// here as they were in retail's headers, which is what lets the log pointer
// stay in a register across those calls. Each has its own row elsewhere.
#include "ascii_string.h"
#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../Include/Common/Enums/PathfindLayerEnum.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

enum KindOfType
{
	KINDOF_1E = 0x1E,
	KINDOF_HORDE = 0x6C,
	KINDOF_7C = 0x7C,
	KINDOF_8A = 0x8A
};
enum CommandSourceType { CMD_FROM_AI = 2 };
enum UpdateSleepTime { UPDATE_SLEEP_NONE = 1 };
enum { LOCOMOTORSURFACE_AIR = 8 };
enum { INVALID_WAYPOINT_ID = 0x7FFFFFFF };
class Object;

struct Region3D
{
	__declspec(noinline) Bool isInRegionNoZ(const Coord3D *query) const
	{
		return lo.x < query->x && query->x < hi.x
			&& lo.y < query->y && query->y < hi.y;
	}

	Coord3D lo, hi;
};

template <int N> class VirtualSlots : public VirtualSlots<N - 1>
{
public:
	virtual void gap(char (*)[N]);
};
template <> class VirtualSlots<0>
{
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	unsigned char prefix[4];
	Overridable *m_nextOverride;				// +0x04
};
class ThingTemplate : public Overridable
{
public:
	const AsciiString &getName() const { return m_name; }
	Bool isKindOf(KindOfType kind) const { return (m_kindof[(UnsignedInt)kind >> 5] & (1 << ((UnsignedInt)kind & 31))) != 0; }

	unsigned char pad08[0x20 - 0x08];
	AsciiString m_name;							// +0x020
	unsigned char pad24[0xC8 - 0x24];
	UnsignedInt m_kindof[6];					// +0x0C8
	unsigned char m_pad0E0[0x4B1 - 0xE0];
	Bool m_crushAllies;							// +0x4B1
};

class BFMESelectionStatusBits
{
public:
	__declspec(noinline) Bool test(UnsignedInt bit) const { return (m_bits[bit >> 5] & (1u << (bit & 31))) != 0; }

	unsigned char m_pad000[0x110];
	UnsignedInt m_bits[1];						// +0x110
};
class Thing
{
public:
	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *tmpl = m_template;
		if (tmpl)
			tmpl = (const ThingTemplate *)tmpl->getFinalOverride();
		return tmpl;
	}
	__declspec(noinline) Bool isKindOf(KindOfType kind) const { return getTemplate()->isKindOf(kind); }
	const Coord3D *getPosition() const { return &m_position; }

	unsigned char prefix[4];
	const ThingTemplate *m_template;			// +0x04
	unsigned char pad08[0x38 - 0x08];
	Coord3D m_position;							// +0x38
	unsigned char pad44[0x74 - 0x44];
};
class Object : public Thing
{
public:
	Int getLayer() const;
	__declspec(noinline) Bool testStatus(Int status) const { return (m_status[(UnsignedInt)status >> 5] & (1 << (status & 31))) != 0; }
	unsigned char getCrushableLevel() const;
	Int getID() const { return m_id; }

	Int m_id;									// +0x74
	unsigned char pad78[0x90 - 0x78];
	UnsignedInt m_status[2];					// +0x90
};

class LocomotorSet
{
public:
	Int getValidSurfaces() const { return m_validSurfaces; }

	unsigned char prefix[0x10];
	Int m_validSurfaces;						// +0x10
	unsigned char m_pad14[4];
	AsciiString m_name;							// +0x18
	unsigned char m_pad1C[0x24 - 0x1C];
};
class Rva001B7200Locomotor
{
public:
	Bool isUltraAccurate() const { return (m_flags >> 6) & 1; }

	unsigned char prefix[0x40];
	UnsignedInt m_flags;						// +0x40
};
struct Rva001B7200PathPoint
{
	unsigned char prefix[0x20];
	Int m_waypointID;							// +0x20
};
typedef Rva001B7200PathPoint PathInfo;
class Path
{
public:
	void computePointOnPath(Object *obj, Rva001B7200Locomotor *locomotor, Rva001B7200PathPoint *out, Bool flag);
	void bfmeUpdateLastNode(const Coord3D *pos);
	void updateLastNode(const Coord3D *pos) { bfmeUpdateLastNode(pos); }
	Bool getBlockedByAlly() const { return m_blockedByAlly; }

	unsigned char prefix[0x0D];
	Bool m_blockedByAlly;						// +0x0D
};

class PathfindServicesInterface
{
public:
	virtual Path *findPath(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, const Coord3D *to) = 0;
	virtual Path *findClosestPath(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, Coord3D *to, Bool blocked, Real pathCostMultiplier, Bool moveAllies) = 0;
	virtual void slot02() = 0;
	virtual Path *patchPath(Object *obj, const LocomotorSet &locomotorSet, Path *originalPath, Bool blocked) = 0;
};

class Pathfinder
{
public:
	Int isLinePassable(Object *obj, Int surfaces, PathfindLayerEnum layer, const Coord3D *from, const Coord3D *to, Int blocked, Int allowPinched, Int flag);
	Bool validMovementPosition(Object *obj, PathfindLayerEnum layer, const LocomotorSet &locomotorSet, const Coord3D *pos)
	{
		return validMovementPosition(pos, layer, locomotorSet.getValidSurfaces(), obj);
	}
	Bool validMovementPosition(const Coord3D *pos, PathfindLayerEnum layer, UnsignedInt surfaces, Object *obj);
	void snapPosition(Object *obj, Coord3D *pos);
	Bool moveAlliesRva003EBA30(Object *obj, Path *path, Bool flag);
};
struct TAiData
{
	unsigned char prefix[0xB5];
	Bool m_hordesWaitForHordes;					// +0xB5
};
class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }
	const TAiData *getAiData() { return m_aiData; }

	unsigned char prefix[0x0C];
	Pathfinder *m_pathfinder;					// +0x0C
	unsigned char gap[4];
	TAiData *m_aiData;							// +0x14
};
class TerrainLogic : public VirtualSlots<12>
{
public:
	virtual void getMaximumPathfindExtent(Region3D *extent) const;

	PathfindLayerEnum getLayerForDestination(Object *obj, const Coord3D *pos);
};
class GameLogic
{
public:
	UnsignedInt getFrame() const { return m_frame; }

	unsigned char prefix[0x3C];
	UnsignedInt m_frame;						// +0x3C
};
extern AI *TheAI;
extern TerrainLogic *TheTerrainLogic;
extern GameLogic *TheGameLogic;
extern "C" unsigned char __identifier("?Glo012F0239@@3_NA");
#define g_012F0239 __identifier("?Glo012F0239@@3_NA")
extern "C" void *__identifier("?TheCRCParameterCheck@@3PAVCRCParameterCheck@@A");
#define g_012ED4FC __identifier("?TheCRCParameterCheck@@3PAVCRCParameterCheck@@A")
extern "C" void bfmeRetailCritterDesyncLog(void *file, const char *format, ...);

class State
{
public:
	unsigned char prefix[4];
	Int m_ID;									// +0x04
};
class StateMachine
{
public:
	Int getCurrentStateID() const { return m_currentState ? m_currentState->m_ID : 999999; }

	unsigned char prefix[0x1C];
	State *m_currentState;						// +0x1C
};
struct Rva0016A6D0Vec;
class Rva0016A6D0
{
public:
	void set(const Rva0016A6D0Vec *pos);
};

class UpdateModule : public VirtualSlots<117>
{
protected:
	UpdateSleepTime getWakeFrame() const;
	void setWakeFrame(Object *obj, UpdateSleepTime wakeDelay);
};
class AIUpdateInterface : public UpdateModule
{
public:
	virtual void setLocomotorGoalPositionOnPath();
	virtual void slot118();
	virtual void slot119();
	virtual void slot120();
	virtual void slot121();
	virtual void setLocomotorGoalNone();
	virtual Bool isDoingGroundMovement();

	Bool computePathRva00274E30(PathfindServicesInterface *services, Coord3D *destination);
	Bool computeQuickPath(const Coord3D *destination);
	void destroyPath();
	void setGoalPositionClipped(const Coord3D *pos, CommandSourceType source);
	Object *getObject() const { return m_object; }
	StateMachine *getStateMachine() const { return m_stateMachine; }
	Bool canComputeQuickPath() { return (m_locomotorSet.getValidSurfaces() & LOCOMOTORSURFACE_AIR) && !isDoingGroundMovement(); }
	void setFinalPosition(const Coord3D *pos) { ((Rva0016A6D0 *)this)->set((const Rva0016A6D0Vec *)pos); }
	void setQueueForPathTime(Int frames)
	{
		if (frames >= 0 && getWakeFrame() > (UpdateSleepTime)frames)
		{
			if (!m_isInUpdate)
				setWakeFrame(getObject(), (UpdateSleepTime)frames);
		}
		m_queueForPathFrame = frames ? TheGameLogic->getFrame() + frames : 0;
	}

	unsigned char m_pad004[0x08 - 0x04];
	Object *m_object;							// +0x008
	unsigned char m_pad00C[0x30 - 0x0C];
	StateMachine *m_stateMachine;				// +0x030
	unsigned char m_pad034[0x140 - 0x34];
	Path *m_path;								// +0x140
	unsigned char m_pad144[0x160 - 0x144];
	UnsignedInt m_pathTimestamp;				// +0x160
	unsigned char m_pad164[0x16C - 0x164];
	Int m_blockedFrames;						// +0x16C
	unsigned char m_pad170[0x17C - 0x170];
	UnsignedInt m_queueForPathFrame;			// +0x17C
	unsigned char m_pad180[0x1A8 - 0x180];
	LocomotorSet m_locomotorSet;				// +0x1A8
	Rva001B7200Locomotor *m_curLocomotor;		// +0x1CC
	unsigned char m_pad1D0[0x320 - 0x1D0];
	Bool m_isFinalGoal;							// +0x320
	unsigned char m_pad321[0x325 - 0x321];
	Bool m_isBlocked;							// +0x325
	Bool m_isBlockedAndStuck;					// +0x326
	unsigned char m_pad327;
	Bool m_canPathThrough;						// +0x328
	unsigned char m_pad329[0x32E - 0x329];
	Bool m_retryPath;							// +0x32E
	unsigned char m_pad32F;
	Bool m_isInUpdate;							// +0x330
};

#define LOG(text) bfmeRetailCritterDesyncLog(g_012ED4FC, text)
#define CRITTER_TRACE(text) \
	if (g_012F0239 && g_012ED4FC) { LOG(text); }
#define CRITTER_DETAIL() \
	{ if (g_012ED4FC) bfmeRetailCritterDesyncLog(g_012ED4FC, "m_path=%s, m_locomotorSet=%s, destination=%g,%g,%g", \
		m_path ? "VALID" : "NULL", m_locomotorSet.m_name.str(), destination->x, destination->y, destination->z); }
#define CRITTER_NEWDETAIL() \
	{ if (g_012ED4FC) bfmeRetailCritterDesyncLog(g_012ED4FC, "m_path=%s, theNewPath=%s, m_locomotorSet=%s, destination=%g,%g,%g", \
		m_path ? "VALID" : "NULL", theNewPath ? "VALID" : "NULL", m_locomotorSet.m_name.str(), destination->x, destination->y, destination->z); }
#define CRITTER_TRACEDETAIL(text) \
	if (g_012F0239 && g_012ED4FC) { LOG(text); CRITTER_DETAIL(); }
#define CRITTER_TRACENEW(text) \
	if (g_012F0239 && g_012ED4FC) { LOG(text); CRITTER_NEWDETAIL(); }

static inline Bool isSpecialLayer(Int layer)
{
	return layer >= 2 && layer <= 15;
}
static inline Bool isInside(const Region3D &region, const Coord3D *query)
{
	return region.lo.x < query->x && query->x < region.hi.x
		&& region.lo.y < query->y && query->y < region.hi.y;
}

Bool AIUpdateInterface::computePathRva00274E30(PathfindServicesInterface *services, Coord3D *destination)
{
	CRITTER_TRACE("CritterDesync: ComputePath43");
	{
	Object *obj = getObject();
	if (g_012F0239)
	{
		if (g_012ED4FC)
			bfmeRetailCritterDesyncLog(g_012ED4FC, "CritterDesync:  Object %s(%d) called AIUpdateInterface::computePath()",
				obj->getTemplate()->getName().str(), obj->getID());
		CRITTER_DETAIL();
	}
	}

	if (m_path)
	{
		PathInfo point;
		m_path->computePointOnPath(getObject(), m_curLocomotor, &point, false);
		if (point.m_waypointID != INVALID_WAYPOINT_ID)
		{
			m_pathTimestamp = TheGameLogic->getFrame();
			m_blockedFrames = 0;
			m_isBlockedAndStuck = false;
			CRITTER_TRACEDETAIL("CritterDesync:  return true because of portal.");
			return true;
		}
	}

	if (!m_isBlockedAndStuck)
	{
		CRITTER_TRACEDETAIL("CritterDesync:  path destroyed.");
		destroyPath();
	}

	if (canComputeQuickPath())
	{
		if (computeQuickPath(destination))
		{
			CRITTER_TRACEDETAIL("CritterDesync:  computeQuickPath1 returned TRUE.");
			return true;
		}
		else
		{
			CRITTER_TRACEDETAIL("CritterDesync:  computeQuickPath1 returned FALSE.");
			return false;
		}
	}

	CRITTER_TRACEDETAIL("CritterDesync:  m_retryPath cleared.");
	m_retryPath = false;

	Region3D extent;
	TheTerrainLogic->getMaximumPathfindExtent(&extent);
	if (!isInside(extent, destination))
	{
		const Coord3D *position = getObject()->getPosition();
		Coord3D pos;
		pos.x = position->x;
		pos.y = position->y;
		pos.z = position->z;
		if (!extent.isInRegionNoZ(&pos))
		{
			if (computeQuickPath(destination))
			{
				CRITTER_TRACEDETAIL("CritterDesync:  computeQuickPath2 returned TRUE.");
				return true;
			}
			else
			{
				CRITTER_TRACEDETAIL("CritterDesync:  computeQuickPath2 returned FALSE.");
				return false;
			}
		}
	}

	if (getStateMachine()->getCurrentStateID() == 7 && m_canPathThrough)
	{
		Bool ok = computeQuickPath(destination);
		if (ok)
		{
			m_canPathThrough = false;
			setGoalPositionClipped(destination, CMD_FROM_AI);
			CRITTER_TRACEDETAIL("CritterDesync:  computeQuickPath3 returned TRUE.");
			return ok;
		}
	}

	Path *theNewPath = 0;
	CRITTER_NEWDETAIL();

	Coord3D originalDestination;
	originalDestination.x = destination->x;
	originalDestination.y = destination->y;
	originalDestination.z = destination->z;
	Int surfaces = m_locomotorSet.getValidSurfaces();
	Bool specialLayer = isSpecialLayer(getObject()->getLayer());
	if (!m_isFinalGoal && !specialLayer
		&& (char)TheAI->pathfinder()->isLinePassable(getObject(), surfaces, (PathfindLayerEnum)getObject()->getLayer(),
			getObject()->getPosition(), &originalDestination, 0, 1, 0))
	{
		if (computeQuickPath(destination))
		{
			CRITTER_TRACENEW("CritterDesync:  computeQuickPath4 returned TRUE.");
			return true;
		}
		else
		{
			CRITTER_TRACENEW("CritterDesync:  computeQuickPath4 returned FALSE.");
			return false;
		}
	}

	PathfindLayerEnum destinationLayer = TheTerrainLogic->getLayerForDestination(getObject(), destination);
	Bool valid = TheAI->pathfinder()->validMovementPosition(destination, destinationLayer, m_locomotorSet.getValidSurfaces(), getObject());
	if (!valid)
	{
		theNewPath = 0;
		CRITTER_TRACE("CritterDesync:  theNewPath = NULL;");
		if (g_012F0239)
		{
			CRITTER_NEWDETAIL();
		}
	}
	else if (m_isBlockedAndStuck)
	{
		Path *original = m_path;
		Object *owner = getObject();
		theNewPath = services->patchPath(owner, m_locomotorSet, original, m_isBlockedAndStuck);
		CRITTER_TRACENEW("CritterDesync:  m_isBlockedAndStuck check.");
	}
	else
	{
		theNewPath = services->findPath(getObject(), m_locomotorSet, getObject()->getPosition(), destination);
		// This one trace tests the log a second time around the details.
		if (g_012F0239 && g_012ED4FC)
		{
			bfmeRetailCritterDesyncLog(g_012ED4FC, "CritterDesync:  m_isBlockedAndStuck failed check.");
			if (g_012ED4FC)
				CRITTER_NEWDETAIL();
		}
	}

	if (theNewPath == 0 && m_path == 0)
	{
		theNewPath = services->findClosestPath(getObject(), m_locomotorSet, getObject()->getPosition(), destination, m_isBlockedAndStuck, 0.0f, false);
		CRITTER_TRACENEW("CritterDesync:  m_retryPath set.");
		m_retryPath = true;
	}

	if (theNewPath)
	{
		CRITTER_TRACE("CritterDesync:  There is a theNewPath");
		destroyPath();
		m_path = theNewPath;
		if (m_curLocomotor && m_curLocomotor->isUltraAccurate())
		{
			theNewPath->updateLastNode(&originalDestination);
			CRITTER_TRACE("CritterDesync:  bblah1");
		}
		setLocomotorGoalPositionOnPath();
		Bool moveAllies = m_path->getBlockedByAlly() && !getObject()->isKindOf(KINDOF_1E);
		if (getObject()->isKindOf(KINDOF_HORDE))
		{
			CRITTER_TRACE("CritterDesync:  bblah2");
			if (!TheAI->getAiData()->m_hordesWaitForHordes)
			{
				CRITTER_TRACE("CritterDesync:  bblah3");
				moveAllies = false;
			}
		}
		if (getObject()->getTemplate()->m_crushAllies || getObject()->isKindOf(KINDOF_7C))
		{
			CRITTER_TRACE("CritterDesync:  bblah4");
			moveAllies = true;
		}
		if (getObject()->isKindOf(KINDOF_8A))
		{
			CRITTER_TRACE("CritterDesync:  bblah5");
			moveAllies = false;
		}
		Object *obj = getObject();
		if (!(obj->m_status[1] & 0x1000000) && !obj->testStatus(0x31) && !((const BFMESelectionStatusBits *)obj)->test(0x7C) && moveAllies)
		{
			CRITTER_TRACE("CritterDesync:  bblah6");
			Object *mover = getObject();
			TheAI->pathfinder()->moveAlliesRva003EBA30(mover, m_path, (signed char)mover->getCrushableLevel() >= 4);
		}
	}
	else
	{
		CRITTER_TRACE("CritterDesync:  There isn't a theNewPath");
		if (m_path && m_isBlockedAndStuck)
		{
			CRITTER_TRACE("CritterDesync:  bblah7");
			destroyPath();
			setQueueForPathTime(5);
			Coord3D goalPos = *getObject()->getPosition();
			TheAI->pathfinder()->snapPosition(getObject(), &goalPos);
			setFinalPosition(&goalPos);
			setLocomotorGoalNone();
			m_blockedFrames = 0;
			m_isBlocked = false;
			m_isBlockedAndStuck = false;
		}
	}

	m_pathTimestamp = TheGameLogic->getFrame();
	m_blockedFrames = 0;
	m_isBlockedAndStuck = false;
	if (m_path)
	{
		CRITTER_TRACE("CritterDesync:  Returning true because m_path");
		return true;
	}
	CRITTER_TRACE("CritterDesync:  Returning false because !m_path");
	return false;
}
