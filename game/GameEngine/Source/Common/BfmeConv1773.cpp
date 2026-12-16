// Retail vtable 0x0107C7D0: BfmeParserBindingBaseVE's vftable, i.e.
// ??_7BfmeParserBindingBaseVE@@6B@ (targets/game/reverse/dir32_addresses.csv).
// The declaration carries no C++ name: __identifier spells the retail symbol
// exactly, so the store below references the defining name.
extern "C" int __identifier("??_7BfmeParserBindingBaseVE@@6B@")[];

class BfmeTargetCN
{
public:
	char bfmeStepCN(int flag);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00028bfa@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeStepCN@BfmeTargetCN@@QAEDH@Z=?j_00028bfa@@YAXXZ")
};

class BfmeInnerCN
{
public:
	void bfmeCloseCN(void *value);

	int m_bfmeDataCN;
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0000871a@@YAXXZ
// (game/gen_small/thunks_003.cpp, matched gen-thunk, target 0x00502610), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeCloseCN@BfmeInnerCN@@QAEXPAX@Z=?j_0000871a@@YAXXZ")

class BfmeScopeCO
{
public:
	BfmeScopeCO(void *owner, BfmeTargetCN *target, void *value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001f438@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0BfmeScopeCO@@QAE@PAXPAVBfmeTargetCN@@0@Z=?j_0001f438@@YAXXZ")
	~BfmeScopeCO()
	{
		m_bfmeVfCO = __identifier("??_7BfmeParserBindingBaseVE@@6B@");

		m_bfmeInnerCO->bfmeCloseCN(m_bfmeArgCO);
	}

	int *m_bfmeVfCO;
	BfmeInnerCN *m_bfmeInnerCO;
	void *m_bfmeArgCO;
	int m_bfmePadCO[2];
};

class BfmeOwnCO
{
public:
	char bfmeGuardedCO(BfmeTargetCN *target, void *value);
};

char BfmeOwnCO::bfmeGuardedCO(BfmeTargetCN *target, void *value)
{
	BfmeScopeCO scope(this, target, value);

	return target->bfmeStepCN(0);
}
