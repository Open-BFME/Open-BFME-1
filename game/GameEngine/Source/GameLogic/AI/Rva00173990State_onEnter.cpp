// cl: /DNDEBUG /MD
// Retail 0x00173990: move-state entry using the current path endpoint.

#include "../../../Include/Common/Enums/StateReturnType.h"






// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Source/math/MathCoord3D.h"

struct Rva00173990PathNode
{
	char m_unknown[0x0c];
	Coord3D m_position;
};

struct Rva00173990Path
{
	char m_unknown[8];
	Rva00173990PathNode *m_lastNode;
};

struct Rva00173990AIUpdate
{
	char m_unknown[0x140];
	Rva00173990Path *m_path;

	Rva00173990Path *getPath()
	{
		return m_path;
	}
};

struct Rva00173990Object
{
	char m_unknown[0x204];
	Rva00173990AIUpdate *m_ai;

	Rva00173990AIUpdate *getAI()
	{
		return m_ai;
	}
};

struct Rva00173990StateMachine
{
	char m_unknown[0x10];
	Rva00173990Object *m_owner;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIInternalMoveToState
{
public:
	virtual StateReturnType onEnter();
};

extern bool Glo012F0239;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" void __identifier("bfmeRetailCritterDesyncLog")() throw(...);
typedef void (__cdecl *Rva00173990CritterDesyncLog)(void *, const char *);

class Rva00173990State : public AIInternalMoveToState
{
	char m_unknown[0x18];
	Rva00173990StateMachine *m_machine;
	char m_gap20[4];
	Coord3D m_goalPosition;
	char m_gap30[0x1c];
	unsigned char m_adjustDestinations;

public:
	Rva00173990Object *getMachineOwner()
	{
		return m_machine->m_owner;
	}

	void setAdjustsDestination(bool adjust)
	{
		m_adjustDestinations = adjust ? 1 : 0;
	}

	virtual StateReturnType onEnter();
};

StateReturnType Rva00173990State::onEnter()
{
	if (Glo012F0239 && TheCRCParameterCheck)
		((Rva00173990CritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(TheCRCParameterCheck,
			"CritterDesync: setAdjustDestination(TRUE) 6");

	setAdjustsDestination(true);
	Rva00173990AIUpdate *ai = getMachineOwner()->getAI();
	if (ai->getPath() == 0)
		return STATE_FAILURE;

	m_goalPosition = ai->getPath()->m_lastNode->m_position;
	return AIInternalMoveToState::onEnter();
}
