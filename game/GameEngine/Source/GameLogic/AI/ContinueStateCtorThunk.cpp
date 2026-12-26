// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
//
// ContinueState: its constructor, its table at 0x010979B8 and every body that table
// adds to State's. Evidence:
// targets/game/reverse/identity_evidence/010979b8-continuestate-virtual-table.md
//
// The AsciiString is the shim's, not a hand-rolled four-byte stand-in. The
// temporary is passed by value and only the StringBase-backed shim emits
// `mov [esp+8],esp` before `mov ecx,esp` the way retail does.
//
// The destructor is left implicit: retail's is a bare jump to ~State.
#include "Common/AsciiString.h"
#include "../../../Include/Common/State.h"

class ContinueState : public State
{
public:
	ContinueState( StateMachine *machine );

	virtual StateReturnType onEnter() { return STATE_CONTINUE; }		// 0x00170EE0
	virtual StateReturnType update() { return STATE_CONTINUE; }			// 0x00170EF0

protected:
	virtual void LoadPostProcess() {}									// 0x00170F00
	virtual const char *GetSnapshotName() { return "ContinueState"; }	// 0x00170F10
	virtual void DoXfer( Xfer & ) {}									// 0x00170F20
};

// ??0ContinueState@@QAE@PAVStateMachine@@@Z
ContinueState::ContinueState(StateMachine *machine) :
	State(machine, "ContinueState")
{
}
