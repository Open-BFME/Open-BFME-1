// cl: /DNDEBUG /MD
// Retail 0x00173B20: the path-ready half of the move-and-tighten update.

#include "../../../Include/Common/Enums/StateReturnType.h"






// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h
struct AIUpdateInterface
{
	char m_unknown[0x140];
	void *m_path;
	char m_gap144[0x31e - 0x144];
	unsigned char m_waitingForPath;
};

struct Rva00173B20Object
{
	char m_unknown[0x204];
	AIUpdateInterface *m_ai;
};

struct Rva00173B20StateMachine
{
	char m_unknown[0x10];
	Rva00173B20Object *m_owner;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIInternalMoveToState
{
public:
	virtual StateReturnType update();
};

extern bool Glo012F0239;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" void __identifier("bfmeRetailCritterDesyncLog")() throw(...);
typedef void (__cdecl *Rva00173B20CritterDesyncLog)(void *, const char *);

class Rva00173B20State : public AIInternalMoveToState
{
	char m_unknown[0x18];
	Rva00173B20StateMachine *m_machine;
	char m_gap20[0x2c];
	unsigned char m_adjustDestinations;
	char m_gap4d[7];
	unsigned char m_checkForPath;

public:
	virtual StateReturnType update();
};

StateReturnType Rva00173B20State::update()
{
	if (m_checkForPath)
	{
		Rva00173B20Object *obj = m_machine->m_owner;
		AIUpdateInterface *ai = obj->m_ai;
		if (ai->m_path && !ai->m_waitingForPath)
		{
			if (Glo012F0239 && TheCRCParameterCheck)
				((Rva00173B20CritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(TheCRCParameterCheck,
					"CritterDesync: setAdjustDestination(TRUE) 8");
			m_adjustDestinations = 1;
			m_checkForPath = 0;
		}
	}
	return AIInternalMoveToState::update();
}
