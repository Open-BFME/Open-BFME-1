// cl: /O2 /GR- /DNDEBUG /DWIN32 /MD /EHsc
// Retail 0x001B9D00, 972 bytes, ret 0x10: the movement worker the dispatcher
// 0x001BC820 calls for one locomotor appearance. It turns the object towards
// the goal, drives backwards when the template, the model condition or the
// transport asks for it, and slows down while the angle is large.
// Zero Hour's nearest relative is Locomotor::moveTowardsPositionWheels; the
// name stays address-derived because BFME changed the body.
#include <math.h>
#include "../../../Include/Common/ScalarTypes.h"

// class-gate: allow Coord3D the canonical bare header has no copy constructor or destructor; without them this body does not match
struct Coord3D
{
	Real x;
	Real y;
	Real z;

	Coord3D() {}
	Coord3D(const Coord3D &that) { x = that.x; y = that.y; z = that.z; }
	~Coord3D() {}

	void set(const Coord3D *a) { x = a->x; y = a->y; z = a->z; }
	void sub(const Coord3D *a) { x -= a->x; y -= a->y; z -= a->z; }
	void scale(Real s) { x *= s; y *= s; z *= s; }
};

struct ModelConditionBits
{
	bool test(unsigned int n) const { return (m_words[n >> 5] & (1u << (n & 31))) != 0; }
	void set(unsigned int n) { m_words[n >> 5] |= 1u << (n & 31); }
	void clear(unsigned int n) { m_words[n >> 5] &= ~(1u << (n & 31)); }

	unsigned int m_words[10];
};

// ILT 0x00046C09 -> 0x001B5120
class Rva001B5120
{
public:
	unsigned char hasValue() const;
};

// ILT 0x00021017 -> 0x001BE010, the AI interface of an object
class Rva001BE010
{
public:
	int get();
};

class Object
{
public:
	void notifyModelConditionChanged();
	const Coord3D *getPosition() const { return &m_position; }
	Real getOrientation() const { return m_orientation; }
	__forceinline void setModelCondition(int c)
	{
		if (!m_modelConditions.test(c))
		{
			m_modelConditions.set(c);
			notifyModelConditionChanged();
		}
	}
	__forceinline void clearModelCondition(int c)
	{
		if (m_modelConditions.test(c))
		{
			m_modelConditions.clear(c);
			notifyModelConditionChanged();
		}
	}

	char m_pad000[0x38];
	Coord3D m_position;
	Real m_orientation;
	char m_pad048[0x94 - 0x48];
	unsigned char m_status;
	char m_pad095[0x110 - 0x95];
	ModelConditionBits m_modelConditions;
	char m_pad138[0x214 - 0x138];
	Rva001BE010 *m_containedBy;
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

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
	bool m_downhillOnly;
	char m_pad0D0[0xd4 - 0xd0];
	void *m_canMoveBackward;
};

// The matched bodies behind the ILT stubs this worker calls on itself.
struct Mat12;
class BfmeSub1CC_EC3
{
public:
	Real effectiveMaxSpeed(void *obj);				// 0x001B7E90
	Real queryDivMin40(void *obj);					// 0x001B8010
	void copyMatrixAndGo(Mat12 *obj, int goal, int mode);		// 0x001B9C50
};

// 0x001B8D30, see Locomotor_rva001BC560.cpp for the name and the alias.
class BfmeQ1282;
class BfmeA1282
{
public:
	void bfmeFinish1282(BfmeQ1282 *item, const Coord3D *goal, Real onPathDistToGoal, Real desiredSpeed);
};
#pragma comment(linker, "/alternatename:?bfmeFinish1282@BfmeA1282@@QAEXPAVBfmeQ1282@@PBUCoord3D@@MM@Z=?d_001b8d30@@YAXXZ")

Real normalizeAngle(Real angle);

enum { MODELCONDITION_BACKING_UP = 146 };
enum { LOCO_MOVING_BACKWARDS = 0x80, LOCO_FLAG_100 = 0x100 };
#define BFME_PI 3.14159265f

// Runs S in both arms. The compiler merges the arms and drops the test, but
// the extra blocks count when it ranks the variables for registers: they put
// the backing-up mask ahead of the "full" flag, as in retail.
#define BOTH_ARMS(V, S) if ((int)V > 5) { S } else { S }

struct OwnedText
{
	OwnedText() : m_text(0) {}
	~OwnedText() { delete[] m_text; }
	char *m_text;
};

class Rva001B9D00Mover
{
public:
	void rva001B9D00(Object *obj, const Coord3D *goalPos, Real onPathDistToGoal, Real desiredSpeed);

private:
	const LocomotorTemplate *getTemplate() const
	{
		const LocomotorTemplate *t = m_template;
		if (t && t->m_nextOverride)
			t = (const LocomotorTemplate *)t->m_nextOverride->getFinalOverride();
		return t;
	}
	int getAppearance() const { return getTemplate()->m_appearance; }
	__forceinline void finish(Object *obj, const Coord3D *goalPos, Real onPathDistToGoal, Real speed)
	{
		((BfmeA1282 *)this)->bfmeFinish1282((BfmeQ1282 *)obj, goalPos, onPathDistToGoal, speed);
	}
	Bool getFlag(int bit) const { return (m_flags >> bit) & 1; }

