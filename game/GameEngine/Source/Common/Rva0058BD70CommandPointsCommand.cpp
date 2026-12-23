// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeDo977B@BfmeMgr977@@QAEXHPAX@Z=?j_0003bccd@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeFind977B@BfmeMgr977@@QAEPAXPAVBfmeB977@@@Z=?j_0003b59d@@YAXXZ")
//
// Fuzzy twin (r0.895) of BfmeConv977.cpp's bfmeUpdateMaxPowerCommand
// (retail 0x0058C050, "NonCommand_MaxEvenstarPower"/"NonCommand_MaxRingPower"):
// the same ternary-string / find-then-do shape, but this body is a THISCALL
// member (not a stdcall free function taking an unused arg), it guards the
// whole thing on a this-relative pointer's first int being non-negative, and
// its string choice depends on a global object's two flag bytes at +0x2C/
// +0x2D (`g && g->flagA && g->flagB`) rather than a single bool. The two
// literal names -- "NonCommand_CommandPoints" and
// "NonCommand_CommandPointsLivingWorld" -- are read straight off
// targets/game/reverse/string_xrefs.tsv for this RVA. `TheControlBar` (0x012F33F8) is the
// real global per symbols.csv; `Glo012F1028` (0x012F1028) is address-derived,
// its type and the this-relative guard pointer are not recovered.

class BfmeB977;

class BfmeMgr977
{
public:
	void *bfmeFind977B(BfmeB977 *b);
	void bfmeDo977B(int a, void *x);
};

// Retail global 0x012F33F8; the canonical mangled spelling is
// ?TheControlBar@@3PAVControlBar@@A, so the pointee must be the real
// ControlBar and only the calls need the TU-local view of it.
class ControlBar;
extern ControlBar *TheControlBar;			// 0x012F33F8

class Glo012F1028Type
{
public:
	char m_pad[0x2c];
	char m_flagA;			// +0x2c
	char m_flagB;			// +0x2d
};

// Retail 0x012F1028 is EA's TheLivingWorldLogic (data_rows.csv owns
// ?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A, LivingWorldLogic.cpp); the
// Glo012F1028 spelling is only a pin nothing defines.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
#define Glo012F1028 ( reinterpret_cast<Glo012F1028Type *>( TheLivingWorldLogic ) )

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString(const char *text);
	void releaseBuffer();

private:
	char *m_data;
};

// Destroys through a differently named helper so this TU emits no colliding
// ??1BFMERetailAsciiString@@QAE@XZ COMDAT (retail keeps the 0x0000D828 carve).
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString(const char *text) : BFMERetailAsciiString(text) {}
	__forceinline ~BfmeRetString() { releaseBuffer(); }
};

class Gen0058BD70
{
public:
	void handle(int unused);

private:
	int *m_0;			// this+0x0
};

// ?handle@Gen0058BD70@@QAEXH@Z
void Gen0058BD70::handle(int unused)
{
	if (*m_0 < 0)
		return;

	Glo012F1028Type *g = Glo012F1028;
	const char *name = (g && g->m_flagA && g->m_flagB)
		? "NonCommand_CommandPointsLivingWorld" : "NonCommand_CommandPoints";

	void *command;
	{
		BfmeRetString label(name);
		command = ((BfmeMgr977 *)TheControlBar)->bfmeFind977B((BfmeB977 *)&label);
	}

	if (command)
		((BfmeMgr977 *)TheControlBar)->bfmeDo977B(0, command);
}
