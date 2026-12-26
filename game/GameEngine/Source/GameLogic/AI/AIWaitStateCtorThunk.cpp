// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
//
// AIWaitState: its constructor, its table at 0x01097CD8, and the bodies that table
// adds to State's, except update, which is in AIStates.cpp. Evidence:
// targets/game/reverse/identity_evidence/01097cd8-aiwaitstate-virtual-table.md
//
// The AsciiString is the shim's, not a hand-rolled four-byte stand-in. The
// temporary is passed by value and only the StringBase-backed shim emits
// `mov [esp+8],esp` before `mov ecx,esp` the way retail does.
//
// The destructor is left implicit: retail's is a bare jump to ~State.
#include "Common/AsciiString.h"
#include "../../../Include/Common/State.h"

class AIWaitState : public State
{
public:
	AIWaitState( StateMachine *machine );

	virtual StateReturnType update();									// 0x0016C980

protected:
	virtual const char *GetSnapshotName() { return "AIWaitState"; }		// 0x00171230
	virtual void DoXfer( Xfer & ) {}									// 0x00171240
};

// ??0AIWaitState@@QAE@PAVStateMachine@@@Z
AIWaitState::AIWaitState(StateMachine *machine) :
	State(machine, "AIWaitState")
{
}
