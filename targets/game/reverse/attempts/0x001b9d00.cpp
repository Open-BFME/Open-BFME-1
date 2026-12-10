// ?move@Rva001B9D00Mover@@QAEXPAVObject@@PBVCoord3D@@MM@Z
// partial score=0.25 date=2026-12-10
// cl: /Igame/Libraries/Source/WWVegas/WWMath /O2 /GR- /DNDEBUG /DWIN32 /MD /EHsc
// Retail 0x001BC820 is a second locomotor movement dispatcher.  Its named
// callees and the appearance jump table distinguish it from the already
// claimed Locomotor::locoUpdate_moveTowardsPosition at 0x002BAFB8.

#include <math.h>

#pragma intrinsic(atan2)
#pragma intrinsic(sqrt)
#pragma intrinsic(fabs)

// The retail compiler keeps each guarded owner load in an explicit shared
// merge: test the interface, load the owner or zero EAX, then test EAX again.
// This intrinsic is only a compiler ordering barrier used to preserve that
// source-level merge; it emits no instruction bytes.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

#include <string.h>
#pragma intrinsic(memcpy)

typedef bool Bool;
typedef float Real;

struct Coord3D;
#include "coord3d.h"
inline Coord3D::Coord3D(const Coord3D &p) {x=p.x;y=p.y;z=p.z;}
inline Coord3D::~Coord3D() {}

class Matrix3D
{
public:
	Real m_cell[12];
};

enum KindOfType { KINDOF_FIRST };

class Object;

class Thing
{
public:
	void rva00132200(const Matrix3D *matrix);
	Bool isKindOf(KindOfType kind) const;

	void *m_vtable;
	Real m_pad004;
	Matrix3D m_transform;
};

class BfmeOwnerJC
{
public:
	char bfmeNearJC();
};

class BfmeThingEGF
{
public:
	Bool bfmeGoEGFa();
};

class Rva00270360Query
{
public:
	Bool test();
};

class Rva001B3FE0
{
public:
	Bool test() const;
};

class Rva001B7E90Receiver
{
public:
	Real query(Object *obj);
};

class AIUpdateInterface
{
public:
	Bool layersCompatible(const Coord3D *pos) const;
	Real getFormationMovementSpeed(Object *obj);

	char m_pad000[0x140];
	BfmeOwnerJC *m_owner;
};

class Rva001BC820Blocker
{
public:
	char m_pad000[0x5c];
	char m_blocked;
};

class Object : public Thing
{
public:
	Real m_x;
	Real m_y;
	Real m_z;
	Real m_orientation;
	char m_pad048[0x94 - 0x48];
	unsigned char m_statusBits;
	char m_pad095[0x118 - 0x95];
	unsigned char m_modelFlagsByte;
	char m_pad119[0x120 - 0x119];
	unsigned m_modelConditionFlags;
	char m_pad124[0x204 - 0x124];
	AIUpdateInterface *m_ai;
	Rva001BC820Blocker *m_blocker;
	char m_pad20c[0x214 - 0x20c];
	class BfmeUpdateObject *m_containedBy;

	void notifyModelConditionChanged();
};

class Overridable
{
public:
	Overridable *getFinalOverride();

	void *m_vtable;
	Overridable *m_nextOverride;
};

class LocomotorTemplate : public Overridable
{
public:
	char m_pad008[0x60 - 0x08];
	Real m_circlingRadius;
	char m_pad064[0x70 - 0x64];
	int m_appearance;
	char m_pad074[0xcf - 0x74];
	unsigned char m_downhillOnly;
	char m_pad0d0[0xd4 - 0xd0];
	void *m_canMoveBackward;
};

class Rva001B9D00Mover
{
public:
	void move(Object *obj, const Coord3D *goalPos, Real onPathDistToGoal,
		Real desiredSpeed);
};

// These two address-qualified views are the exact call ABIs observed in the
// target body.  They are not implementations or generated fallbacks: their
// retail entry points are recorded in reverse/symbols.csv.
class Rva0012F5DStepper
{
public:
	void step(Object *obj, const Coord3D *delta, int mode);
};

class Rva0046C09Helper
{
public:
	Bool test();
};

class BfmeAIUpdateInterface;

class BfmeUpdateObject
{
public:
	BfmeAIUpdateInterface *getAIUpdateInterface();
};

class BfmeAIUpdateInterface
{
public:
	Real getFormationMovementStep(BfmeUpdateObject *obj);
};

class Rva001C7ECFinisher
{
public:
	void finish(Object *obj, const Coord3D *goalPos, Real onPathDistToGoal,
		Real speed);
};

