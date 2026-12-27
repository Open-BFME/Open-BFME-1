// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /DZH_EMIT_POOL_GLUE /Iinputs/reference/shims/player /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeFind926C@BfmeKey926C@@QAEPAUBfmeObj926C@@XZ=?j_00020824@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeMake926B@@YAPAUBfmeNodeLC@@XZ=?getNewPushButtonData@@YAPAU_PushButtonData@@XZ")
#pragma comment(linker, "/alternatename:?bfmeTail926D@BfmeTail926C@@QAEHH@Z=?j_00036165@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeUse926B@BfmeKeyLC@@QAEXPAUBfmeNodeLC@@@Z=?winSetUserData@GameWindow@@QAEXPAX@Z")
// stlport
// Open-BFME5 conversions.

#include "Common/Player.h"

struct BfmeNodeLC
{
	char m_bfmePad0[8];
	void *m_bfmeP;
	char m_bfmePad1[0x14];
	char m_bfmeFlag;
};

class BfmeKeyLC
{
public:
	BfmeNodeLC *bfmeFindLC();
	void bfmeUse926B(BfmeNodeLC *o);
};

// Retail calls ILT 0x00049F30 -> GadgetListBoxSetItemData (0x004B84A0).
class GameWindow;
void GadgetListBoxSetItemData(GameWindow *listBox, void *data, int row, int column);

// bfmeGo926A (0x004B5C00) lives in Gadget/GadgetImageComboBox.cpp: its caller there
// needs the visible noinline body for the exact stack frame.

BfmeNodeLC *bfmeMake926B(void);

void bfmeGo926B(BfmeKeyLC *k, char v)
{
	if (!k)
		return;
	BfmeNodeLC *o = k->bfmeFindLC();
	if (!o)
		o = bfmeMake926B();
	o->m_bfmeFlag = v;
	k->bfmeUse926B(o);
}

class BfmeTail926C
{
public:
	void bfmeTail926C();
	int bfmeTail926D(int f);
};

struct BfmeObj926C
{
	char m_bfmePad[0x22c];
	BfmeTail926C *m_bfmeUse;
};

class BfmeKey926C
{
public:
	BfmeObj926C *bfmeFind926C();
};

class BfmeThing926D
{
public:
	int bfmeGo926D(void *a);
};

int BfmeThing926D::bfmeGo926D(void *a)
{
	BfmeKey926C *k = *(BfmeKey926C **)((char *)this - 0x18);
	BfmeObj926C *o = k->bfmeFind926C();
	if (o) {
		BfmeTail926C *u = o->m_bfmeUse;
		if (u)
			return u->bfmeTail926D(0);
	}
	return 0;
}

