class W3DShadowManager;
extern W3DShadowManager *TheW3DShadowManager;

struct BfmeSubEMA
{
	unsigned char m_bfmeHead[4];
};

struct BfmeThingEMA
{
	unsigned char m_bfmeHead[0x9c];
	BfmeSubEMA m_bfmeSub;
};

void __cdecl bfmeCallEMA(void *a, BfmeThingEMA *b, BfmeSubEMA *s);

void bfmeGoEMA(void *a, BfmeThingEMA *b)
{
	bfmeCallEMA(a, b, &b->m_bfmeSub);
}

extern "C" int Rva00863440(void *elem, void *clientData);

struct BfmeThingEMB
{
	unsigned char m_bfmeHead[0xab4];
	void *m_bfmeP;
};

extern "C" void *TableMap2(void *table, int (*fn)(void *, void *), void *clientData);

// GameSpy 2004 peer piFindPlayerByIP(peer, IP) (pin _piFindPlayerByIP,
// vendored=gamespy-2004): maps the connection player table with the IP;
// the table call leaves the found player in eax.
extern "C" void piFindPlayerByIP(BfmeThingEMB *a, void *b)
{
	TableMap2(a->m_bfmeP, Rva00863440, &b);
}

class BfmeObjEMC;

// Existing7E8A80 ledger contract; only the output pointer is char-typed.
class BfmeThingUPB
{
public:
	char bfmeGoUPB(void *a, char *out, void *c);
	char m_bfmePad[0x10];
	void *m_bfmeTable;
};

extern void *g_bfmeXEMC;

void __stdcall bfmeGoEMC(BfmeObjEMC *o, void *b, void *c)
{
	reinterpret_cast<BfmeThingUPB *>(o)->bfmeGoUPB(
		g_bfmeXEMC, static_cast<char *>(b), c);
}

extern "C" void __identifier( "?IsEnabled@AssetManagerImpl@@QBEEH@Z" )() throw( ... );
class BfmeObjEME
{
public:
	__forceinline bool bfmeAskEME( void * a )
	{
		union { void (*symbol)(); bool (BfmeObjEME::*member)( void * ); } call;
		call.symbol = &__identifier( "?IsEnabled@AssetManagerImpl@@QBEEH@Z" );
		return (this->*call.member)( a );
	}
	void *bfmeGetEME(void *a);
};

class AssetManagerImpl;
class AssetRegistry;
extern "C" AssetRegistry *__identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A");
#define g_theAssetRegistry __identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A")

bool bfmeGoEMEa(void *a)
{
	BfmeObjEME *o = (BfmeObjEME *)g_theAssetRegistry;
	if (!o)
		return false;
	return o->bfmeAskEME(a);
}

void *bfmeGoEMEb(void *a)
{
	BfmeObjEME *o = (BfmeObjEME *)g_theAssetRegistry;
	if (!o)
		return 0;
	return o->bfmeGetEME(a);
}

void __stdcall bfmeCallEMGa(void *a, int i);
void __stdcall bfmeCallEMGb(int i, void *a);

void __stdcall bfmeGoEMGa(void *a)
{
	for (int i = 0; i < 2; ++i)
		bfmeCallEMGa(a, i);
}

void __stdcall bfmeGoEMGb(void *a)
{
	for (int i = 0; i < 6; ++i)
		bfmeCallEMGb(i, a);
}

struct BfmeSubEMH
{
	unsigned char m_bfmeHead[4];
	char m_bfmeFlag;
};

extern "C" void __identifier( "?Rva007B7880@@YAXXZ" )() throw( ... );
class BfmeGlobEMHa
{
public:
	__forceinline void bfmeDoEMHa(  )
	{
		union { void (*symbol)(); void (BfmeGlobEMHa::*member)(  ); } call;
		call.symbol = &__identifier( "?Rva007B7880@@YAXXZ" );
		(this->*call.member)(  );
	}
};

extern "C" void __identifier( "?Rva007B78C0@@YAXXZ" )() throw( ... );
class BfmeGlobEMHb
{
public:
	__forceinline void bfmeDoEMHb(  )
	{
		union { void (*symbol)(); void (BfmeGlobEMHb::*member)(  ); } call;
		call.symbol = &__identifier( "?Rva007B78C0@@YAXXZ" );
		(this->*call.member)(  );
	}
};




struct BfmeThingEMH
{
	void bfmeGoEMHa();
	void bfmeGoEMHb();
	unsigned char m_bfmeHead[0x148];
	BfmeSubEMH *m_bfmeS;
};

void BfmeThingEMH::bfmeGoEMHa()
{
	((BfmeGlobEMHa *&)TheW3DShadowManager)->bfmeDoEMHa();
	BfmeSubEMH *s = m_bfmeS;
	if (s)
		s->m_bfmeFlag = 1;
}

void BfmeThingEMH::bfmeGoEMHb()
{
	((BfmeGlobEMHb *&)TheW3DShadowManager)->bfmeDoEMHb();
	BfmeSubEMH *s = m_bfmeS;
	if (s)
		s->m_bfmeFlag = 0;
}
