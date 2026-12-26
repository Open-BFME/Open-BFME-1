// cl: /DNDEBUG /DWIN32 /MD /EHsc
//
// SpecialAbilityUpdate::approachTarget, retail 0x002A9000, 833 bytes. Retail's
// thunk table confirms the name, the protected access and the Bool result.
//
// It remembers the last target position, orders the owner to walk to (or, for
// ranged abilities, to face) the target and returns true once an order was
// given. A target that has moved less than 5 units since the last order ends
// the ability through onExit.
//
// class-gate: allow AsciiString retail inlines isEmpty here; the canonical ascii_string.h/string_base.h declare it out of line and give 837 bytes instead of 833

#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)

typedef Int ObjectID;
const ObjectID INVALID_ID = 0;

#include "../../command_source_type.h"

enum KindOfType { KINDOF_INVALID = -1 };

// Retail values; the original constant names are not known.
const KindOfType KindOfImmobileTarget = (KindOfType)7;
const KindOfType KindOfApproachParent = (KindOfType)108;
const Int SpecialPowerApproachParent = 39;
const Int SpecialPowerFacePosition = 43;

class Object;

class Overridable
{
public:
	Overridable *friend_getFinalOverride();

private:
	friend class SpecialPowerTemplate;

	const Overridable *getNextFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->friend_getFinalOverride();
		return this;
	}

	void *m_vtable;
	Overridable *m_nextOverride;
};

class SpecialPowerTemplate : public Overridable
{
public:
	// Zero Hour's recursive getFinalOverride with two levels expanded in place,
	// as retail does.
	const SpecialPowerTemplate *getFO() const
	{
		if (m_nextOverride)
			return (const SpecialPowerTemplate *)m_nextOverride->getNextFinalOverride();
		return this;
	}

	Int getSpecialPowerType() const { return getFO()->m_type; }

	unsigned char pad008[0x0c];
	Int m_type;								// +0x14
};

class Thing
{
public:
	bool isKindOf(KindOfType kind) const;
};

class AsciiString
{
public:
	Bool isEmpty() const { return !m_data || !m_data->m_length; }
	const char *str() const { return m_data ? m_data->m_text : ""; }

private:
	struct Data
	{
		Int m_refCount;
		unsigned short m_length;
		unsigned short m_capacity;
		char m_text[1];
	};
	Data *m_data;
};

class AICommandInterface
{
public:
	void aiFacePosition(const Coord3D *pos, CommandSourceType cmdSource);
	void aiMoveToObject(Object *obj, CommandSourceType cmdSource);
};

class AIUpdateInterface
{
public:
	void ignoreObstacle(const Object *obj);
	AICommandInterface *getCommandInterface() { return (AICommandInterface *)((char *)this + 0x20); }
};

class Gen_001BEC20
{
public:
	int bfmeScale() const;
};

class Object : public Thing
{
public:
	const Coord3D *getPosition() const { return &m_cachedPos; }
	ObjectID getID() const { return m_id; }
	AIUpdateInterface *getAI() const { return m_ai; }
	Bool getWorldspaceBestContactPoint(Coord3D *point, const Coord3D *from,
		const char *name, int unknown1, int unknown2, bool unknown3) const;

	unsigned char pad000[0x38];
	Coord3D m_cachedPos;					// +0x38
	unsigned char pad044[0x74 - 0x44];
	ObjectID m_id;							// +0x74
	unsigned char pad078[0x204 - 0x78];
	AIUpdateInterface *m_ai;				// +0x204
	unsigned char pad208[0x214 - 0x208];
	Object *field214;					// +0x214
	unsigned char pad218[0x3a0 - 0x218];
	ObjectID field3a0;					// +0x3A0
};

class GameLogic
{
public:
	Object *findObjectByID(ObjectID id);
};
extern GameLogic *TheGameLogic;

class SpecialAbilityUpdateModuleData
{
public:
	unsigned char pad000[0x1d8];
	SpecialPowerTemplate *m_specialPowerTemplate;	// +0x1D8
	unsigned char pad1dc[0x1ec - 0x1dc];
	Real m_startAbilityRange;				// +0x1EC
	unsigned char pad1f0[0x250 - 0x1f0];
	AsciiString m_contactPointName;			// +0x250
};

// ILT 0x00046E34 jumps to SpecialAbilityUpdate::adjust002A5FB0.
void j_00046e34();

class SpecialAbilityUpdate
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10();

