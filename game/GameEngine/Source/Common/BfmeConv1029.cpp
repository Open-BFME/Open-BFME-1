// Open-BFME5 conversions.

extern "C" void *bfmeVft1029A[];

extern "C" void __identifier("??0Rva00899F00Base@@QAE@IH@Z")() throw(...);
class BfmeA1029
{
public:
	BfmeA1029 *bfmeGo1029A(int a);
	__forceinline void constructBase00899F00(int n, int m)
	{
		union { void (*symbol)(); void (BfmeA1029::*member)(int n, int m); } call;
		call.symbol = &__identifier("??0Rva00899F00Base@@QAE@IH@Z");
		(this->*call.member)(n, m);
	}

	void *m_bfmeVfptr;
	char m_bfmePad[0x1c];
	int m_bfmeVal;
};

BfmeA1029 *BfmeA1029::bfmeGo1029A(int a)
{
	constructBase00899F00(9, 8);
	m_bfmeVal = a;
	m_bfmeVfptr = bfmeVft1029A;
	return this;
}

extern "C" void __identifier("??0Rva007F01B0@@QAE@XZ")() throw(...);
class BfmeSub1029
{
public:
	__forceinline void construct007F01B0(void)
	{
		union { void (*symbol)(); void (BfmeSub1029::*member)(void); } call;
		call.symbol = &__identifier("??0Rva007F01B0@@QAE@XZ");
		(this->*call.member)();
	}
};

class BfmeB1029
{
public:
	BfmeB1029 *bfmeGo1029B(void);

	char m_bfmeFlag;
	char m_bfmePad[3];
	BfmeSub1029 m_bfmeSub;
	char m_bfmePad2[0xb];
	int m_bfmeX;
	int m_bfmeY;
};

BfmeB1029 *BfmeB1029::bfmeGo1029B(void)
{
	m_bfmeFlag = 0;
	m_bfmeSub.construct007F01B0();
	m_bfmeX = 0;
	m_bfmeY = 0;
	return this;
}

int GetGameLogicRandomValue(int lo, int hi, char *file, int line);

class BfmeC1029
{
public:
	int bfmeGo1029C(void);

	char m_bfmePad[0x14];
	int m_bfmeB;
	int m_bfmeA;
};

