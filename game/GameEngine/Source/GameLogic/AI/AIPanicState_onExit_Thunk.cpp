// cl: /DNDEBUG /MD /EHs-c-
// Lift the AIPanicState::onExit __emit thunk to clean C++.
//
// Zero Hour's AIStates.cpp has the two outer steps -- clear the panicking model
// condition on the machine owner, then chain to AIInternalMoveToState::onExit --
// and BFME wraps them in extra work: nothing runs unless bit 0x2000 of the word
// at Object+0x98 is set, a second status bit is cleared, and a kind-of test
// gates one further call.
//
// The ILT at 0x00031F7A was re-adjudicated as Object::clearStatus, not
// clearModelConditionState -- the body it fronts builds an ObjectStatusMaskType.
//
// Retail pins the chain: the state machine is at this+0x1C and its owner at
// machine+0x10. isKindOf and the base onExit were already pinned by other work.
// The two remaining callees are unidentified bodies, so they are declared under
// address-derived names rather than invented ones -- the symbols.csv notes say
// so, and only the addresses are load-bearing.

#include <string.h>

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../Include/Common/Enums/StateExitType.h"
extern "C" void __identifier("?rva001CD540@Object@@QAEXRBV?$BitFlags@$0FG@@@_N@Z")() throw(...);




enum KindOfType
{
	KINDOF_FIRST = 0
};

enum ModelConditionFlagType
{
	MODELCONDITION_FIRST = 0
};

#include "../../../Include/Common/Enums/ObjectStatusTypes.h"




class ModelConditionFlags
{
public:
	ModelConditionFlags()
	{
		memset( m_bits, 0, sizeof( m_bits ) );
	}

	void set(ModelConditionFlagType bit)
	{
		m_bits[ (unsigned int)bit >> 5 ] |= 1u << ( (unsigned int)bit & 0x1f );
	}

	unsigned int m_bits[ 3 ];
};

class Object;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine
{
public:
	unsigned char m_unreconstructed_00[0x10];
	Object *m_owner;										///< retail this+0x10
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
class Thing
{
public:
	bool isKindOf(KindOfType) const;						///< ILT thunk at 0x0003251F
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object : public Thing
{
public:
	void clearStatus(ObjectStatusTypes);					///< ILT thunk at 0x00031F7A

	// Unidentified two-argument body at 0x000F20F0, reached via 0x00019C54.
	__declspec(noinline) void unidentified_000F20F0(Int, Int);
	__forceinline void unidentified_0002181E(const ModelConditionFlags & a0, Int a1) { union { void (*raw)(); void (Object::*call)(const ModelConditionFlags &, Int); } u; u.raw = __identifier("?rva001CD540@Object@@QAEXRBV?$BitFlags@$0FG@@@_N@Z"); return (this->*u.call)(a0, a1); }

	unsigned char m_unreconstructed_00[0x98];
	unsigned int m_statusBits;								///< retail this+0x98
};

void Object::unidentified_000F20F0(Int index, Int value)
{
	ModelConditionFlags flags;
	flags.set((ModelConditionFlagType)index);
	unidentified_0002181E(flags, value);
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIInternalMoveToState
{
public:
	virtual void onExit(StateExitType);						///< ILT thunk at 0x00029311

	Object *getMachineOwner(void) const { return m_machine->m_owner; }

protected:
	unsigned char m_unreconstructed_04[0x1C - 4];
	StateMachine *m_machine;								///< retail this+0x1C
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIPanicState : public AIInternalMoveToState
{
public:
	virtual void onExit(StateExitType);
};

// ?onExit@AIPanicState@@UAEXW4StateExitType@@@Z
void AIPanicState::onExit(StateExitType status)
{
	Object *obj = getMachineOwner();
	if (obj && (obj->m_statusBits & 0x2000))
	{
		obj->clearStatus((ObjectStatusTypes)0x4D);
		obj->clearStatus((ObjectStatusTypes)3);

		if (obj->isKindOf((KindOfType)0x6C))
		{
			obj->unidentified_000F20F0(3, 0);
		}
	}

	AIInternalMoveToState::onExit(status);
}
