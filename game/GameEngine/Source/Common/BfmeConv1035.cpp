// Open-BFME5 conversions.

extern "C" void __identifier( "?stopMoveDebris@W3DTankDraw@@IAEXXZ" )() throw( ... );
class BfmeA1035
{
public:
	void bfmeGo1035A(char f);
	void bfmeStep1035(char f);
	__forceinline void bfmeMore1035(  )
	{
		union { void (*symbol)(); void (BfmeA1035::*member)(  ); } call;
		call.symbol = &__identifier( "?stopMoveDebris@W3DTankDraw@@IAEXXZ" );
		(this->*call.member)(  );
	}
};

void BfmeA1035::bfmeGo1035A(char f)
{
	bfmeStep1035(f);

	if (f != 0)
		bfmeMore1035();
}

// 0x0089C880 is matched in functions.csv as Gen0089C880::handle(); the only
// declaration of that class lives in a TU, so it is redeclared here.
class Gen0089C880
{
public:
	void handle(void);
};

class BfmeRef1035
{
public:
	virtual void bfmeV01035();
	virtual void bfmeRelease1035();
};

class BfmeB1035
{
public:
	void bfmeGo1035B(void);

	char m_bfmePad[8];
	Gen0089C880 m_bfmeSub;
	char m_bfmePad2[0xc];
	BfmeRef1035 *m_bfmeP;
};

void BfmeB1035::bfmeGo1035B(void)
{
	m_bfmeSub.handle();

	if (m_bfmeP != 0)
		m_bfmeP->bfmeRelease1035();

	m_bfmeP = 0;
}

class BfmeX1035;

struct BfmeT1035
{
	void bfmeUse1035(BfmeX1035 *p, int b);

	int m_bfmeV;
};

void __stdcall bfmeGo1035C(BfmeX1035 *p, int b)
{
	if (p == 0)
		return;

	BfmeT1035 t;

	t.m_bfmeV = 0;
	t.bfmeUse1035(p, b);
}

// Retail body at 0x0089CC10; declared in
// Rva0089CC10ConditionalOffset.cpp, spelled here by its defining name so the
// call resolves to ?get@Rva0089CC10Object@@QBEHXZ.
class Rva0089CC10Object
{
public:
	int get(void) const;
};

class BfmeE1035
{
public:
	int bfmeGo1035E(void);

	char m_bfmePad[8];
	Rva0089CC10Object m_bfmeSub;
	char m_bfmePad2[0x13];
	int m_bfme1c;
	int m_bfme20;
	char m_bfmePad3[4];
	int m_bfme28;
};

int BfmeE1035::bfmeGo1035E(void)
{
	int n = m_bfmeSub.get() + (m_bfme1c & 0xff);

	if (m_bfme20 != 0)
		n += m_bfme28;

	return n;
}

extern "C" __declspec(dllimport) void __cdecl free(void *p);

class BfmeF1035
{
public:
	void bfmeGo1035F(void);

	char m_bfmePad[0x20];
	void *m_bfmeP;
	int m_bfmeA;
	int m_bfmeB;
};

void BfmeF1035::bfmeGo1035F(void)
{
	int z = 0;

	if (m_bfmeP != 0) {
		free(m_bfmeP);
		m_bfmeP = (void *)z;
	}

	m_bfmeA = z;
	m_bfmeB = z;
}

class BfmeG1035;

extern "C" char __identifier("?m_NullChar@StringClass@@0DA");
#define g_bfmeCh1035 __identifier("?m_NullChar@StringClass@@0DA")
extern "C" int __cdecl __identifier("?Format@StringClass@@QAAHPBDZZ")(char **slot, char *lit, BfmeG1035 *o);
#define bfmeFix1035 __identifier("?Format@StringClass@@QAAHPBDZZ")

class BfmeG1035
{
public:
	char *bfmeGo1035G(void);

	char m_bfmePad[0x18];
	char *m_bfmeName;
};

char *BfmeG1035::bfmeGo1035G(void)
{
	if (*m_bfmeName == g_bfmeCh1035)
		bfmeFix1035(&m_bfmeName, "dyntex_%08x", this);

	return m_bfmeName;
}
