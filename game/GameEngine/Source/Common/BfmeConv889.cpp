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

extern "C" void __identifier("?triggerRadarAttackGlow@ControlBar@@QAEXXZ")() throw(...);
class BfmeGlobEZF
{
public:
	__forceinline void bfmeRunEZF()
	{
		union { void (*symbol)(); void (BfmeGlobEZF::*member)(); } call;
		call.symbol = &__identifier("?triggerRadarAttackGlow@ControlBar@@QAEXXZ");
		(this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00009ec1@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class ControlBar;

extern ControlBar *TheControlBar;
// Retail calls the five-byte ILT entry for 0x108520 with this signature.
extern "C" void __cdecl __identifier("?tryEvent@Radar@@QAE_NW4RadarEventType@@PBUCoord3D@@@Z")() throw(...);
typedef bool (__stdcall *BfmeAskEZFCall)(int k, BfmeSubEZF *s);

void __stdcall bfmeGoEZF(BfmeArgEZF *a)
{
	if (a && reinterpret_cast<BfmeAskEZFCall>(__identifier("?tryEvent@Radar@@QAE_NW4RadarEventType@@PBUCoord3D@@@Z"))(3, &a->m_bfmeSub))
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

// Retail reaches this body as a Radar member; it never reads the radar itself.
class Object;
class MatchedBodyView {};
extern "C" void __identifier( "?bfmeGoEZF@@YGXPAUBfmeArgEZF@@@Z" )() throw( ... );

class Radar
{
public:
	void notify00108A60( const Object *object );
};

// ?notify00108A60@Radar@@QAEXPBVObject@@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
void Radar::notify00108A60( const Object *object )
{
	union { void ( *symbol )(); void ( MatchedBodyView::*member )( const Object * ); } call;
	call.symbol = &__identifier( "?bfmeGoEZF@@YGXPAUBfmeArgEZF@@@Z" );
	( ( ( MatchedBodyView * )( void * )this )->*call.member )( object );
}
