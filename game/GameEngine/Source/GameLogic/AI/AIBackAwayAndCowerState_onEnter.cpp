// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

#include "StringInline.h"

#include "../../../Include/Common/Enums/StateReturnType.h"






class Object;

class StateMachine
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual StateReturnType initDefaultState();

	Object *getGoalObject();

	unsigned char m_machineFields04[0x0c];
	Object *m_owner;
};
// TU-local owner read: retail inlines it; a member would emit a COMDAT copy.
static __forceinline Object *getOwnerOf(StateMachine *machine) { return machine->m_owner; }


#pragma comment(linker, "/alternatename:?getGoalObject@StateMachine@@QAEPAVObject@@XZ=?getGoalObject@StateMachine@@QAEPAVObject@@XZ")

class BackAwayAndCowerStateMachine
{
public:
	BackAwayAndCowerStateMachine(Object *owner, Object *goal, AsciiString name);

	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual StateReturnType initDefaultState();

	unsigned char m_machineFields04[0x40];
};

class AIBackAwayAndCowerState
{
public:
	virtual StateReturnType onEnter();

	Object *getMachineOwner() { return getOwnerOf(m_machine); }
	Object *getMachineGoalObject() { return m_machine->getGoalObject(); }

	unsigned char m_stateFields04[0x18];
	StateMachine *m_machine;
	unsigned char m_stateFields20[4];
	BackAwayAndCowerStateMachine *m_backAwayMachine;
};

StateReturnType AIBackAwayAndCowerState::onEnter()
{
	if (m_backAwayMachine)
		return STATE_FAILURE;

	m_backAwayMachine = new BackAwayAndCowerStateMachine(
		getMachineOwner(), getMachineGoalObject(),
		AsciiString("BackAwayAndCowerStateMachine"));
	if (m_backAwayMachine == 0)
		return STATE_FAILURE;
	return m_backAwayMachine->initDefaultState();
}
