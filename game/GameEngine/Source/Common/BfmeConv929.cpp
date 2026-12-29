// Open-BFME5 conversions.

class BfmeThing929B
{
public:
	void bfmeGo929B(void *a, void *b);
	char m_bfmePad[8];
	void (*m_bfmeFn)(void *a, void *b);
};

void BfmeThing929B::bfmeGo929B(void *a, void *b)
{
	void (*fn)(void *, void *) = m_bfmeFn;
	if (!fn)
		return;
	if (!a)
		return;
	fn(a, b);
}

struct Rva007F00B0Allocator;
extern Rva007F00B0Allocator *g_Rva0130A5B0;
void bfmeInit929C(char *s);

void *bfmeGo929C(void)
{
	void *p = g_Rva0130A5B0;
	if (!p) {
		bfmeInit929C("no FESL allocator defined\n");
		p = g_Rva0130A5B0;
	}
	return p;
}

extern "C" void __identifier( "?bfmeAt1238B@BfmeS1238@@QAEPAV1@H@Z" )() throw( ... );
class BfmeNext929D
{
public:
	__forceinline int bfmeNext929D( int i )
	{
		union { void (*symbol)(); int (BfmeNext929D::*member)( int ); } call;
		call.symbol = &__identifier( "?bfmeAt1238B@BfmeS1238@@QAEPAV1@H@Z" );
		return (this->*call.member)( i );
	}
};

class BfmeThing929D
{
public:
	int bfmeGo929D(int i);
	char m_bfmePad[0x18];
	int m_bfmeVal;
};

int BfmeThing929D::bfmeGo929D(int i)
{
	if (i == 0)
		return m_bfmeVal;
	return ((BfmeNext929D *)((char *)this + 8))->bfmeNext929D(i - 1);
}

// Layout stand-in for the retail singleton at 0x013377D8; the defining
// spelling is BfmePicker1284.cpp's BfmePickWorld1284 (struct -> ?PAU).
struct BfmePickWorld1284
{
	char m_bfmePad[0x126c];
	void *m_bfmeP;
};

extern BfmePickWorld1284 *g_bfmeHolderBU;
void bfmeCall929E(void *p, void **out);

void bfmeGo929E(void *a)
{
	void *p = g_bfmeHolderBU->m_bfmeP;
	if (p)
		bfmeCall929E(p, &a);
}

struct BfmeArg929F
{
	char m_bfmePad[0x80c];
	void *m_bfmeP;
};

extern "C" void ciClearAllUsersChannelMap(void *elem, void *clientData);
extern "C" void TableMap(void *table, void (*fn)(void *, void *), void *clientData);

void bfmeGo929F(BfmeArg929F *a)
{
	TableMap(a->m_bfmeP, ciClearAllUsersChannelMap, a);
}

struct BfmeSub929G
{
	char m_bfmePad[6];
	unsigned short m_bfmeW;
};

class BfmeThing929G
{
public:
	unsigned short bfmeGo929G();
	void bfmeInit929G();
	BfmeSub929G *m_bfmeP;
};

unsigned short BfmeThing929G::bfmeGo929G()
{
	if (m_bfmeP->m_bfmeW == 0)
		bfmeInit929G();
	return m_bfmeP->m_bfmeW;
}

// Retail 0x008921C0: unreferenced, after int3 padding. When the singleton
// at 0x013377D8 exists, walk its +0x122C member through the matched
// bfmeWalk1236 (0x008BD670, BfmeConv1236.cpp), tail-called. Address-derived
// name.
class BfmeWalk1236
{
public:
	void bfmeWalk1236();
};

void rva008921C0Walk()
{
	BfmePickWorld1284 *world = g_bfmeHolderBU;
	if (world)
		reinterpret_cast<BfmeWalk1236 *>(world->m_bfmePad + 0x122c)->bfmeWalk1236();
}

// Retail 0x00891E50: unreferenced, after int3 padding: tail-calls the
// matched AptInput bfmeAdvance1285 (0x008BB570) on the same singleton
// itself. Address-derived name.
class BfmeBroadcast1285
{
public:
	void bfmeAdvance1285();
};

void rva00891E50Advance()
{
	reinterpret_cast<BfmeBroadcast1285 *>(g_bfmeHolderBU)->bfmeAdvance1285();
}
