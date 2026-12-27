// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIGroup::computeIndividualDestination, retail 0x00154CE0,
// 428 bytes.
//
// The body follows the reference AIGroup implementation. BFME adds an object
// argument to getLayerForDestination and keeps a fast path for non-ground
// template layers. The object offsets come from the retail field accesses.

#include <math.h>

typedef unsigned char Bool;
#include "../../../Include/Common/ScalarTypes/Real.h"

struct AIGroupOffset2D
{
	Real x;
	Real y;

	Real length(void) const
	{
		return (Real)sqrt(x * x + y * y);
	}

	void normalize(void)
	{
		Real len = length();
		if (len != 0.0f)
		{
			x /= len;
			y /= len;
		}
	}
};

#include "../../../../Libraries/Include/Lib/Coord3D.h"

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"




class Object;

class Overridable
{
public:
	const Overridable *getFinalOverride(void) const;

	unsigned char m_unreconstructed_000[4];
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	unsigned char m_unreconstructed_008[0xd4 - 0x08];
	unsigned int m_flags;
};

class LocomotorSet
{
};

template <int N>
class BfmeVirtualSlots : public BfmeVirtualSlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class BfmeVirtualSlots<0>
{
};

class AIUpdateInterface : public BfmeVirtualSlots<123>
{
public:
	virtual Bool isDoingGroundMovement(void) const = 0;

	LocomotorSet *getLocomotorSet(void)
	{
		return &m_locomotorSet;
	}

private:
	unsigned char m_unreconstructed_004[0x1a8 - 0x04];
	LocomotorSet m_locomotorSet;
};

class TerrainLogic
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual Real getLayerHeight(Real x, Real y, PathfindLayerEnum layer,
		Coord3D *normal, Bool clip) const;

	PathfindLayerEnum getLayerForDestination(Object *object,
		const Coord3D *position);
};

extern TerrainLogic *TheTerrainLogic;

// Retail ILT thunk at 0x000294E2 reached from AIGroup::computeIndividualDestination.
extern "C" void __identifier("?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@W4PathfindLayerEnum@@PBDH@Z")() throw(...);

extern "C" void __identifier("?adjustDestination@Pathfinder@@QAE_NPAVObject@@ABVLocomotorSet@@PAVCoord3D@@PBV4@@Z")(void);

class Pathfinder
{
public:
	// The matched definition (PathfinderAdjustDestination003F6090.cpp) class-keys
	// Coord3D as BFME does; this unit keys it as a struct, so the call names the
	// defined symbol directly.
	bool adjustDestination(Object *object, const LocomotorSet &locomotorSet,
		Coord3D *destination, const Coord3D *groupDestination)
	{
		typedef bool (Pathfinder::*Call)(Object *, const LocomotorSet &, Coord3D *,
			const Coord3D *);
		union { void (*raw)(); Call member; } call;
		call.raw = __identifier("?adjustDestination@Pathfinder@@QAE_NPAVObject@@ABVLocomotorSet@@PAVCoord3D@@PBV4@@Z");
		return (this->*call.member)(object, locomotorSet, destination, groupDestination);
	}
};

class AI
{
public:
	Pathfinder *pathfinder(void)
	{
		return m_pathfinder;
	}

private:
	unsigned char m_unreconstructed_000[0x0c];
	Pathfinder *m_pathfinder;
};

extern AI *TheAI;

class Object
{
public:
	const ThingTemplate *getTemplate(void) const
	{
		const ThingTemplate *tmpl = m_template;
		if (tmpl == 0)
			return 0;
		if (tmpl->m_nextOverride)
			tmpl = (const ThingTemplate *)tmpl->m_nextOverride->getFinalOverride();
		return tmpl;
	}

	const Coord3D *getPosition(void) const
	{
		return &m_position;
	}

	AIUpdateInterface *getAIUpdateInterface(void)
	{
		return m_ai;
	}

	Real getBoundingCircleRadius(void) const
	{
		return m_boundingCircleRadius;
	}