int BfmeC1029::bfmeGo1029C(void)
{
	return GetGameLogicRandomValue(0, m_bfmeA, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\LargeGroupAudioUpdate.cpp", 0x54) + m_bfmeB + 1;
}

void bfmeGo1071A(int a, char b);

class BfmeD1029
{
public:
	void bfmeGo1029D(int i, char v);

	char m_bfmePad[0x18];
	char m_bfmeBuf[1];
};

void BfmeD1029::bfmeGo1029D(int i, char v)
{
	bfmeGo1071A(i, v);
	m_bfmeBuf[i] = v;
}

void Rva007E8640Copy(char *dst, unsigned int dstSize, const char *src);

class BfmeE1029
{
public:
	void bfmeGo1029E(char *s, int n);

	char m_bfmePad[8];
	char m_bfmeBuf[0x1c];
	int m_bfmeN;
};

void BfmeE1029::bfmeGo1029E(char *s, int n)
{
	Rva007E8640Copy(m_bfmeBuf, 0x1c, s);
	m_bfmeN = n;
}

// Globals this unit owns, read from the retail image.
extern "C" void __identifier("?AddRef@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Release@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt08@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt0C@AptObject@@UAEHXZ")() throw(...);
extern "C" void __identifier("?slotAt10@AptObject@@UAEPAVAptValue@@H@Z")() throw(...);
extern "C" void __identifier("?slotAt14@AptObject@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?slotAt18@AptObject@@UAEHXZ")() throw(...);
extern "C" void __identifier("?slotAt1C@AptObject@@UAEHXZ")() throw(...);
extern "C" void __identifier("?slotAt20@AptObject@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?slotAt24@AptObject@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?slotAt28@AptObject@@UAEHHH@Z")() throw(...);
extern "C" void __identifier("?slotAt2C@AptValue@@UAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?slotAt30@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("??_GRva008CBAA0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slotAt38@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt3C@AptObject@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z")() throw(...);
extern "C" void __identifier("?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z")() throw(...);
extern "C" void __identifier("?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z")() throw(...);
extern "C" void __identifier("?lookup@Rva008A73E0Properties@@QAEPAURva00899560Value@@PAXPBUString008A73E0@@@Z")() throw(...);
extern "C" void __identifier("??_GRva008CBB50HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva00899FE0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
// retail 0x01137220: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * bfmeVftTB[19] =
{
	(void *)__identifier("?AddRef@AptValue@@UAEXXZ"),
	(void *)__identifier("?Release@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt08@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt0C@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt10@AptObject@@UAEPAVAptValue@@H@Z"),
	(void *)__identifier("?slotAt14@AptObject@@UAE_NXZ"),
	(void *)__identifier("?slotAt18@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt1C@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt20@AptObject@@UAEXH@Z"),
	(void *)__identifier("?slotAt24@AptObject@@UAE_NXZ"),
	(void *)__identifier("?slotAt28@AptObject@@UAEHHH@Z"),
	(void *)__identifier("?slotAt2C@AptValue@@UAE_NHHH@Z"),
	(void *)__identifier("?slotAt30@AptValue@@UAEXXZ"),
	(void *)__identifier("??_GRva008CBAA0HeaderedDeleting@@UAEPAXI@Z"),
	(void *)__identifier("?slotAt38@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt3C@AptObject@@UAEXXZ"),
	(void *)__identifier("?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z"),
	(void *)__identifier("?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z"),
	(void *)__identifier("?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z")
};
// retail 0x01137270: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * bfmeVftTG[19] =
{
	(void *)__identifier("?AddRef@AptValue@@UAEXXZ"),
	(void *)__identifier("?Release@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt08@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt0C@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt10@AptObject@@UAEPAVAptValue@@H@Z"),
	(void *)__identifier("?slotAt14@AptObject@@UAE_NXZ"),
	(void *)__identifier("?slotAt18@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt1C@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt20@AptObject@@UAEXH@Z"),
	(void *)__identifier("?slotAt24@AptObject@@UAE_NXZ"),
	(void *)__identifier("?lookup@Rva008A73E0Properties@@QAEPAURva00899560Value@@PAXPBUString008A73E0@@@Z"),
	(void *)__identifier("?slotAt2C@AptValue@@UAE_NHHH@Z"),
	(void *)__identifier("?slotAt30@AptValue@@UAEXXZ"),
	(void *)__identifier("??_GRva008CBB50HeaderedDeleting@@UAEPAXI@Z"),
	(void *)__identifier("?slotAt38@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt3C@AptObject@@UAEXXZ"),
	(void *)__identifier("?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z"),
	(void *)__identifier("?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z"),
	(void *)__identifier("?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z")
};
// retail 0x01136128: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * bfmeVft1029A[19] =
{
	(void *)__identifier("?AddRef@AptValue@@UAEXXZ"),
	(void *)__identifier("?Release@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt08@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt0C@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt10@AptObject@@UAEPAVAptValue@@H@Z"),
	(void *)__identifier("?slotAt14@AptObject@@UAE_NXZ"),
	(void *)__identifier("?slotAt18@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt1C@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt20@AptObject@@UAEXH@Z"),
	(void *)__identifier("?slotAt24@AptObject@@UAE_NXZ"),
	(void *)__identifier("?slotAt28@AptObject@@UAEHHH@Z"),
	(void *)__identifier("?slotAt2C@AptValue@@UAE_NHHH@Z"),
	(void *)__identifier("?slotAt30@AptValue@@UAEXXZ"),
	(void *)__identifier("??_GRva00899FE0HeaderedDeleting@@UAEPAXI@Z"),
	(void *)__identifier("?slotAt38@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt3C@AptObject@@UAEXXZ"),
	(void *)__identifier("?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z"),
	(void *)__identifier("?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z"),
	(void *)__identifier("?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z")
};
