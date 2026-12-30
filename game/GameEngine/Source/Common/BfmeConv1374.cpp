// Open-BFME5 conversions.

void __cdecl operator delete(void *p);

class BfmeThingVIH;

extern "C" void __identifier( "?bfmeDropUC@BfmeSubUC@@QAEXPAVBfmeThingUC@@@Z" )() throw( ... );
class BfmeSubVIHBodyView {};

class BfmeSubVIH
{
public:
	// The matched body this call reaches, still filed under another name.
	__declspec( noinline ) void bfmeDropVIH(BfmeThingVIH *o)
	{
		union { void ( *symbol )(); void ( BfmeSubVIHBodyView::*member )( BfmeThingVIH * ); } call;
		call.symbol = &__identifier( "?bfmeDropUC@BfmeSubUC@@QAEXPAVBfmeThingUC@@@Z" );
		( ( ( BfmeSubVIHBodyView * )( void * )this )->*call.member )( o );
	}
};

extern "C" int __identifier( "?g_bfmeVtableCZ@@3PAHA" )[];
#define g_bfmeVftVIH __identifier( "?g_bfmeVtableCZ@@3PAHA" )

class BfmeThingVIH
{
public:
	void *bfmeDelVIH(unsigned flags);
	void *m_bfmeVfptr;
	char m_bfmePad[8];
	BfmeSubVIH *m_bfme0c;
};

void *BfmeThingVIH::bfmeDelVIH(unsigned flags)
{
	m_bfmeVfptr = g_bfmeVftVIH;
	if (m_bfme0c)
		m_bfme0c->bfmeDropVIH(this);
	if (flags & 1)
		operator delete(this);
	return this;
}
