class BfmeOtherDOH;

class BfmeSubDOH
{
public:
	void bfmeCallDOH(BfmeOtherDOH *other);
// Nothing defines this name; its pin is the ILT ?j_00034045@@YAXXZ
// (gen-thunk thunks_024.cpp; target 0x0056f710), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeCallDOH@BfmeSubDOH@@QAEXPAVBfmeOtherDOH@@@Z=?j_00034045@@YAXXZ")

};

class BfmeOtherDOH
{
	unsigned char m_bfmeHead[4];
};

class BfmeThingDOH
{
public:
	BfmeOtherDOH *bfmeGoDOH(BfmeOtherDOH *other);
	unsigned char m_bfmeHead[4];
	BfmeSubDOH *m_bfmeSub;
};

BfmeOtherDOH *BfmeThingDOH::bfmeGoDOH(BfmeOtherDOH *other)
{
	volatile int tmp = 0;
	m_bfmeSub->bfmeCallDOH(other);
	return other;
}
