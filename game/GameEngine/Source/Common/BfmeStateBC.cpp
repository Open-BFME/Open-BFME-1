// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /Igame/Libraries/Source/WWVegas/WWLib
//
// Open-BFME5: the named AIMoveAndTightenState constructor at retail 0x0017F3F0,
// 54 bytes. Same family as 0x00185700: the state name goes into the by-value
// argument the base initialiser takes. Retail calls the AIInternalMoveToState
// base constructor through its ILT thunk 0x00032182 (body 0x0014F280, matched
// as ??0AIInternalMoveToState@@QAE@PAVStateMachine@@VAsciiString@@@Z in
// game/GameEngine/Source/GameLogic/AI/AIInternalMoveToStateCtor.cpp), then
// writes its own fields and installs its own vftable last. The vftable is not
// an extern datum: the derived class has a virtual, so this TU emits it.
//
// Identity: the vftable this constructor installs is retail 0x0109A2F0, which
// dir32_addresses.csv records as ??_7AIMoveAndTightenState@@6B@, and the
// literal name getter at 0x0017F3E0 immediately before it returns
// "AIMoveAndTightenState". The class is therefore AIMoveAndTightenState: the
// (StateMachine *, const char *) overload next to the (StateMachine *) one at
// 0x0017F390, and retail's thunk for this slot confirms exactly that
// decoration (tools/ilt_oracle.py). BfmeStateBC was a private Open-BFME5 view
// with no evidence.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "../../../Libraries/Source/WWVegas/WWLib/string_base.h"

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class StateMachine;

// The same base chain as AIMoveAndTightenStateCtorThunk.cpp and
// AIMoveAndTightenStateDeletingDestructor.cpp (both linked at the 2026-12-09
// census): State and AIInternalMoveToState carry the virtual destructors, so
// this unit emits their ??_7AIMoveAndTightenState@@6B@, ??_G and implicit ??1
// copies instead of a table built on an invented anchor slot.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	State(StateMachine *machine, AsciiString name);

	virtual ~State();

private:
	unsigned char m_head[0x20];
};

class AIInternalMoveToState : public State
{
public:
	AIInternalMoveToState( StateMachine *machine, AsciiString name );
	virtual ~AIInternalMoveToState();

private:
	unsigned char m_body[0x2C];
};

class AIMoveAndTightenState : public AIInternalMoveToState
{
public:
	AIMoveAndTightenState(StateMachine *machine, const char *name);

	volatile int m_bfmeCountBC;		// +0x50
	volatile char m_bfmeFlagBC;		// +0x54
};

AIMoveAndTightenState::AIMoveAndTightenState(StateMachine *machine, const char *name)
	: AIInternalMoveToState(machine, AsciiString(name))
{
	m_bfmeFlagBC = 0;

	m_bfmeCountBC = 0;
}