protected:
	virtual void onExit(Bool unknown1, Bool unknown2);
	virtual Bool approachTarget();

private:
	const SpecialAbilityUpdateModuleData *getSpecialAbilityUpdateModuleData() const { return m_moduleData; }
	Object *getObject() const { return m_object; }

	const SpecialAbilityUpdateModuleData *m_moduleData;	// +0x04
	Object *m_object;						// +0x08
	unsigned char pad00c[0xac - 0x0c];
	ObjectID m_targetID;					// +0xAC
	Coord3D m_targetPos;					// +0xB0
	Coord3D m_lastTargetPos;				// +0xBC
	unsigned char pad0c8[0xdd - 0xc8];
	Bool m_firstApproach;					// +0xDD
	unsigned char pad0de[0xe5 - 0xde];
	Bool m_facingInitiated;					// +0xE5
};

// ?approachTarget@SpecialAbilityUpdate@@MAE_NXZ
Bool SpecialAbilityUpdate::approachTarget()
{
	Object *self = getObject();
	const SpecialAbilityUpdateModuleData *data = getSpecialAbilityUpdateModuleData();

	if (!m_firstApproach)
	{
		Coord3D currentPos;
		currentPos.x = m_targetPos.x;
		currentPos.y = m_targetPos.y;
		currentPos.z = m_targetPos.z;
		Object *target = TheGameLogic->findObjectByID(m_targetID);
		if (target)
		{
			currentPos = *target->getPosition();
		}

		Coord3D delta;
		delta.x = m_lastTargetPos.x;
		delta.y = m_lastTargetPos.y;
		delta.z = m_lastTargetPos.z;
		delta.x -= currentPos.x;
		delta.y -= currentPos.y;
		delta.z -= currentPos.z;
		if ((Real)sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) < 5.0f)
		{
			onExit(false, true);
			return false;
		}
	}

	m_lastTargetPos = m_targetPos;
	m_firstApproach = false;

	if (m_targetID)
	{
		Object *target = TheGameLogic->findObjectByID(m_targetID);
		if (target)
		{
			const Coord3D *targetPos = target->getPosition();
			m_lastTargetPos = *targetPos;

			const SpecialPowerTemplate *power = data->m_specialPowerTemplate;
			Bool ranged = data->m_startAbilityRange > 50.0f;
			power = power->getFO();
			if (power->m_type == SpecialPowerApproachParent)
			{
				Object *parent = target->field214;
				if (parent && parent->isKindOf(KindOfApproachParent))
					self->field3a0 = parent->getID();
				else
				{
					ObjectID id = target ? m_targetID : INVALID_ID;
					self->field3a0 = id;
				}
			}

			AIUpdateInterface *ai = self->getAI();
			if (ai)
			{
				if (!data->m_contactPointName.isEmpty())
				{
					Coord3D contactPoint;
					contactPoint.x = 0.0f;
					contactPoint.y = 0.0f;
					contactPoint.z = 0.0f;
					if (target->getWorldspaceBestContactPoint(&contactPoint, self->getPosition(),
						data->m_contactPointName.str(), 0, 42, true))
					{
						ai->getCommandInterface()->aiFacePosition(&contactPoint, CMD_FROM_AI);
						return true;
					}
				}

				ai->ignoreObstacle(target);
				if (!target->isKindOf(KindOfImmobileTarget)
					&& ((Gen_001BEC20 *)target)->bfmeScale() != 1 && ranged)
				{
					Coord3D approachPos = *targetPos;
					typedef Bool (SpecialAbilityUpdate::*Adjust)(Coord3D *, Real);
					union { void (*entry)(); Adjust call; } adjust = { j_00046e34 };
					(this->*adjust.call)(&approachPos, data->m_startAbilityRange);
					ai->getCommandInterface()->aiFacePosition(&approachPos, CMD_FROM_AI);
					return true;
				}
				ai->getCommandInterface()->aiMoveToObject(target, CMD_FROM_AI);
				return true;
			}
		}
	}
	else if (m_targetPos.x || m_targetPos.y || m_targetPos.z)
	{
		AIUpdateInterface *ai = self->getAI();
		if (ai)
		{
			ai->getCommandInterface()->aiFacePosition(&m_targetPos, CMD_FROM_AI);
			if (data->m_specialPowerTemplate->getSpecialPowerType() == SpecialPowerFacePosition)
				m_facingInitiated = true;
			return true;
		}
	}
	return false;
}
