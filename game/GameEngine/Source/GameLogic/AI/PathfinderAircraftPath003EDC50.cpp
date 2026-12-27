// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Pathfinder aircraft path at RVA 0x003EDC50: a straight two-point path at the destination's
// height, with up to 21 detours around tall buildings, linked without further optimization.
//
// The detour finder 0x003ECC70 has a visible body here. The compiler has to see that it keeps no
// address of the detour points: that decides the frame and the order of the node stores.

#include <math.h>
#pragma intrinsic(sqrt)
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"
#include "../../../../Libraries/Include/Lib/Coord2D.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

enum ObjectID
{
	INVALID_ID = 0
};

static __forceinline void setCoord(Coord3D &dest, Real x, Real y, Real z)
{
	dest.x = x;
	dest.y = y;
	dest.z = z;
}

enum LocomotorAppearance
{
	LOCO_WINGS = 3
};

extern "C" void __identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ")() throw(...);
// The BFME locomotor template uses the existing typed override-chain helper
// at ILT 0x000022BB; its one-level view is distinct from the Zero Hour
// Overridable spelling used by the shared headers.
class LocomotorOverridable
{
public:
	__forceinline LocomotorOverridable *friend_getFinalOverride()
	{
		union { void (*symbol)(); LocomotorOverridable * (LocomotorOverridable::*member)(); } call;
		call.symbol = &__identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ");
		return (this->*call.member)();
	}

	// The inline OVERRIDE access below advances one link before calling the
	// typed retail walker at 0x000022BB.
	void *m_head;
	LocomotorOverridable *m_nextOverride;
};

template <class T>
class OVERRIDE
{
public:
	const T *operator->(void) const
	{
		if (!m_overridable)
			return 0;
		LocomotorOverridable *next = m_overridable->m_nextOverride;
		if (next)
			return (const T *)next->friend_getFinalOverride();
		return (const T *)m_overridable;
	}

private:
	LocomotorOverridable *m_overridable;
};

// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Locomotor.h
class LocomotorTemplate : public LocomotorOverridable
{
private:
	unsigned char m_unreconstructed[0x68];

public:
	Int m_appearance;
};

class Locomotor
{
public:
	Int getAppearance(void) const
	{
		return m_template->m_appearance;
	}

private:
	void *m_head;
	OVERRIDE<LocomotorTemplate> m_template;
};

template <Int N>
class BfmeVirtualSlots : public BfmeVirtualSlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class BfmeVirtualSlots<0>
{
};

// getBuildingToNotPathAround is the 95th virtual slot (vtable +0x17c).
class AIUpdateInterface : public BfmeVirtualSlots<95>
{
public:
	virtual ObjectID getBuildingToNotPathAround(void) const = 0;

	Locomotor *getCurLocomotor(void) const
	{
		return m_curLocomotor;
	}

private:
	unsigned char m_unreconstructed[0x1c8];
	Locomotor *m_curLocomotor;
};

// Object's Thing prefix ends with the cached position at +0x38; the cached
// AI pointer used by this body is at +0x204.
class Object
{
public:
	const AIUpdateInterface *getAI(void) const
	{
		return m_ai;
	}

	const Coord3D *getPosition(void) const
	{
		return &m_position;
	}
	Real getBoundingCircleRadius(void) const { return m_boundingCircleRadius; }

private:
	void *m_head;
	void *m_template;
	unsigned char m_transform[0x30];
	Coord3D m_position;
	unsigned char m_unreconstructed[0xbc - 0x44];
	Real m_boundingCircleRadius;
	unsigned char m_unreconstructed2[0x204 - 0xc0];
	AIUpdateInterface *m_ai;
};

class PathNode
{
public:
	PathNode(const Coord3D *position, PathfindLayerEnum layer)
	{
		m_next = 0;
		m_previous = 0;
		m_nextOptimized = 0;
		setCoord(m_position, position->x, position->y, position->z);
		m_layer = layer;
		m_canOptimize = false;
		m_costSoFar = 0x7fffffff;
	}

	const Coord3D *getPosition(void) const { return &m_position; }
	void setPosition(const Coord3D *position) { m_position = *position; }

