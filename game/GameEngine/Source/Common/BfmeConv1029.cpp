// Open-BFME5 conversions.

extern "C" void *bfmeVft1029A[];

class BfmeA1029
{
public:
	BfmeA1029 *bfmeGo1029A(int a);
	void bfmeBase1029(int n, int m);

	void *m_bfmeVfptr;
	char m_bfmePad[0x1c];
	int m_bfmeVal;
};

BfmeA1029 *BfmeA1029::bfmeGo1029A(int a)
{
	bfmeBase1029(9, 8);
	m_bfmeVal = a;
	m_bfmeVfptr = bfmeVft1029A;
	return this;
}

class BfmeSub1029
{
public:
	void bfmeInit1029(void);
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
	m_bfmeSub.bfmeInit1029();
	m_bfmeX = 0;
	m_bfmeY = 0;
	return this;
}

int bfmeCount1029(int a, int b, char *f, int n);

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
	return bfmeCount1029(0, m_bfmeA, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\LargeGroupAudioUpdate.cpp", 0x54) + m_bfmeB + 1;
}

void bfmeNote1029(int i, char v);

class BfmeD1029
{
public:
	void bfmeGo1029D(int i, char v);

	char m_bfmePad[0x18];
	char m_bfmeBuf[1];
};

void BfmeD1029::bfmeGo1029D(int i, char v)
{
	bfmeNote1029(i, v);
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
extern "C" void __identifier("?bfmeBump@Gen_008991B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ")() throw(...);
extern "C" void __identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?getBit8@Rva008993E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva008994A0True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("??_GRva008CBAA0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?process@Rva00899460Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?notify@Q4Base00D35D68@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z")() throw(...);
extern "C" void __identifier("?contains@Rva008994D0@@QAE_NPAI@Z")() throw(...);
extern "C" void __identifier("?lookup@Rva008A73E0Properties@@QAEPAURva00899560Value@@PAXPBUString008A73E0@@@Z")() throw(...);
extern "C" void __identifier("??_GRva008CBB50HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva00899FE0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
// retail 0x01137220: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * bfmeVftTB[19] =
{
	(void *)__identifier("?bfmeBump@Gen_008991B0@@QAEXXZ"),
	(void *)__identifier("?release@Rva00899560Value@@UAEXXZ"),
	(void *)__identifier("?invoke@Rva00891810Object@@QAEXXZ"),
	(void *)__identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ"),
	(void *)__identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z"),
	(void *)__identifier("?value@Rva00899480True@@QBE_NXZ"),
	(void *)__identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ"),
	(void *)__identifier("?getBit8@Rva008993E0Owner@@QAEHXZ"),
	(void *)__identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z"),
	(void *)__identifier("?value@Rva008994A0True@@QBE_NXZ"),
	(void *)__identifier("?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z"),
	(void *)__identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z"),
	(void *)__identifier("?apply@Rva008918A0@@QAEXXZ"),
	(void *)__identifier("??_GRva008CBAA0HeaderedDeleting@@UAEPAXI@Z"),
	(void *)__identifier("?Rva008918B0Noop@@YAXXZ"),
	(void *)__identifier("?process@Rva00899460Object@@QAEXXZ"),
	(void *)__identifier("?notify@Q4Base00D35D68@@QAEXHH@Z"),
	(void *)__identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z"),
	(void *)__identifier("?contains@Rva008994D0@@QAE_NPAI@Z")
};
// retail 0x01137270: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * bfmeVftTG[19] =
{
	(void *)__identifier("?bfmeBump@Gen_008991B0@@QAEXXZ"),
	(void *)__identifier("?release@Rva00899560Value@@UAEXXZ"),
	(void *)__identifier("?invoke@Rva00891810Object@@QAEXXZ"),
	(void *)__identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ"),
	(void *)__identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z"),
	(void *)__identifier("?value@Rva00899480True@@QBE_NXZ"),
	(void *)__identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ"),
	(void *)__identifier("?getBit8@Rva008993E0Owner@@QAEHXZ"),
	(void *)__identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z"),
	(void *)__identifier("?value@Rva008994A0True@@QBE_NXZ"),
	(void *)__identifier("?lookup@Rva008A73E0Properties@@QAEPAURva00899560Value@@PAXPBUString008A73E0@@@Z"),
	(void *)__identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z"),
	(void *)__identifier("?apply@Rva008918A0@@QAEXXZ"),
	(void *)__identifier("??_GRva008CBB50HeaderedDeleting@@UAEPAXI@Z"),
	(void *)__identifier("?Rva008918B0Noop@@YAXXZ"),
	(void *)__identifier("?process@Rva00899460Object@@QAEXXZ"),
	(void *)__identifier("?notify@Q4Base00D35D68@@QAEXHH@Z"),
	(void *)__identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z"),
	(void *)__identifier("?contains@Rva008994D0@@QAE_NPAI@Z")
};
// retail 0x01136128: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * bfmeVft1029A[19] =
{
	(void *)__identifier("?bfmeBump@Gen_008991B0@@QAEXXZ"),
	(void *)__identifier("?release@Rva00899560Value@@UAEXXZ"),
	(void *)__identifier("?invoke@Rva00891810Object@@QAEXXZ"),
	(void *)__identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ"),
	(void *)__identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z"),
	(void *)__identifier("?value@Rva00899480True@@QBE_NXZ"),
	(void *)__identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ"),
	(void *)__identifier("?getBit8@Rva008993E0Owner@@QAEHXZ"),
	(void *)__identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z"),
	(void *)__identifier("?value@Rva008994A0True@@QBE_NXZ"),
	(void *)__identifier("?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z"),
	(void *)__identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z"),
	(void *)__identifier("?apply@Rva008918A0@@QAEXXZ"),
	(void *)__identifier("??_GRva00899FE0HeaderedDeleting@@UAEPAXI@Z"),
	(void *)__identifier("?Rva008918B0Noop@@YAXXZ"),
	(void *)__identifier("?process@Rva00899460Object@@QAEXXZ"),
	(void *)__identifier("?notify@Q4Base00D35D68@@QAEXHH@Z"),
	(void *)__identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z"),
	(void *)__identifier("?contains@Rva008994D0@@QAE_NPAI@Z")
};
