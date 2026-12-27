extern "C" void __identifier("?Render_Obj_Exists_Impl@AssetManagerImpl@@QAE_NPBD@Z")() throw(...);
// Open-BFME5 conversions.

class BfmeB1025
{
public:
	virtual void bfmeVB01025();
	virtual void bfmeVB11025();
	virtual void bfmeVB21025();
	virtual void bfmeVB31025();
	virtual void bfmeVB41025();
	virtual void bfmeVB51025();
	virtual void bfmeVB61025();
	virtual void bfmeVB71025();
	virtual void bfmeVB81025();
	virtual void bfmeVB91025();
	virtual void bfmeVB101025();
	virtual void bfmeVB111025();
	virtual void bfmeVB121025();
	virtual void bfmeVB131025();
	virtual void bfmeVB141025();
	virtual void bfmeVB151025();
	virtual void bfmeVB161025();
	virtual void bfmeVB171025();
	virtual void bfmeVB181025();
	virtual void bfmeVB191025();
	virtual void bfmeVB201025();
	virtual void bfmeVB211025();
	virtual void bfmeVB221025();
	virtual void bfmeVB231025();
	virtual void bfmeVB241025();
	virtual void bfmeVB251025();
	virtual void bfmeVB261025();
	virtual void bfmeVB271025();
	virtual void bfmeVB281025();
	virtual void bfmeVB291025();
	virtual void bfmeVB301025();
	virtual void bfmeVB311025();
	virtual void bfmeVB321025();
	virtual void bfmeVB331025();
	virtual void bfmeVB341025();
	virtual void bfmeVB351025();
	virtual void bfmeVB361025();
	virtual void bfmeVB371025();
	virtual void bfmeVB381025();
	virtual void bfmeVB391025();
	virtual void bfmeVB401025();
	virtual void bfmeVB411025();
	virtual void bfmeVB421025();
	virtual void bfmeVB431025();
	virtual void bfmeVB441025();
	virtual void bfmeVB451025();
	virtual void bfmeVB461025();
	virtual void bfmeVB471025();
	virtual void bfmeVB481025();
	virtual void bfmeVB491025();
	virtual void bfmeVB501025();
	virtual void bfmeVB511025();
	virtual void bfmeVB521025();
	virtual void bfmeVB531025();
	virtual void bfmeVB541025();
	virtual void bfmeVB551025();
	virtual void bfmeVB561025();
	virtual void bfmeVB571025();
	virtual void bfmeFree1025(int h);
};

class GameSpyInfoInterface;
extern GameSpyInfoInterface *TheGameSpyInfo;

class BfmeA1025
{
public:
	void bfmeGo1025A(void);

	char m_bfmePad[0x54];
	int m_bfmeH;
};

void BfmeA1025::bfmeGo1025A(void)
{
	if (TheGameSpyInfo != 0 && m_bfmeH != 0) {
		reinterpret_cast<BfmeB1025 *>(TheGameSpyInfo)->bfmeFree1025(m_bfmeH);
		m_bfmeH = 0;
	}
}

struct BfmeK1025
{
	char m_bfmePad[0x24];
	int m_bfmeKey;
};

class BfmeD1025
{
public:
	unsigned short bfmeLookup1025(int k, int a, int b);
};

class PlayerList;
extern PlayerList *ThePlayerList;

class BfmeC1025
{
public:
	int bfmeGo1025C(void);

	char m_bfmePad[0xc];
	void *m_bfmeA;
	BfmeK1025 *m_bfmeB;
};

int BfmeC1025::bfmeGo1025C(void)
{
	if (m_bfmeA != 0 && m_bfmeB != 0)
		return reinterpret_cast<BfmeD1025 *>(ThePlayerList)->bfmeLookup1025(m_bfmeB->m_bfmeKey, 4, 0);

	return 0;
}

class BfmeP1025
{
public:
	__forceinline char bfmeSay1025(char * a0) { union { void (*raw)(); char (BfmeP1025::*call)(char *); } u; u.raw = __identifier("?Render_Obj_Exists_Impl@AssetManagerImpl@@QAE_NPBD@Z"); return (this->*u.call)(a0); }
};


class AssetRegistry;
extern "C" AssetRegistry *__identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A");
#define g_theAssetRegistry __identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A")
extern "C" char __identifier("?g_bfmeEmptyAscii@@3QBDB")[];
#define g_bfmeLit1025 __identifier("?g_bfmeEmptyAscii@@3QBDB")

struct BfmeR1025
{
	char *m_bfmeName;
};

char bfmeGo1025F(BfmeR1025 *p)
{
	if (g_theAssetRegistry != 0) {
		char *t;

		if (p->m_bfmeName != 0)
			t = p->m_bfmeName + 8;
		else
			t = g_bfmeLit1025;

		return ((BfmeP1025 *)g_theAssetRegistry)->bfmeSay1025(t);
	}

	return 0;
}

extern "C" void _WriteBarrier();

template <typename T>
class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;
	friend struct BfmeEntry1025;
private:
	StringBase(const StringBase<T> &other);
public:
	~StringBase() { releaseBuffer(); }

	void *m_bfmeBuffer;

private:
	void releaseBuffer();
};

typedef StringBase<unsigned short> BfmeString1025;

struct BfmeEntry1025
{
	BfmeEntry1025(const BfmeEntry1025 &other) : m_text(other.m_text)
	{
		m_count = other.m_count;
		_WriteBarrier();
		m_other = other.m_other;
	}

	BfmeString1025 m_text;
	int m_count;
	int m_other;
};

struct BfmeNode1025
{
	BfmeNode1025 *m_next;
	BfmeNode1025 *m_previous;
	BfmeEntry1025 m_entry;
};

class BfmeH1025
{
public:
	int bfmeVal1025(void);

	char m_bfmeBeforeList[0xc0];
	BfmeNode1025 *m_list;
};

int BfmeH1025::bfmeVal1025(void)
{
	int total = 0;
	for (BfmeNode1025 *node = m_list->m_next;
		node != m_list; node = node->m_next)
	{
		BfmeEntry1025 entry = node->m_entry;
		total += entry.m_count;
	}

	return total;
}

// The canonical global at 0x012F1028 (EA's "TheLivingWorldLogic", defined in
// game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldLogic.cpp). This TU
// views it through the local BfmeH1025 struct above.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;

extern char g_bfmeFmt1025[];
extern "C" __declspec(dllimport) void __cdecl sprintf(int a, char *f, int b);

void __stdcall bfmeGo1025G(int unused, int b, char skip)
{
	if (skip != 0)
		return;

	if (TheLivingWorldLogic == 0)
		return;

	sprintf(b, g_bfmeFmt1025,
		((BfmeH1025 *)TheLivingWorldLogic)->bfmeVal1025());
}

