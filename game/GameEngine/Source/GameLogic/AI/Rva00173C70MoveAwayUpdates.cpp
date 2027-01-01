// cl: /DNDEBUG /MD
// Retail 0x00173C70 and 0x00173E50: two path-ready move-state updates.

#include "../../../Include/Common/Enums/StateReturnType.h"






// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Source/math/MathCoord3D.h"

struct Rva00173C70PathNode
{
	char m_unknown[0x0c];
	Coord3D m_position;
};

struct Rva00173C70Path
{
	char m_unknown[8];
	Rva00173C70PathNode *m_lastNode;
};

struct Rva00173C70AIUpdate
{
	char m_unknown[0x140];
	Rva00173C70Path *m_path;
	char m_gap144[0x31e - 0x144];
	unsigned char m_waitingForPath;
};

struct Rva00173C70Object
{
	char m_unknown[0x204];
	Rva00173C70AIUpdate *m_ai;

	Rva00173C70AIUpdate *getAI()
	{
		return m_ai;
	}
};

struct Rva00173C70StateMachine
{
	char m_unknown[0x10];
	Rva00173C70Object *m_owner;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIInternalMoveToState
{
public:
	virtual StateReturnType onEnter();
	virtual StateReturnType update();
};

extern bool Glo012F0239;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" void __identifier("bfmeRetailCritterDesyncLog")() throw(...);
typedef void (__cdecl *Rva00173C70CritterDesyncLog)(void *, const char *);

class Rva00173C70State : public AIInternalMoveToState
{
	char m_unknown[0x18];
	Rva00173C70StateMachine *m_machine;
	char m_gap20[4];
	Coord3D m_goalPosition;
	char m_gap30[0x1c];
	unsigned char m_adjustDestinations;
	char m_gap4d[7];
	unsigned char m_checkForPath;

public:
	virtual StateReturnType update();
};

class Rva00173E50State : public AIInternalMoveToState
{
	char m_unknown[0x18];
	Rva00173C70StateMachine *m_machine;
	char m_gap20[4];
	Coord3D m_goalPosition;
	char m_gap30[0x1c];
	unsigned char m_adjustDestinations;
	char m_gap4d[7];
	unsigned char m_checkForPath;

public:
	virtual StateReturnType update();
};

class Rva00173990State : public AIInternalMoveToState
{
	char m_unknown[0x18];
	Rva00173C70StateMachine *m_machine;
	char m_gap20[4];
	Coord3D m_goalPosition;
	char m_gap30[0x1c];
	unsigned char m_adjustDestinations;

public:
	virtual StateReturnType onEnter();
};

static void rva00173c70_log(const char *message)
{
	if (Glo012F0239 && TheCRCParameterCheck)
		((Rva00173C70CritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(TheCRCParameterCheck, message);
}

StateReturnType Rva00173C70State::update()
{
	if (m_checkForPath)
	{
		Rva00173C70Object *obj = m_machine->m_owner;
		Rva00173C70AIUpdate *ai = obj->m_ai;
		Rva00173C70Path *path = ai->m_path;
		if (path && !ai->m_waitingForPath)
		{
			m_goalPosition = *(Coord3D *)((char *)path->m_lastNode + 0x0c);
			rva00173c70_log("CritterDesync: setAdjustDestination(FALSE) 10");
			m_adjustDestinations = 0;
			m_checkForPath = 0;
		}
	}
	return AIInternalMoveToState::update();
}

StateReturnType Rva00173E50State::update()
{
	if (m_checkForPath)
	{
		Rva00173C70Object *obj = m_machine->m_owner;
		Rva00173C70AIUpdate *ai = obj->m_ai;
		Rva00173C70Path *path = ai->m_path;
		if (path && !ai->m_waitingForPath)
		{
			m_goalPosition = *(Coord3D *)((char *)path->m_lastNode + 0x0c);
			rva00173c70_log("CritterDesync: setAdjustDestination(FALSE) 12");
			m_adjustDestinations = 0;
			m_checkForPath = 0;
		}
	}
	return AIInternalMoveToState::update();
}