	PathNode *getNext(void) const
	{
		return m_next;
	}

	void append(PathNode *newNode)
	{
		m_next = newNode;
		if (newNode)
			newNode->m_previous = this;
	}

	void setNextOptimized(PathNode *node);

	PathNode *m_next;
	PathNode *m_previous;
	PathNode *m_nextOptimized;
	Coord3D m_position;
	PathfindLayerEnum m_layer;
	Bool m_canOptimize;
	Int m_costSoFar;
};

class __declspec(novtable) Path
{
public:
	Path();

	PathNode *getFirstNode(void) const
	{
		return m_path;
	}

	void prependNode(const Coord3D *position, PathfindLayerEnum layer);

	void markOptimized(void)
	{
		m_isOptimized = true;
	}

protected:
	virtual ~Path();

private:
	PathNode *m_path;
	PathNode *m_pathTail;
	Bool m_isOptimized;
	char m_tail[0x24 - 0x10];
};

class Object;
struct Rva003E3650Struct
{
	Object *m_found;
	Int m_ignoreID;
};

// The ledger keeps the clip test's owner opaque.
class Rva003DCBA0
{
	friend class Pathfinder;

protected:
	Bool circleClipsTallBuilding(const Coord3D *from, const Coord3D *to,
		Real circleRadius, ObjectID ignoreBuilding, Coord3D *adjustTo);
};

class Pathfinder
{
public:
	Path *getAircraftPathRva003EDC50(const Object *obj, const Coord3D *to);
	void setDebugPath(Path *debugpath);

	Bool rva003ECC70(const PathNode *curNode, PathNode *nextNode, Int ignoreBuilding,
		Coord3D *insertPos1, Coord3D *insertPos2, Coord3D *insertPos3);
	Int iterateCellsAlongLine(const Coord3D &start, const Coord3D &end, PathfindLayerEnum layer,
		Rva003E3650Struct *info);
};

class AI
{
public:
	Pathfinder *pathfinder(void) const
	{
		return m_pathfinder;
	}

private:
	unsigned char m_unreconstructed[0x0c];
	Pathfinder *m_pathfinder;
};

struct GlobalData
{
	unsigned char m_unreconstructed[0xa88];
	Int m_debugAI;
};

extern AI *TheAI;
extern "C" GlobalData *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define TheWritableGlobalData __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")

// Zero Hour's Coord2D arithmetic, inlined by retail.
struct Vector2D : public Coord2D
{
	Real length() const { return (Real)sqrt(x * x + y * y); }
	void normalize()
	{
		Real len = length();
		if (len != 0.0f)
		{
			Real inv = 1.0f / len;
			x *= inv;
			y *= inv;
		}
	}
};

// Zero Hour's computeNormalRadialOffset: the point beside obj, on the side the
// segment from..to already passes, radius away from its centre.
// ?rva003d60e0RadialOffset@@YAXABUCoord3D@@AAU1@0PAVObject@@M@Z present-unmatched
static void rva003d60e0RadialOffset(const Coord3D &from, Coord3D &insert, const Coord3D &to, Object *obj, Real radius)
{
	Real dx = to.x - from.x;
	Real dy = to.y - from.y;
	Coord3D objPos = *obj->getPosition();
	Real objDx = objPos.x - from.x;
	Real objDy = objPos.y - from.y;
	Real cross = dx * objDy - dy * objDx;
	Vector2D normal;
	if (cross > 0.0f)
	{
		normal.x = dy;
		normal.y = -dx;
	}
	else
	{
		normal.x = -dy;
		normal.y = dx;
	}
	normal.normalize();
	insert = *obj->getPosition();
	insert.x += normal.x * radius;
	insert.y += normal.y * radius;
}

