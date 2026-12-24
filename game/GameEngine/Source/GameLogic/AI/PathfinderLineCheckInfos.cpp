// cl: /DNDEBUG /MD
//
// Constructors of the records that Pathfinder's straight-line queries build on
// the stack and hand to iterateCellsAlongLine; the queries themselves are in
// PathfinderLineQueries.cpp.
//
//   0x003DB640, 226 bytes   lineBlocked
//   0x003E5640, 379 bytes   both isLinePassable
//   0x003E5A50, 232 bytes   lineClear
//
// Each record starts with the pathfinder and the object, carries a default
// initialised cell state, fills its own move check from the object's template
// and then copies that move check into the cell state. The template read is
// Zero Hour's Object::getTemplate() with its override lookup, and the move check
// is BFME 2's PathfindMoveCheck. The thunk table contradicts the record names
// used by the callers, so the records keep their addresses here.

#include "../../../Include/Common/ScalarTypes.h"

class Overridable
{
public:
	virtual ~Overridable();
	const Overridable *getFinalOverride() const;

	const Overridable *findFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	unsigned char m_pad008[0x0C8 - 0x008];
	UnsignedInt m_flagsC8;
	unsigned char m_pad0CC[0x0D4 - 0x0CC];
	UnsignedInt m_flagsD4;
	unsigned char m_pad0D8[0x444 - 0x0D8];
	Int m_slopeLimitIndex;
	unsigned char m_pad448[0x4CC - 0x448];
	bool m_canPathThroughGates;
};

class AIUpdateInterface
{
public:
	Int getIgnoredObstacleID();
};

class Object
{
public:
	bool bfmeIsComputerControlled() const;

	const ThingTemplate *getTemplate() const
	{
		if (!m_template)
			return 0;
		return (const ThingTemplate *)m_template->findFinalOverride();
	}
	AIUpdateInterface *getAI() const { return m_ai; }

	void *m_vtable;
	const ThingTemplate *m_template;
	unsigned char m_pad008[0x204 - 0x008];
	AIUpdateInterface *m_ai;
};

class Pathfinder
{
	friend class Rva003E5640Info;
	friend class Rva003E5A50Info;
protected:
	void getRadiusAndCenter(const Object *obj, Int &iRadius, bool &center);
};

struct PathfindMoveCheck
{
	void set(Int surfaces, bool cantPathThroughGates, bool computerControlled, Int maxSlopeGrade)
	{
		m_acceptableSurfaces = surfaces;
		m_cantPathThroughGates = cantPathThroughGates;
		m_computerControlled = computerControlled;
		m_maxSlopeGrade = maxSlopeGrade;
	}

	Int m_acceptableSurfaces;
	bool m_cantPathThroughGates;
	bool m_computerControlled;
	Int m_maxSlopeGrade;
};

struct LineCellState
{
	LineCellState()
		: m_unknown00(0), m_unknown04(0), m_unknown08(0), m_radius(0), m_centerInCell(false),
		m_unknown11(false), m_mode(0), m_ignoredObstacle(0)
	{
		m_moveCheck.m_acceptableSurfaces = 0;
		m_moveCheck.m_cantPathThroughGates = false;
		m_moveCheck.m_computerControlled = false;
		m_moveCheck.m_maxSlopeGrade = -1;
		m_unknown28 = 0;
		m_unknown2D = false;
		m_unknown2E = false;
		m_unknown2C = false;
		m_unknown30 = 0;
	}

	Int m_unknown00;
	Int m_unknown04;
	Int m_unknown08;
	Int m_radius;							// +0x0C
	bool m_centerInCell;					// +0x10
	bool m_unknown11;
	Int m_mode;								// +0x14
	Int m_ignoredObstacle;					// +0x18
	PathfindMoveCheck m_moveCheck;			// +0x1C
	Int m_unknown28;
	bool m_unknown2C;
	bool m_unknown2D;
	bool m_unknown2E;
	Int m_unknown30;
};

class Rva003DB640Info
{
public:
	Rva003DB640Info(Pathfinder *pathfinder, Object *obj, Int validSurfaces);

	struct CellPair
	{
		void set(Int first, Int second) { m_first = first; m_second = second; }

		Int m_first;
		Int m_second;
	};

	Pathfinder *m_pathfinder;
	Object *m_obj;
	LineCellState m_state;					// +0x08
	PathfindMoveCheck m_moveCheck;			// +0x3C
	CellPair m_unknown48;
};

