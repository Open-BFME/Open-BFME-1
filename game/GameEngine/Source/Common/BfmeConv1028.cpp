// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeBase1028@BfmeA1028@@QAEXH@Z=??0ThreadClass@@QAE@PBD@Z")
#pragma comment(linker, "/alternatename:?bfmeFill1028@BfmeSub1028@@QAEXPAH0@Z=?insert_unique@?$_Rb_tree@W4Rva00768A00Key@@W41@U?$_Identity@W4Rva00768A00Key@@@_STL@@U?$less@W4Rva00768A00Key@@@3@V?$allocator@W4Rva00768A00Key@@@3@@_STL@@QAE?AU?$pair@U?$_Rb_tree_iterator@W4Rva00768A00Key@@U?$_Nonconst_traits@W4Rva00768A00Key@@@_STL@@@_STL@@_N@2@ABW4Rva00768A00Key@@@Z")
#pragma comment(linker, "/alternatename:?bfmeReport1028@@YAXHHPADH@Z=?GetGameClientRandomValue@@YAHHHPADH@Z")
#pragma comment(linker, "/alternatename:?bfmeSet1028@BfmeSet1028@@QAEXH@Z=?Set_Font@Render2DSentenceClass@@QAEXPAVFontCharsClass@@@Z")
// Open-BFME5 conversions.

// Retail 0x0111A174 is PingThreadClass's vftable: three slots, ended by a zero
// dword. No object emits ??_7PingThreadClass: nothing in the tree constructs the
// class, so the table is defined here once for this unit and
// Pinger_startThreads.cpp. Slot 0 is the deleting destructor 0x0065EA50, slot 1
// ThreadClass::Execute 0x009DB650 and slot 2 PingThreadClass::Thread_Function
// 0x00660C00; slots 0 and 2 name the link thunk they hold, by its ledger row.
extern void j_0001b310();
extern "C" void __identifier("?Execute@ThreadClass@@UAEXXZ")();
extern void j_00043fe5();
extern "C" void *const bfmeVft1028A[] = {
	reinterpret_cast<void *>(&j_0001b310),
	reinterpret_cast<void *>(&__identifier("?Execute@ThreadClass@@UAEXXZ")),
	reinterpret_cast<void *>(&j_00043fe5),
};

class BfmeA1028
{
public:
	BfmeA1028 *bfmeGo1028A(int a);
	void bfmeBase1028(int n);

	void *m_bfmeVfptr;
	char m_bfmePad[0x4c];
	int m_bfmeVal;
};

BfmeA1028 *BfmeA1028::bfmeGo1028A(int a)
{
	bfmeBase1028(0);
	m_bfmeVal = a;
	m_bfmeVfptr = (void *)bfmeVft1028A;
	return this;
}

void bfmeReport1028(int a, int b, char *t, int n);

void __stdcall bfmeGo1028B(int a)
{
	bfmeReport1028(0, a - 1, "F:\\bfme\\Code\\gameenginedevice\\Source\\W3DDevice\\GameClient\\Drawable\\W3DScriptedModelDraw.cpp", 0x2432);
}

class BfmeSub1028
{
public:
	void bfmeFill1028(int *t, int *a);
};

class BfmeD1028
{
public:
	void bfmeGo1028D(int a);

	char m_bfmePad[0x80];
	BfmeSub1028 m_bfmeSub;
};

void BfmeD1028::bfmeGo1028D(int a)
{
	int tmp[2];

	m_bfmeSub.bfmeFill1028(tmp, &a);
}

struct BfmeQ1028
{
	char m_bfmePad[0x14];
	int m_bfmeVal;
};

class BfmeSet1028
{
public:
	void bfmeSet1028(int v);
};

class BfmeE1028
{
public:
	void bfmeGo1028E(BfmeQ1028 *q);

	char m_bfmePad[4];
	BfmeSet1028 m_bfmeSub;
	char m_bfmePad2[0xd7];
	char m_bfmeFlag;
};

void BfmeE1028::bfmeGo1028E(BfmeQ1028 *q)
{
	m_bfmeSub.bfmeSet1028(q->m_bfmeVal);
	m_bfmeFlag = 1;
}

class BfmeSink1028
{
public:
	void bfmeSend1028(int a, int *b, int *c);
};

struct BfmeOwn1028
{
	char m_bfmePad[0x20];
	BfmeSink1028 *m_bfmeSink;
};

class BfmeH1028
{
public:
	void bfmeGo1028H(void);

	char m_bfmePad[4];
	BfmeOwn1028 *m_bfmeOwner;
	int m_bfmeA;
	int m_bfmeB;
	char m_bfmePad2[0x3c];
	int m_bfmeState;
	char m_bfmePad3[0x10];
	int m_bfmeArg;
};

void BfmeH1028::bfmeGo1028H(void)
{
	m_bfmeState = -2;
	m_bfmeOwner->m_bfmeSink->bfmeSend1028(m_bfmeArg, &m_bfmeB, &m_bfmeA);
}
