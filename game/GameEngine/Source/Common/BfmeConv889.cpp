struct BfmeItemEZA
{
	void bfmeRunEZA();
};

struct BfmeNodeEZA
{
	BfmeNodeEZA *m_bfmeNext;
	unsigned char m_bfmePad[4];
	BfmeItemEZA *m_bfmeItem;
};

struct BfmeThingEZA
{
	void bfmeGoEZA();
	unsigned char m_bfmeHead[0x288];
	BfmeNodeEZA *m_bfmeList;
};



struct BfmeResEZC
{
	unsigned char m_bfmeHead[8];
	float m_bfmeF;
};

class BfmeSubEZC
{
public:
	BfmeResEZC *bfmeFindEZC(void *a);
};

struct BfmeThingEZC
{
	float bfmeGoEZC(void *a);
	unsigned char m_bfmeHead[0x1d8];
	BfmeSubEZC m_bfmeSub;
};

struct BfmeSubEZF
{
	unsigned char m_bfmeHead[4];
};

struct BfmeArgEZF
{
	unsigned char m_bfmeHead[0x38];
	BfmeSubEZF m_bfmeSub;
};

class BfmeGlobEZF
{
public:
	void bfmeRunEZF();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00009ec1@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunEZF@BfmeGlobEZF@@QAEXXZ=?j_00009ec1@@YAXXZ")
};

class ControlBar;

extern ControlBar *TheControlBar;
// Retail calls the five-byte ILT entry for 0x108520 with this signature.
void j_0001b6d0();
typedef bool (__stdcall *BfmeAskEZFCall)(int k, BfmeSubEZF *s);

void __stdcall bfmeGoEZF(BfmeArgEZF *a)
{
	if (a && reinterpret_cast<BfmeAskEZFCall>(j_0001b6d0)(3, &a->m_bfmeSub))
		((BfmeGlobEZF *)TheControlBar)->bfmeRunEZF();
}

struct BfmeItemEZG
{
	virtual void bfmeDelEZG(int f);
};

struct BfmeThingEZG
{
	void bfmeGoEZG();
	BfmeItemEZG *m_bfmeArr[0x6d];
};

void BfmeThingEZG::bfmeGoEZG()
{
	for (int i = 0; i < 0x6d; ++i)
	{
		BfmeItemEZG *p = m_bfmeArr[i];
		if (p)
		{
			p->bfmeDelEZG(1);
			m_bfmeArr[i] = 0;
		}
	}
}