// If the straight line between two nodes meets a tall building, either moves the
// next node or the start out of its radius, or returns the three detour points.
// ?rva003ECC70@Pathfinder@@QAE_NPBVPathNode@@PAV2@HPAUCoord3D@@22@Z present-unmatched
inline __declspec(noinline) Bool Pathfinder::rva003ECC70(const PathNode *curNode, PathNode *nextNode, Int ignoreBuilding,
	Coord3D *insertPos1, Coord3D *insertPos2, Coord3D *insertPos3)
{
	Rva003E3650Struct info;
	info.m_found = 0;
	info.m_ignoreID = ignoreBuilding;
	Coord3D fromPos = *curNode->getPosition();
	Coord3D toPos = *nextNode->getPosition();

	for (Int i = 0; i < 2; ++i)
	{
		Int ret = iterateCellsAlongLine(fromPos, toPos, (PathfindLayerEnum)1, &info);
		if (ret != 0 && info.m_found)
		{
			Coord3D bldgPos = *info.m_found->getPosition();
			Real radius = info.m_found->getBoundingCircleRadius() + 20.0f;
			Vector2D delta;
			delta.x = toPos.x - bldgPos.x;
			delta.y = toPos.y - bldgPos.y;
			if (delta.length() <= radius * 0.98)
			{
				if (delta.length() < 0.1)
					delta.x = 1.0f;
				delta.normalize();
				delta.x *= radius;
				delta.y *= radius;
				toPos.x = bldgPos.x + delta.x;
				toPos.y = bldgPos.y + delta.y;
				nextNode->setPosition(&toPos);
				continue;
			}
			delta.x = fromPos.x - bldgPos.x;
			delta.y = fromPos.y - bldgPos.y;
			if (delta.length() <= radius * 0.98)
			{
				if (delta.length() < 0.1)
					delta.x = 1.0f;
				delta.normalize();
				delta.x *= radius;
				delta.y *= radius;
				fromPos.x = bldgPos.x + delta.x;
				fromPos.y = bldgPos.y + delta.y;
			}
			rva003d60e0RadialOffset(fromPos, *insertPos2, toPos, info.m_found, radius);
			rva003d60e0RadialOffset(fromPos, *insertPos1, *insertPos2, info.m_found, radius);
			rva003d60e0RadialOffset(*insertPos2, *insertPos3, toPos, info.m_found, radius);
			return true;
		}
	}
	return false;
}

// ?getAircraftPathRva003EDC50@Pathfinder@@QAEPAVPath@@PBVObject@@PBUCoord3D@@@Z
Path *Pathfinder::getAircraftPathRva003EDC50(const Object *obj, const Coord3D *to)
{
	Path *thePath = new Path;
	const AIUpdateInterface *ai = obj->getAI();
	ObjectID avoidObject = INVALID_ID;
	if (ai)
		avoidObject = ai->getBuildingToNotPathAround();

	Bool checkClips = false;
	if (ai && ai->getCurLocomotor() && ai->getCurLocomotor()->getAppearance() == LOCO_WINGS)
		checkClips = true;

	Coord3D adjDest;
	adjDest.x = to->x;
	adjDest.y = to->y;
	adjDest.z = to->z;
	if (checkClips)
		((Rva003DCBA0 *)this)->circleClipsTallBuilding(obj->getPosition(), to, 100.0f, avoidObject, &adjDest);
	thePath->prependNode(&adjDest, LAYER_GROUND);
	{
		Coord3D pos;
		pos.x = obj->getPosition()->x;
		pos.y = obj->getPosition()->y;
		pos.z = to->z;
		thePath->prependNode(&pos, LAYER_GROUND);
	}

	Int limit = 20;
	PathNode *curNode;
	for (curNode = thePath->getFirstNode(); curNode && curNode->getNext(); )
	{
		Coord3D newPos1, newPos2, newPos3;
		if (rva003ECC70(curNode, curNode->getNext(), avoidObject,
			&newPos1, &newPos2, &newPos3))
		{
			curNode->append(new PathNode(&newPos3, LAYER_GROUND));
			curNode->append(new PathNode(&newPos2, LAYER_GROUND));
			curNode->append(new PathNode(&newPos1, LAYER_GROUND));
		}
		curNode = curNode->getNext();
		if (--limit < 0)
			break;
	}

	for (curNode = thePath->getFirstNode(); curNode && curNode->getNext(); curNode = curNode->getNext())
		curNode->setNextOptimized(curNode->getNext());
	thePath->markOptimized();
	if (TheWritableGlobalData->m_debugAI == 1)
		TheAI->pathfinder()->setDebugPath(thePath);
	return thePath;
}
