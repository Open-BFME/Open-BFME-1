class BfmeXCQE;

class BfmeArgCQE
{
public:
	virtual void bfmeSpareCQE0();
	virtual void bfmeSpareCQE1();
	virtual void bfmeSpareCQE2();
	virtual void bfmeSpareCQE3();
	virtual void bfmeSpareCQE4();
	virtual void bfmeSpareCQE5();
	virtual void bfmeSpareCQE6();
	virtual void bfmeSpareCQE7();
	virtual void bfmeSpareCQE8();
	virtual void bfmeSpareCQE9();
	virtual BfmeXCQE *bfmeGetCQE();
};

class BfmeXCQE
{
public:
	char bfmeKindCQE();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00012e3b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeKindCQE@BfmeXCQE@@QAEDXZ=?j_00012e3b@@YAXXZ")
	void bfmeRunCQE(int value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00008337@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunCQE@BfmeXCQE@@QAEXH@Z=?j_00008337@@YAXXZ")
};

class BfmeSubCQE
{
public:
	void bfmeAddCQE(BfmeArgCQE *what);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00005c22@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeAddCQE@BfmeSubCQE@@QAEXPAVBfmeArgCQE@@@Z=?j_00005c22@@YAXXZ")
};

class BfmeThingCQE
{
public:
	void bfmeGoCQE(BfmeArgCQE *what);
	unsigned char m_bfmeHead[0x20];
	BfmeSubCQE m_bfmeSub;
};

void BfmeThingCQE::bfmeGoCQE(BfmeArgCQE *what)
{
	m_bfmeSub.bfmeAddCQE(what);
	BfmeXCQE *x = what->bfmeGetCQE();
	if (x == 0)
		return;
	if (x->bfmeKindCQE() != 1)
		return;
	x->bfmeRunCQE(0);
}
