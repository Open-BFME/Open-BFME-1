// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
//
// FailureState: its constructor, its table at 0x01097950 and every body that table
// adds to State's. Evidence:
// targets/game/reverse/identity_evidence/01097950-failurestate-virtual-table.md
//
// The AsciiString is the shim's, not a hand-rolled four-byte stand-in. The
// temporary is passed by value and only the StringBase-backed shim emits
// `mov [esp+8],esp` before `mov ecx,esp` the way retail does.
//
// The destructor is left implicit: retail's is a bare jump to ~State.
#include "Common/AsciiString.h"
#include "../../../Include/Common/State.h"

class FailureState : public State
{
public:
	FailureState( StateMachine *machine );

	virtual StateReturnType onEnter() { return STATE_FAILURE; }		// 0x00170E50
	virtual StateReturnType update() { return STATE_FAILURE; }			// 0x00170E60

protected:
	virtual void LoadPostProcess() {}									// 0x00170E70
	virtual const char *GetSnapshotName() { return "FailureState"; }	// 0x00170E80
	virtual void DoXfer( Xfer & ) {}									// 0x00170E90
};

// ??0FailureState@@QAE@PAVStateMachine@@@Z
FailureState::FailureState(StateMachine *machine) :
	State(machine, "FailureState")
{
}
