// cl: /DNDEBUG /MD
// Retail 0x0017D8C0: BFME AIEnterState entry path.

#include "../../../Include/Common/Enums/StateReturnType.h"






#include "../../../Include/Common/ObjectID.h"




enum ObjectEnterExitType
{
	WANTS_TO_ENTER = 0
};

#include "../command_source_type.h"

#include "../../../Include/Common/Enums/CanEnterType.h"




#include "../../../../Libraries/Source/math/MathCoord3D.h"

class Object;

class StateMachine
{
public:
	Object *getGoalObject();
};

class AIInternalMoveToState
{
public:
	virtual StateReturnType onEnter();

protected:
	unsigned char m_unreconstructed_004[ 0x18 ];
	StateMachine *m_machine;
	unsigned char m_unreconstructed_020[ 4 ];
	Coord3D m_goalPosition;
	unsigned char m_unreconstructed_030[ 0x1c ];
	unsigned char m_adjustDestinations;
};

template <int N>
class BFMEVirtualSlots : public BFMEVirtualSlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class BFMEVirtualSlots<0>
{
};

class BFMEAIUpdateCommandSource : public BFMEVirtualSlots<128>
{
public:
	virtual CommandSourceType getLastCommandSource() const = 0;
};

class BFMEActionManager
{
public:
	bool canEnterObject(const Object *, const Object *, CommandSourceType,
		CanEnterType, bool *);
};

class BFMEContainPosition : public BFMEVirtualSlots<81>
{
public:
	virtual const Coord3D *getContainedObjectPosition() = 0;
};

class BFMEEnterContain : public BFMEVirtualSlots<13>
{
public:
	virtual void onObjectWantsToEnterOrExit(Object *, ObjectEnterExitType) = 0;
};

class AIUpdateInterface
{
public:
	void ignoreObstacle(const Object *obstacle);
};

class Object
{
};

class AIEnterState : public AIInternalMoveToState
{
public:
	virtual StateReturnType onEnter();

private:
	ObjectID m_entryToClear;
};

struct BFMEObjectAI
{
	AIUpdateInterface *getAI() const
	{
		return *(AIUpdateInterface **)((char *)this + 0x204);
	}
};

class ActionManager;
extern ActionManager *TheActionManager;

extern bool Glo012F0239;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" void __identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ")() throw(...);
extern "C" void __identifier("bfmeRetailCritterDesyncLog")() throw(...);

typedef Object *(__fastcall *BFMEGetGoalObject)(StateMachine *);
typedef void (__cdecl *BFMECritterDesyncLog)(void *, const char *);

StateReturnType AIEnterState::onEnter()
{
	m_entryToClear = (ObjectID)0;
	Object *obj = *(Object **)((char *)m_machine + 0x10);
	Object *goal = ((BFMEGetGoalObject)__identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ"))(m_machine);
	if (goal)
	{
		if( !(*reinterpret_cast<BFMEActionManager **>(&TheActionManager))->canEnterObject(
			obj, goal,
			((BFMEAIUpdateCommandSource *)((BFMEObjectAI *)obj)->getAI())->getLastCommandSource(),
			CHECK_CAPACITY, 0 ) )
			return STATE_FAILURE;

		BFMEContainPosition *contain = *(BFMEContainPosition **)((char *)goal + 0x1fc);
		if( contain )
		{
			m_goalPosition = *contain->getContainedObjectPosition();
			((BFMEEnterContain *)contain)->onObjectWantsToEnterOrExit(obj, WANTS_TO_ENTER);
			m_entryToClear = *(ObjectID *)((char *)goal + 0x74);
		}
		else
		{
			m_goalPosition = *(Coord3D *)((char *)goal + 0x38);
		}
	}
	else
	{
		return STATE_FAILURE;
	}

	AIUpdateInterface *ai = ((BFMEObjectAI *)obj)->getAI();
	ai->ignoreObstacle(((BFMEGetGoalObject)__identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ"))(m_machine));
	void *locomotor = *(void **)((char *)ai + 0x1cc);
	if (locomotor)
		*(unsigned int *)((char *)locomotor + 0x40) |= 2;
	if (Glo012F0239 && TheCRCParameterCheck)
		((BFMECritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(TheCRCParameterCheck,
			"CritterDesync: setAdjustDestination(FALSE) 57");
	m_adjustDestinations = 0;
	return AIInternalMoveToState::onEnter();
}
