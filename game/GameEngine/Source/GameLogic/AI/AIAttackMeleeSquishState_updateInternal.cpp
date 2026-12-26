// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?setPathExtraDistance@AIUpdateInterface@@QAEXM@Z=?j_0000ebab@@YAXXZ")
// ?updateInternal@AIAttackMeleeSquishState@@AAE?AW4StateReturnType@@XZ
// Retail 0x00177720, 622 bytes. Written from the BFME 2 body
// AIAttackMeleeSquishState::rva0034D98B in the open-bfme-2 reference project.
// The class views below carry only the members this body uses.

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../Include/Common/Enums/StateReturnType.h"
#include "../../../Include/Common/Enums/CrushSquishTestType.h"
#include "../../../Include/Common/Enums/KindOfType.h"

class Object;
class Player;
class AttackPriorityInfo;
class PartitionFilter;

enum
{
	OBJECT_EFFECTIVELY_DEAD = 0x01,             // Object+0x344
	STATUS_MASK_00020000 = 0x00020000,          // Object+0x94
	STATUS_MASK_00040000 = 0x00040000,
	STATUS_BIT_1C = 0x1C
};

template <Int N>
class VirtualSlots : public VirtualSlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class VirtualSlots<0>
{
};

class AIUpdateInterface : public VirtualSlots<122>
{
public:
	virtual void slot122() = 0;                 // vtable +0x1E8

	void setPathExtraDistance(Real distance);
	void setCurrentVictim(const Object *victim);
	void destroyPath();

	UnsignedByte m_pad004[0x70 - 0x04];
	const AttackPriorityInfo *m_attackInfo;     // +0x70
};

// What the owner's contain module returns at vtable +0x68; its slot 73 says
// whether the contained owner already accepts the victim.
class SquishRiderView : public VirtualSlots<73>
{
public:
	virtual Bool slot73(Object *victim) = 0;    // vtable +0x124
};

class SquishContainView : public VirtualSlots<26>
{
public:
	virtual SquishRiderView *slot26() = 0;      // vtable +0x68
};

class Thing
{
public:
	Bool isKindOf(KindOfType kind) const;
};

class Object : public Thing
{
public:
	Bool crushPolicy(Object *other, CrushSquishTestType test) const;
	Player *getControllingPlayer() const;
	Bool isStealthedAndUndetected(const Player *player) const;
	void setStatusBit(Int bit, Bool value);
	Bool rva001c7530();

	const Coord3D *getPosition() const { return &m_position; }
	AIUpdateInterface *getAI() const { return m_ai; }
	SquishContainView *getContain() const { return m_contain; }
	Bool isEffectivelyDead() const { return m_flags344 & OBJECT_EFFECTIVELY_DEAD; }

	UnsignedByte m_pad000[0x38];
	Coord3D m_position;                         // +0x38
	UnsignedByte m_pad044[0x94 - 0x44];
	UnsignedInt m_status;                       // +0x94
	UnsignedByte m_pad098[0x1FC - 0x98];
	SquishContainView *m_contain;               // +0x1FC
	UnsignedByte m_pad200[0x204 - 0x200];
	AIUpdateInterface *m_ai;                    // +0x204
	UnsignedByte m_pad208[0x344 - 0x208];
	UnsignedByte m_flags344;                    // +0x344
};

class StateMachine : public VirtualSlots<14>
{
public:
	virtual void setGoalObject(const Object *object) = 0; // vtable +0x38

	Object *getGoalObject();
	Bool isGoalObjectDestroyed() const;

	UnsignedByte m_pad004[0x10 - 0x04];
	Object *m_owner;                            // +0x10
};

struct TAiData
{
	UnsignedByte m_pad000[0x94];
	Real m_meleeApproachDist;                   // +0x94
};

class AI
{
public:
	Object *findClosestEnemy(const Object *owner, Real range, UnsignedInt flags,
		const AttackPriorityInfo *info, PartitionFilter *filter);
	const TAiData *getAiData() const { return m_aiData; }

	UnsignedByte m_pad000[0x14];
	TAiData *m_aiData;                          // +0x14
};

