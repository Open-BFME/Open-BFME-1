// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
//
// AIBusyState: its constructor, its table at 0x01097AA0 and every body that table
// adds to State's. Slot names are confirmed by retail's thunk table; see
// targets/game/reverse/identity_evidence/01080770-state-virtual-table.md
//
// The AsciiString is the shim's rather than a hand-rolled four-byte stand-in.
// The temporary is passed by value, and only the StringBase-backed shim emits
// `mov [esp+8],esp` before `mov ecx,esp` the way retail does.
//
// The destructor is left implicit. Retail's 0x0017F340 is a bare jump to ~State,
// which is the compiler-generated shape, and the thunk table confirms the public
// ??1AIBusyState@@UAE@XZ and ??_GAIBusyState@@UAEPAXI@Z.
#include "Common/AsciiString.h"
#include "../../../Include/Common/State.h"

class AIBusyState : public State
{
public:
	AIBusyState( StateMachine *machine );

	virtual StateReturnType onEnter() { return STATE_CONTINUE; }	// 0x00171000
	virtual void onExit( StateExitType ) {}							// 0x00171010
	virtual StateReturnType update() { return STATE_CONTINUE; }		// 0x00171020
	virtual bool isBusy() const { return true; }					// 0x00171030

protected:
	virtual const char *GetSnapshotName() { return "AIBusyState"; }	// 0x00171040
	virtual void DoXfer( Xfer & ) {}								// 0x00171050
};

// ??0AIBusyState@@QAE@PAVStateMachine@@@Z
AIBusyState::AIBusyState(StateMachine *machine) :
	State(machine, "AIBusyState")
{
}