	void getFormationOffset(AIGroupOffset2D *offset) const
	{
		*offset = m_formationOffset;
	}

private:
	unsigned char m_unreconstructed_000[0x04];
	ThingTemplate *m_template;
	unsigned char m_unreconstructed_008[0x38 - 0x08];
	Coord3D m_position;
	unsigned char m_unreconstructed_044[0xbc - 0x44];
	Real m_boundingCircleRadius;
	unsigned char m_unreconstructed_0c0[0x204 - 0xc0];
	AIUpdateInterface *m_ai;
	unsigned char m_unreconstructed_208[0x320 - 0x208];
	AIGroupOffset2D m_formationOffset;
};

class AIGroup
{
public:
	void computeIndividualDestination(Coord3D *individualDestination, const Coord3D *groupDestination,
		Object *object, const Coord3D *groupCenter, Bool isFormation);
};

// ?computeIndividualDestination@AIGroup@@QAEXPAUCoord3D@@PBU2@PAVObject@@1E@Z
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in AIGroupMoveToPosition.cpp.
inline __declspec(noinline) void AIGroup::computeIndividualDestination(Coord3D *individualDestination, const Coord3D *groupDestination,
	Object *object, const Coord3D *groupCenter, Bool isFormation)
{
	const unsigned int templateFlags = object->getTemplate()->m_flags;
	PathfindLayerEnum destinationLayer =
		TheTerrainLogic->getLayerForDestination(object, groupDestination);
	if ((templateFlags & 0x1000) != 0 && destinationLayer != LAYER_GROUND)
	{
		*individualDestination = *groupDestination;
		return;
	}

	AIGroupOffset2D groupOffset;
	const Coord3D *objectPosition = object->getPosition();
	if (isFormation)
	{
		object->getFormationOffset(&groupOffset);
	}
	else
	{
		groupOffset.x = objectPosition->x - groupCenter->x;
		groupOffset.y = objectPosition->y - groupCenter->y;
	}

	Real offsetLength = groupOffset.length();
	Real maxOffsetLength = 6.0f * object->getBoundingCircleRadius();
	if (offsetLength > maxOffsetLength)
		offsetLength = maxOffsetLength;
	groupOffset.normalize();
	groupOffset.x *= offsetLength;
	groupOffset.y *= offsetLength;

	individualDestination->x = groupDestination->x + groupOffset.x;
	individualDestination->y = groupDestination->y + groupOffset.y;
	individualDestination->z = TheTerrainLogic->getLayerHeight(
		individualDestination->x, individualDestination->y, destinationLayer, 0, true);

	AIUpdateInterface *aiUpdate = object->getAIUpdateInterface();
	if (aiUpdate && aiUpdate->isDoingGroundMovement())
	{
		Bool destinationAdjusted;
		if (isFormation)
			destinationAdjusted = TheAI->pathfinder()->adjustDestination(object,
				*aiUpdate->getLocomotorSet(), individualDestination, 0);
		else
			destinationAdjusted = TheAI->pathfinder()->adjustDestination(object,
				*aiUpdate->getLocomotorSet(), individualDestination, groupDestination);
		if (!destinationAdjusted)
			*individualDestination = *groupDestination;
		{
			// Retail routes this call through the ILT thunk at 0x000294E2.
			typedef void (Pathfinder::*Fn)(Object *, const Coord3D *, int,
				const char *, int);
			union { void (*fn)(); Fn call; } u = { __identifier("?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@W4PathfindLayerEnum@@PBDH@Z") };
			(TheAI->pathfinder()->*u.call)(object, individualDestination, 1,
				"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Ai\\AIGroup.cpp", 0x233);
		}
	}
}

// ?forceAIGroupComputeIndividualDestination@@YAPAXXZ absent-from-retail
void *forceAIGroupComputeIndividualDestination()
{
	void (AIGroup::*function)(Coord3D *individualDestination, const Coord3D *groupDestination,
	Object *object, const Coord3D *groupCenter, Bool isFormation) = &AIGroup::computeIndividualDestination;
	return *(void **)&function;
}
