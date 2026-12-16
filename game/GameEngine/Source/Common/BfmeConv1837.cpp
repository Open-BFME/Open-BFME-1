// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeApplyXA@BfmeStateXA@@QAEXPAXH@Z=?j_00047807@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeNotifyXA@@YGXH@Z=?j_00010aa0@@YAXXZ")
void __stdcall bfmeNotifyXA(int kind);
void __cdecl bfmeReleaseXA(void *item);
// Nothing defines this name; its pin is the five-byte ILT ?j_00012e90@@YAXXZ, a matched
// gen-thunk that pin_consistency routes to the body the call was byte-matched
// against, so bind it there.
#pragma comment(linker, "/alternatename:?bfmeReleaseXA@@YAXPAX@Z=?j_00012e90@@YAXXZ")

class BfmeStateXA
{
public:
	void bfmeStepXA(void *unused);

	void bfmeApplyXA(void *item, int kind);
	void bfmeFlushXA();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00014182@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeFlushXA@BfmeStateXA@@QAEXXZ=?j_00014182@@YAXXZ")
	void bfmeDoneXA();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00004156@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeDoneXA@BfmeStateXA@@QAEXXZ=?j_00004156@@YAXXZ")

	unsigned char m_bfmeHeadXA[0x40];
	void *m_bfmeFirstXA;
	void *m_bfmeSecondXA;
	unsigned char m_bfmeMidXA[0x5c];
	int m_bfmeModeXA;
};

void BfmeStateXA::bfmeStepXA(void *unused)
{
	switch (m_bfmeModeXA)
	{
	case 1:
		bfmeApplyXA(m_bfmeFirstXA, 1);
		break;
	case 2:
		bfmeApplyXA(m_bfmeSecondXA, 2);
		break;
	case 3:
		bfmeNotifyXA(1);
		break;
	}

	bfmeFlushXA();
	bfmeReleaseXA(m_bfmeSecondXA);
	bfmeDoneXA();
}