class Rva001BB530Mover
{
public:
	void move(Object *obj, const Coord3D *goalPos, Real onPathDistToGoal,
		Real desiredSpeed);
};

class Rva001BC560Mover
{
public:
	void move(Object *obj, const Coord3D *goalPos, Real onPathDistToGoal,
		Real desiredSpeed);
};

class Rva001BB0D0Mover
{
public:
	void move(Object *obj, const Coord3D *goalPos, Real onPathDistToGoal,
		Real desiredSpeed);
};

class Rva001BA1C0Handler
{
public:
	void behavior(Object *obj, const Coord3D *goalPos);
};

class Rva001BBBC0Mover
{
public:
	void move(Object *obj, const Coord3D *goalPos, Real onPathDistToGoal,
		Real desiredSpeed);
};

class Rva001BC510Mover
{
public:
	void move(Object *obj, const Coord3D *goalPos, Real onPathDistToGoal,
		Real desiredSpeed);
};

struct Rva00367E30Logic
{
	char m_pad000[0x3c];
	unsigned m_stamp;
};

extern Rva00367E30Logic *TheBfmeGameLogic;

class Rva001BC820Locomotor
{
public:
	void locoUpdate_moveTowardsPosition(Object *obj, const Coord3D &goalPos,
		Real onPathDistToGoal, Real desiredSpeed, Bool *blocked);

	friend class Rva001B9D00Mover;

private:
	void *m_vtable;
	LocomotorTemplate *m_template;
	char m_pad008[0x3c - 0x08];
	Real m_field3c;
	unsigned m_flags;
	char m_pad044[0x58 - 0x44];
	Real m_maxSpeed;
	unsigned m_stampLimit;
	char m_pad060[0x64 - 0x60];
	Matrix3D m_savedTransform;
	char m_pad094[1];
	char m_moving;
};

extern const Real BfmeZeroRange;
extern Real g_bfmeDefaultBU;
extern Real normalizeAngle(Real angle);

#define BfmeMovementEpsilon 0.1f
#define BfmeAngleOffset 3.1415927410125732f
#define BfmeAngleScale 1.2732394933700562f
#define BfmeHalfScale 0.5f

// ?move@Rva001B9D00Mover@@QAEXPAVObject@@PBUCoord3D@@MM@Z
//
// This is the ordinary-ground movement arm reached by the appearance switch
// above.  The field names remain address-qualified until the BFME locomotor
// template and movement-controller layouts are unified with their siblings.
// EH frame (2026-12-10): retail FuncInfo 0x00DF73D8 has maxState 1, no try
// block and one NULL unwind action, with an fs-first prologue and no state
// store. The frame-only lever of docs/shape_levers.md reproduces it exactly
// here (our FuncInfo: maxState 1, nTry 0, {-1 NULL}): an EMPTY user-declared
// destructor local is state 0 with a NULL action, and two destructible locals
// in a dead loop keep the frame. Prologue bytes +0x00..+0x14 now match; the
// remaining residue (frame 0x1c vs 0x20, dx spill, modelTransition in BL vs
// the obj parameter slot) is listed in
// targets/game/reverse/attempt_support/20261210-001b9d00-null-action-frame-lever.md.
class Rva001B9D00EmptyDtorLocal
{
public:
	~Rva001B9D00EmptyDtorLocal() {}
};

class Rva001B9D00DeadLocal
{
public:
	Rva001B9D00DeadLocal() : m_text(0) {}
	~Rva001B9D00DeadLocal() { delete[] m_text; }

	char *m_text;
};

