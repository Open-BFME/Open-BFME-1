class BfmeSubZH
{
public:
	virtual void bfmeV0ZH();
	virtual void bfmeV1ZH();
	virtual void bfmeV2ZH();
	virtual void bfmeFinishZH();

	void bfmeTakeZH(void *value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00029519@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeTakeZH@BfmeSubZH@@QAEXPAX@Z=?j_00029519@@YAXXZ")
	void bfmeStepZH();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000107c6@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeStepZH@BfmeSubZH@@QAEXXZ=?j_000107c6@@YAXXZ")
};

class BfmeArgZH
{
public:
	unsigned char m_bfmeHeadZH[4];
	int m_bfmeKindZH;
	unsigned char m_bfmePadZH[4];
	void *m_bfmeValueZH;
};

class BfmeOwnerZH
{
public:
	char bfmeSetZH(BfmeArgZH *arg, void *value);

	unsigned char m_bfmeHeadZH[0x16c];
	BfmeSubZH m_bfmeSubZH;
};

char BfmeOwnerZH::bfmeSetZH(BfmeArgZH *arg, void *value)
{
	arg->m_bfmeValueZH = value;

	if (arg->m_bfmeKindZH == 5)
		m_bfmeSubZH.bfmeTakeZH(value);

	m_bfmeSubZH.bfmeStepZH();
	m_bfmeSubZH.bfmeFinishZH();

	return 1;
}
