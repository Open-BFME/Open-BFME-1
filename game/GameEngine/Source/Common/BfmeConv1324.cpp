// Open-BFME5 conversions.

extern void *g_bfmeVftTVA[];

extern "C" __declspec(dllimport) void __stdcall CloseHandle(void *h);

// 0x007F0300 is the shared 7-byte store-imm teardown step (ledger:
// ?m@Gen_007f0300@@QAEXXZ); it is called on this inside the delete wrapper.
class Gen_007f0300
{
public:
	void m();
};

class BfmeThingTVA
{
public:
	void *bfmeDelTVA(unsigned char flags);
	void *m_bfmeVft;
	void *m_bfmeHandle;
};

void *BfmeThingTVA::bfmeDelTVA(unsigned char flags)
{
	void *h = m_bfmeHandle;
	m_bfmeVft = g_bfmeVftTVA;
	if (h)
		CloseHandle(h);
	reinterpret_cast<Gen_007f0300 *>(this)->m();
	if (flags & 1)
		::operator delete(this);
	return this;
}

extern "C" __declspec(dllimport) void __stdcall SysFreeString(void *h);
void bfmeFreeArrayTVB(void *p);

class BfmeThingTVB
{
public:
	void *bfmeDelTVB(unsigned char flags);
	void *m_bfmeObj;
	void *m_bfmeBuf;
};

void *BfmeThingTVB::bfmeDelTVB(unsigned char flags)
{
	if (m_bfmeObj)
		SysFreeString(m_bfmeObj);
	if (m_bfmeBuf)
		bfmeFreeArrayTVB(m_bfmeBuf);
	if (flags & 1)
		::operator delete(this);
	return this;
}

class BfmeSinkTVC
{
public:
	virtual void bfmeV0TVC() = 0;
	virtual void bfmeV1TVC() = 0;
	virtual void bfmeV2TVC() = 0;
	virtual void bfmeDropTVC(void *p, int f) = 0;
};

BfmeSinkTVC *bfmeGetTVC(void);
void bfmeFreeTVC(void *p, int n);

class BfmeThingTVC
{
public:
	void *bfmeDelTVC(unsigned char flags);
	int m_bfme00;
	int m_bfme04;
	void *m_bfmeItem;
};

void *BfmeThingTVC::bfmeDelTVC(unsigned char flags)
{
	bfmeGetTVC()->bfmeDropTVC(m_bfmeItem, 1);
	m_bfme04 = 0;
	m_bfme00 = 0;
	m_bfmeItem = 0;
	if (flags & 1)
		bfmeFreeTVC(this, 0xc);
	return this;
}