extern AI *TheAI;

extern bool Glo012F0239;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" void bfmeRetailCritterDesyncLog(void *sink, const char *message);

static __forceinline void critterDesyncLog(const char *message)
{
	if (Glo012F0239 && TheCRCParameterCheck)
		bfmeRetailCritterDesyncLog(TheCRCParameterCheck, message);
}

class AIInternalMoveToState : public VirtualSlots<17>
{
public:
	virtual Bool computePath();                 // vtable +0x44
	virtual StateReturnType onEnter();
	virtual StateReturnType update();

protected:
	StateMachine *getMachine() const { return m_machine; }
	Object *getMachineOwner() const { return m_machine->m_owner; }
	Object *getMachineGoalObject() const { return m_machine->getGoalObject(); }

	UnsignedByte m_pad004[0x1C - 0x04];
	StateMachine *m_machine;                    // +0x1C
	UnsignedByte m_pad020[0x24 - 0x20];
	Coord3D m_goalPosition;                     // +0x24
};

class AIAttackMeleeSquishState : public AIInternalMoveToState
{
private:
	StateReturnType updateInternal();

	UnsignedByte m_pad030[0x68 - 0x30];
	Bool m_mayRetarget;                         // +0x68
};

// Runs the owner at its victim until it can crush it. When the victim is gone
// or dead, an owner that may retarget picks the closest crushable enemy.
StateReturnType AIAttackMeleeSquishState::updateInternal()
{
	Object *obj = getMachineOwner();
	AIUpdateInterface *ai = obj->getAI();
	ai->setPathExtraDistance(50.0f);
	Object *victim = getMachineGoalObject();
	SquishContainView *contain = obj->getContain();
	if (contain)
	{
		SquishRiderView *rider = contain->slot26();
		if (rider && rider->slot73(victim))
		{
			ai->slot122();
			return STATE_SUCCESS;
		}
	}

	if (getMachine()->isGoalObjectDestroyed() ||
		(victim && (victim->isEffectivelyDead() || (victim->m_status & STATUS_MASK_00020000))))
	{
		ai->setPathExtraDistance(0.0f);
		if (m_mayRetarget && obj->rva001c7530())
		{
			m_mayRetarget = false;
			const AttackPriorityInfo *info = ai->m_attackInfo;
			Object *enemy = TheAI->findClosestEnemy(obj, TheAI->getAiData()->m_meleeApproachDist, 2,
				info, 0);
			if (enemy && obj->crushPolicy(enemy, TEST_CRUSH_OR_SQUISH))
			{
				getMachine()->setGoalObject(enemy);
				critterDesyncLog("CritterDesync: ComputePath23");
				if (!computePath())
					return STATE_FAILURE;
				m_mayRetarget = true;
			}
		}
		return AIInternalMoveToState::update();
	}

	StateReturnType status = STATE_FAILURE;
	if (victim)
	{
		if (!obj->crushPolicy(victim, TEST_CRUSH_OR_SQUISH))
			return STATE_SUCCESS;
		if ((victim->m_status & STATUS_MASK_00040000) ||
			victim->isStealthedAndUndetected(obj->getControllingPlayer()))
			return STATE_FAILURE;
		ai->setCurrentVictim(victim);
		critterDesyncLog("CritterDesync: ComputePath24");
		if (!computePath())
			return STATE_FAILURE;
		status = AIInternalMoveToState::update();
		if (status != STATE_CONTINUE)
		{
			if (victim->isEffectivelyDead() || !obj->isKindOf((KindOfType)0x96))
				return STATE_SUCCESS;
			m_goalPosition = *victim->getPosition();
			obj->getAI()->destroyPath();
			critterDesyncLog("CritterDesync: ComputePath25");
			if (computePath())
			{
				obj->setStatusBit(STATUS_BIT_1C, true);
				return AIInternalMoveToState::onEnter();
			}
			return STATE_SUCCESS;
		}
	}
	Bool squishing = obj->rva001c7530();
	obj->setStatusBit(STATUS_BIT_1C, squishing);
	return status;
}