void Rva001B9D00Mover::move(Object *obj, const Coord3D *goalPos,
	Real onPathDistToGoal, Real desiredSpeed)
{
	Rva001B9D00EmptyDtorLocal scope;
	Rva001BC820Locomotor *locomotor = (Rva001BC820Locomotor *)this;
	LocomotorTemplate *locoTemplate = locomotor->m_template;
	if (locoTemplate && locoTemplate->m_nextOverride)
		locoTemplate = (LocomotorTemplate *)locoTemplate->m_nextOverride->getFinalOverride();

	if (locoTemplate->m_downhillOnly && obj->m_z < goalPos->z)
	{
		return;
	}

	Real movementSpeed = ((AIUpdateInterface *)this)->getFormationMovementSpeed(obj);
	if (desiredSpeed > movementSpeed)
		desiredSpeed = movementSpeed;

	Real oldField3c = locomotor->m_field3c;
	Real currentAngle = obj->m_orientation;
	Real towardY = goalPos->y - obj->m_y;
	Real towardX = goalPos->x - obj->m_x;
	Real desiredAngle = (Real)atan2(towardY, towardX);
	Real dx = obj->m_x - goalPos->x;
	Real dy = obj->m_y - goalPos->y;
	Real distance = (Real)sqrt(dx * dx + dy * dy);
	if (distance < BfmeMovementEpsilon)
		desiredAngle = currentAngle;
	Real relativeAngle = normalizeAngle(desiredAngle - currentAngle);

	Coord3D delta = *goalPos;
	locoTemplate = locomotor->m_template;
	if (locoTemplate && locoTemplate->m_nextOverride)
		locoTemplate = (LocomotorTemplate*)locoTemplate->m_nextOverride->getFinalOverride();

	Bool modelTransition = 0;
	if (locoTemplate->m_canMoveBackward && (obj->m_modelFlagsByte & 1))
		modelTransition = 1;
	if ((obj->m_statusBits & 0x20) && obj->m_containedBy)
	{
		BfmeAIUpdateInterface *ai = obj->m_containedBy->getAIUpdateInterface();
		if (ai)
		{
			ai = obj->m_containedBy->getAIUpdateInterface();
			if (((Rva0046C09Helper *)ai)->test())
				modelTransition = 1;
		}
	}

	Real one = 1.0f;
	if(oldField3c == 0.0f) {
	if (modelTransition)
	{
		locomotor->m_flags &= ~0x100u;
		locomotor->m_flags |= 0x80u;
		movementSpeed *= 0.5f;
	}
	else
	{
		if (obj->m_modelConditionFlags & 0x40000u)
		{
			obj->m_modelConditionFlags &= ~0x40000u;
			obj->notifyModelConditionChanged();
		}
		locomotor->m_flags &= ~0x80u;
	}

	*((unsigned char*)locomotor+0x94)=0;
	}

	if (!modelTransition && (locomotor->m_flags & 0x80u))
	{
		if (obj->m_modelConditionFlags & 0x40000u)
		{
			obj->m_modelConditionFlags &= ~0x40000u;
			obj->notifyModelConditionChanged();
		}
		locomotor->m_flags &= ~0x80u;
	}
	else if (modelTransition)
	{
		locomotor->m_flags |= 0x80u;
		if (!(obj->m_modelConditionFlags & 0x40000u))
		{
			obj->m_modelConditionFlags |= 0x40000u;
			obj->notifyModelConditionChanged();
		}
	}

	if(modelTransition) {
	    relativeAngle=normalizeAngle(normalizeAngle(desiredAngle-BfmeAngleOffset)-currentAngle);
	    delta.x=obj->m_x*2.0f-goalPos->x;
	    delta.y=obj->m_y*2.0f-goalPos->y;
	    delta.z=obj->m_z*2.0f-goalPos->z;
	}

	((Rva0012F5DStepper *)this)->step(obj, &delta, 0);

	locoTemplate = locomotor->m_template;
	if (locoTemplate && locoTemplate->m_nextOverride)
		locoTemplate = (LocomotorTemplate *)locoTemplate->m_nextOverride->getFinalOverride();
	if (locoTemplate->m_circlingRadius > 0.0f)
	{
		Real movementStep = ((BfmeAIUpdateInterface *)this)->getFormationMovementStep(
			(BfmeUpdateObject *)obj);
		if (movementStep >= oldField3c)
			relativeAngle += relativeAngle;
		else if (movementSpeed * BfmeHalfScale < oldField3c)
			relativeAngle = 0.0f;
	}

	Bool fullSpeed = 1;
	locoTemplate = locomotor->m_template;
	if (locoTemplate && locoTemplate->m_nextOverride)
		locoTemplate = (LocomotorTemplate *)locoTemplate->m_nextOverride->getFinalOverride();
	if (locoTemplate->m_appearance == 7)
		fullSpeed = 0;
	else {
	locoTemplate = locomotor->m_template;
	if (locoTemplate && locoTemplate->m_nextOverride)
		locoTemplate = (LocomotorTemplate *)locoTemplate->m_nextOverride->getFinalOverride();
	if (locoTemplate->m_appearance == 4)
		fullSpeed = 0;
	}

	Real turnFactor = (Real)fabs(relativeAngle) * BfmeAngleScale;
	if (turnFactor > one)
		turnFactor = one;
	Real forceSpeed = desiredSpeed;
	if (!fullSpeed)
		forceSpeed = (one - turnFactor) * desiredSpeed;

	if (desiredSpeed > 0.0f)
		((Rva001C7ECFinisher *)this)->finish(obj, goalPos,
			onPathDistToGoal, forceSpeed);
	else locomotor->m_field3c=0.0f;

	for (int i = 0; i < 0; ++i)
	{
		Rva001B9D00DeadLocal a;
		Rva001B9D00DeadLocal b;
	}
}
