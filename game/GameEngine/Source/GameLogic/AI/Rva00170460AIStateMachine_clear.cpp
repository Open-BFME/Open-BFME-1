// cl: /DNDEBUG /MD /EHsc
// Retail 0x00170460: AIStateMachine::clear.

typedef int ObjectID;

#include "../../../Include/Common/Enums/StateExitType.h"





// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
	unsigned char m_unreconstructed_000[0x1f8];

public:
	void *m_tail;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	Object *findObjectByID(ObjectID id);
};

extern GameLogic *TheGameLogic;
extern "C" void __cdecl __identifier("?bfmeClear@Gen_0028EFD0@@QAEXXZ")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0c() = 0;
	virtual void slot10() = 0;
	virtual void onExit(StateExitType status) = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/Coord3D.h"

class Rva00170460GoalHelper
{
	unsigned char m_unreconstructed_000[0x1];
};

extern "C" void __cdecl __identifier("?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine
{
public:
	void setGoalPosition(const Coord3D *position);
};

class Rva00170460AIStateMachine
{
	unsigned char m_unreconstructed_004[0x0c];
	Object *m_owner;
	unsigned char m_unreconstructed_014[0x44];
	State *m_temporaryState;
	int m_temporaryStateFrameEnd;
	ObjectID m_goalObjectID;
	Coord3D m_goalPosition;

public:
	virtual void clear();
};

typedef void (__fastcall *Rva00170460Tail)(void *);

void Rva00170460AIStateMachine::clear()
{
	if (m_temporaryState)
	{
		m_temporaryState->onExit(EXIT_RESET);
		Object *goalObject = TheGameLogic->findObjectByID(m_goalObjectID);
		typedef void (Rva00170460GoalHelper::*Fn)(const Object *);
		union { void (*fn)(); Fn call; } u = { __identifier("?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z") };
		((Rva00170460GoalHelper *)this->*u.call)(goalObject);
		((StateMachine *)this)->setGoalPosition(&m_goalPosition);
		m_goalObjectID = 0;
		m_temporaryState = 0;

		Object *owner = m_owner;
		if (owner && owner->m_tail)
		{
			((Rva00170460Tail)__identifier("?bfmeClear@Gen_0028EFD0@@QAEXXZ"))(owner->m_tail);
		}
	}
}