// ??0Rva003DB640Info@@QAE@PAVPathfinder@@PAVObject@@H@Z
Rva003DB640Info::Rva003DB640Info(Pathfinder *pathfinder, Object *obj, Int validSurfaces)
	: m_pathfinder(pathfinder), m_obj(obj)
{
	Int slopeLimit = obj->getTemplate()->m_slopeLimitIndex;
	bool canPathThroughGates = obj->getTemplate()->m_canPathThroughGates;
	m_moveCheck.set(validSurfaces, !canPathThroughGates, obj->bfmeIsComputerControlled(), slopeLimit - 1);
	m_unknown48.set(0, 0);
	m_state.m_moveCheck = m_moveCheck;

	m_state.m_unknown11 = false;
	m_state.m_ignoredObstacle = 0;
	m_state.m_radius = 0;
	m_state.m_mode = 12;
	m_state.m_centerInCell = true;
}

class Rva003E5640Info
{
public:
	Rva003E5640Info(Pathfinder *pathfinder, Object *obj, Int validSurfaces,
		bool considerTransient, bool isCrusher, bool restrictSurfaces, bool allowPinched);

	Pathfinder *m_pathfinder;
	Object *m_obj;
	bool m_isCrusher;
	LineCellState m_state;					// +0x0C
	Int m_unknown40[2];
	PathfindMoveCheck m_moveCheck;			// +0x48
	bool m_allowPinched;
	bool m_unknown55;
};

// ??0Rva003E5640Info@@QAE@PAVPathfinder@@PAVObject@@H_N222@Z
Rva003E5640Info::Rva003E5640Info(Pathfinder *pathfinder, Object *obj, Int validSurfaces,
	bool considerTransient, bool isCrusher, bool restrictSurfaces, bool allowPinched)
	: m_pathfinder(pathfinder), m_obj(obj), m_isCrusher(isCrusher)
{
	Int slopeLimit = obj->getTemplate()->m_slopeLimitIndex;
	bool canPathThroughGates = obj->getTemplate()->m_canPathThroughGates;
	m_moveCheck.set(validSurfaces, !canPathThroughGates, obj->bfmeIsComputerControlled(), slopeLimit - 1);
	m_allowPinched = allowPinched;
	m_unknown55 = false;
	m_state.m_moveCheck = m_moveCheck;

	m_state.m_unknown11 = considerTransient;
	m_state.m_mode = 13;
	if (!(restrictSurfaces && (obj->getTemplate()->m_flagsC8 & 0x800) != 0))
		m_state.m_mode = 15;
	m_state.m_ignoredObstacle = m_obj->getAI() ? m_obj->getAI()->getIgnoredObstacleID() : 0;

	Object *checkedObj = m_obj;
	if (checkedObj->getTemplate()->m_flagsD4 & 0x1000)
	{
		m_state.m_radius = 1;
		m_state.m_centerInCell = true;
	}
	else
		m_pathfinder->getRadiusAndCenter(checkedObj, m_state.m_radius, m_state.m_centerInCell);
}

class Rva003E5A50Info
{
public:
	Rva003E5A50Info(Pathfinder *pathfinder, Object *obj, Int validSurfaces);

	Pathfinder *m_pathfinder;
	Object *m_obj;
	LineCellState m_state;					// +0x08
	Int m_unknown3C[2];
	PathfindMoveCheck m_moveCheck;			// +0x44
	Int m_unknown50;
};

// ??0Rva003E5A50Info@@QAE@PAVPathfinder@@PAVObject@@H@Z
Rva003E5A50Info::Rva003E5A50Info(Pathfinder *pathfinder, Object *obj, Int validSurfaces)
	: m_pathfinder(pathfinder), m_obj(obj)
{
	Int slopeLimit = obj->getTemplate()->m_slopeLimitIndex;
	bool canPathThroughGates = obj->getTemplate()->m_canPathThroughGates;
	m_moveCheck.set(validSurfaces, !canPathThroughGates, obj->bfmeIsComputerControlled(), slopeLimit - 1);
	m_state.m_moveCheck = m_moveCheck;

	m_unknown50 = 0;
	m_state.m_unknown11 = false;
	m_state.m_mode = 12;
	m_pathfinder->getRadiusAndCenter(m_obj, m_state.m_radius, m_state.m_centerInCell);
}