	void *m_vtable;
	LocomotorTemplate *m_template;
	char m_pad008[0x3c - 0x08];
	Real m_actualSpeed;
	unsigned int m_flags;
	char m_pad044[0x94 - 0x44];
	bool m_94;
};

// ?rva001B9D00@Rva001B9D00Mover@@QAEXPAVObject@@PBUCoord3D@@MM@Z
void Rva001B9D00Mover::rva001B9D00(Object *obj, const Coord3D *goalPos, Real onPathDistToGoal, Real desiredSpeed)
{
	if (getTemplate()->m_downhillOnly && obj->getPosition()->z < goalPos->z)
		return;

	Real maxSpeed = ((BfmeSub1CC_EC3 *)this)->effectiveMaxSpeed(obj);
	if (desiredSpeed > maxSpeed)
		desiredSpeed = maxSpeed;

	Real actualSpeed = m_actualSpeed;
	Real angle = obj->getOrientation();
	Real toGoalY = goalPos->y - obj->getPosition()->y;
	Real desiredAngle = (Real)atan2(toGoalY, goalPos->x - obj->getPosition()->x);

	Coord3D delta;
	{
		Real y = obj->getPosition()->y;
		delta.x = obj->getPosition()->x - goalPos->x;
		Real dy = y - goalPos->y;
		if ((Real)sqrt(dy * dy + delta.x * delta.x) < 0.1f)
			desiredAngle = angle;
	}
	Real relAngle = normalizeAngle(desiredAngle - angle);
	delta.set(goalPos);

	Bool backward = false;
	if (getTemplate()->m_canMoveBackward && obj->m_modelConditions.test(64))
		backward = true;
	if ((obj->m_status & 0x20) && obj->m_containedBy && obj->m_containedBy->get())
	{
		if (((const Rva001B5120 *)obj->m_containedBy->get())->hasValue())
			backward = true;
	}

	if (actualSpeed == 0.0f)
	{
		if (backward)
		{
			m_flags &= ~LOCO_FLAG_100;
			m_flags |= LOCO_MOVING_BACKWARDS;
			BOTH_ARMS(obj, maxSpeed *= 0.5f;)
		}
		else
		{
			BOTH_ARMS(this, obj->clearModelCondition(MODELCONDITION_BACKING_UP);)
			m_flags &= ~LOCO_MOVING_BACKWARDS;
		}
		m_94 = false;
	}

	if (!backward)
	{
		if (getFlag(7))
		{
			obj->clearModelCondition(MODELCONDITION_BACKING_UP);
			m_flags &= ~LOCO_MOVING_BACKWARDS;
		}
	}
	else
	{
		m_flags |= LOCO_MOVING_BACKWARDS;
		obj->setModelCondition(MODELCONDITION_BACKING_UP);
		relAngle = normalizeAngle(normalizeAngle(desiredAngle - BFME_PI) - angle);
		delta = *obj->getPosition();
		delta.scale(2.0f);
		delta.sub(goalPos);
	}

	((BfmeSub1CC_EC3 *)this)->copyMatrixAndGo((Mat12 *)obj, (int)&delta, 0);

	if (getTemplate()->m_circlingRadius > 0.0f)
	{
		if (((BfmeSub1CC_EC3 *)this)->queryDivMin40(obj) >= actualSpeed)
			relAngle *= 2.0f;
		else if (maxSpeed * 0.5f < actualSpeed)
			relAngle = 0.0f;
	}

	Bool full = true;
	if (getAppearance() == 7 || getAppearance() == 4)
		full = false;

	Real coeff;
	if ((int)obj > 5)
	{
		coeff = (Real)fabs(relAngle) / (BFME_PI / 4.0f);
	}
	else
		BOTH_ARMS(this, coeff = (Real)fabs(relAngle) / (BFME_PI / 4.0f);)
	BOTH_ARMS(obj, if (coeff > 1.0f) BOTH_ARMS(this, coeff = 1.0f;))

	Real goalSpeed = desiredSpeed;
	if (!full)
		goalSpeed = (1.0f - coeff) * desiredSpeed;

	if (desiredSpeed > 0.0f)
		finish(obj, goalPos, onPathDistToGoal, goalSpeed);
	else
		m_actualSpeed = 0.0f;

	// Retail has an exception frame with one empty state that no code sets, so
	// some dead objects with destructors were removed from this body. One alone
	// disappears without a trace, two leave the frame.
	for (int i = 0; i < 0; ++i)
	{
		OwnedText a;
		OwnedText b;
	}
}
