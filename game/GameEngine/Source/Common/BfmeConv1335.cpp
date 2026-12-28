// Open-BFME5 conversions.

struct BfmeGuidUKA
{
	char m_bfmeBytes[16];
};

extern "C" BfmeGuidUKA __identifier("?g_bfmeIidTSA@@3UBfmeGuidTSA@@A");
#define g_bfmeIidUKA __identifier("?g_bfmeIidTSA@@3UBfmeGuidTSA@@A")

class BfmeThingUKA;

struct BfmeVtUKA
{
	void *m_bfmeSlot0;
	void *m_bfmeSlot1;
	void *m_bfmeSlot2;
	void *m_bfmeSlot3;
	void *m_bfmeSlot4;
	void *m_bfmeSlot5;
	void *m_bfmeSlot6;
	long (__stdcall *m_bfmeCallUKA)(BfmeThingUKA *self, void *a);
};

// COM support library (comsupp.lib, MSVC 7.1) diagnostic helper: retail calls
// 0x00AFD550 with the failing HRESULT, the object and the interface IID.
struct IUnknown;
struct _GUID;

extern void __stdcall _com_issue_errorex(long hr, IUnknown *o,
	const _GUID &iid);

class BfmeThingUKA
{
public:
	long bfmeGoUKA(void *a);
	BfmeVtUKA *m_bfmeVt;
};

long BfmeThingUKA::bfmeGoUKA(void *a)
{
	long hr = m_bfmeVt->m_bfmeCallUKA(this, a);
	if (hr < 0)
		_com_issue_errorex(hr, (IUnknown *)this,
			reinterpret_cast<const _GUID &>(g_bfmeIidUKA));
	return hr;
}

float g_bfmeKUKC = 5.0f; // 0x010E8F14

class BfmeThingUKC
{
public:
	void bfmeGoUKC(int n);
	char m_bfmePad[0x20];
	int m_bfme20;
	int m_bfme24;
};

void BfmeThingUKC::bfmeGoUKC(int n)
{
	m_bfme20 = 0;
	m_bfme24 = (int)(n * g_bfmeKUKC);
}

struct BfmeCfgUKD
{
	char m_bfmePad[0x30];
	int m_bfmeMode;
	char m_bfmePad2[4];
	float m_bfmeRate;
};

class GameEngine;
extern GameEngine *TheGameEngine;


class BfmeThingUKD
{
public:
	int bfmeGoUKD();
	char m_bfmePad[0x14];
	float m_bfmeBase;
	float m_bfmeStep;
	char m_bfmePad2[0x28];
	float m_bfmeAcc;
};

int BfmeThingUKD::bfmeGoUKD()
{
	if ((*reinterpret_cast<BfmeCfgUKD **>(&TheGameEngine))->m_bfmeMode == 1)
		m_bfmeAcc = m_bfmeBase;
	return (int)((*reinterpret_cast<BfmeCfgUKD **>(&TheGameEngine))->m_bfmeRate * m_bfmeStep + m_bfmeAcc);
}
