class BfmeFrameEG
{
public:
	int m_bfmeData[8];					// 32 bytes
};

class Gen_008D2B50
{
public:
	void bfmePush(void);

private:
	BfmeFrameEG m_bfmeCurrent;				// +0x000
	char m_bfmeGap[0x18];					// +0x020
	BfmeFrameEG m_bfmeStack[28];				// +0x038
	int m_bfmeTop;						// +0x3B8
};

// ?bfmePush@Gen_008D2B50@@QAEXXZ
void Gen_008D2B50::bfmePush(void)
{
	m_bfmeStack[m_bfmeTop] = m_bfmeCurrent;

	++m_bfmeTop;
}

class BfmeFrameDV
{
public:
	int m_bfmeData[8];					// 32 bytes
};

class Gen_008D2B80
{
public:
	void bfmePop(void);

private:
	BfmeFrameDV m_bfmeCurrent;				// +0x000
	char m_bfmeGap[0x18];					// +0x020
	BfmeFrameDV m_bfmeStack[28];				// +0x038
	int m_bfmeTop;						// +0x3B8
};

// ?bfmePop@Gen_008D2B80@@QAEXXZ
void Gen_008D2B80::bfmePop(void)
{
	--m_bfmeTop;

	m_bfmeCurrent = m_bfmeStack[m_bfmeTop];
}

class BfmeRecHE
{
public:
	int m_bfmeWords[6];
};

class Gen_008D2C80
{
public:
	void bfmePush(void);
private:
	int m_bfmeGap[8];							// +0x000
	BfmeRecHE m_bfmeCurrent;					// +0x020
	int m_bfmeGap2[128];						// +0x038
	BfmeRecHE m_bfmeSlots[16];					// +0x238
	int m_bfmeGap3;								// +0x3b8
	int m_bfmeCount;							// +0x3bc
};

void Gen_008D2C80::bfmePush(void)
{
	m_bfmeSlots[m_bfmeCount] = m_bfmeCurrent;
	++m_bfmeCount;
}

struct BfmeQ1206
{
	int m_bfme00;
	int m_bfme04;
	int m_bfme08;
	int m_bfme0c;
	int m_bfme10;
	int m_bfme14;
};

extern "C" BfmeQ1206 g_bfmeD1206 = {0};

class BfmeA1206
{
public:
	void bfmeGet1206(BfmeQ1206 *out);
	char m_bfmePad0[0x20];
	BfmeQ1206 m_bfme20;
	char m_bfmePad1[0x384];
	int m_bfme3bc;
};

void BfmeA1206::bfmeGet1206(BfmeQ1206 *out)
{
	if (m_bfme3bc > 0) {
		*out = m_bfme20;
		return;
	}

	*out = g_bfmeD1206;
}

struct BfmeQ1210
{
	int m_bfme00, m_bfme04, m_bfme08, m_bfme0c, m_bfme10, m_bfme14;
};

// Retail VA 0x013378A0 is the loader-installed handler cell (g_bfmeSlot26VB),
// not an import slot: `ff 15 a0 78 33 01` is a call through that pointer.
extern void (*g_bfmeSlot26VB)(void);
typedef void (__cdecl *RvaNotify1210)(BfmeQ1210 *a);

class BfmeA1210
{
public:
	void bfmePop1210();
	char m_bfmePad00[0x20];
	BfmeQ1210 m_bfme20;
	char m_bfmePad38[0x238 - 0x38];
	BfmeQ1210 m_bfme238[16];
	int m_bfme3b8;
	int m_bfme3bc;
};

void BfmeA1210::bfmePop1210()
{
	--m_bfme3bc;
	m_bfme20 = m_bfme238[m_bfme3bc];
	((RvaNotify1210)g_bfmeSlot26VB)(&m_bfme20);
}
