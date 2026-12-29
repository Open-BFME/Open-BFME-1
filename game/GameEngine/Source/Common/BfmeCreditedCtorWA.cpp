// Open-BFME5: the credited default constructor at retail 0x00471EC0, 125 bytes.
//
// Only the table store, two zeroed words, the name and the trailing constants
// are written; +0x04..+0x1B is left alone.  The table store sits after the
// name's argument setup, so it is issued from the name's own initializer, and
// the unwind frame comes from an empty base with a declared destructor.

extern "C" void * __cdecl memset(void *block, int value, unsigned int bytes);

#pragma intrinsic(memset)

extern "C" int __identifier("??_7Rva00471F80@@6B@")[];					// retail 0x010F760C

extern "C" void __identifier( "??0?$StringBase@D@@AAE@PBD@Z" )() throw( ... );
class BfmeStrWA
{
public:
	__forceinline BfmeStrWA( const char * text )
	{
		union { void (*symbol)(); void (BfmeStrWA::*member)( const char * ); } call;
		call.symbol = &__identifier( "??0?$StringBase@D@@AAE@PBD@Z" );
		(this->*call.member)( text );
	}
	~BfmeStrWA(void);

private:
	char *m_bfmeData;
};

class BfmeGuardWABodyView {};
extern "C" void __identifier( "?m@Gen_00470830@@QAEXXZ" )() throw( ... );

class BfmeGuardWA
{
public:
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~BfmeGuardWA()
	{
		union { void ( *symbol )(); void ( BfmeGuardWABodyView::*member )(); } call;
		call.symbol = &__identifier( "?m@Gen_00470830@@QAEXXZ" );
		( ( ( BfmeGuardWABodyView * )( void * )this )->*call.member )();
	}
};

struct BfmeTripleWA
{
	int m_bfmeA;						// +0x00
	int m_bfmeB;						// +0x04
	int m_bfmeC;						// +0x08
};

class Gen_00471EC0;

__forceinline int bfmeInstallWA(Gen_00471EC0 *self, int value);

class Gen_00471EC0 : public BfmeGuardWA
{
public:
	Gen_00471EC0(void);

	int *m_bfmeVtable;					// +0x00
	char m_bfmePad04[0x18];					// +0x04
	int m_bfmeX;						// +0x1C
	int m_bfmeY;						// +0x20
	BfmeStrWA m_bfmeName;					// +0x24
	int m_bfmeCode;						// +0x28
	int m_bfmeCount;					// +0x2C
	int m_bfmeLimit;					// +0x30
	BfmeTripleWA m_bfmeFirst;				// +0x34
	BfmeTripleWA m_bfmeSecond;				// +0x40
};

__forceinline int bfmeInstallWA(Gen_00471EC0 *self, int value)
{
	self->m_bfmeVtable = __identifier("??_7Rva00471F80@@6B@");

	return value;
}

// ??0Gen_00471EC0@@QAE@XZ
Gen_00471EC0::Gen_00471EC0(void)
	: m_bfmeX(bfmeInstallWA(this, 0)), m_bfmeY(0),
	  m_bfmeName("SachaWynter"),
	  m_bfmeCode(0x00DCF0FA), m_bfmeCount(8), m_bfmeLimit(0xE)
{
	memset(&m_bfmeFirst, 0, sizeof(m_bfmeFirst));

	memset(&m_bfmeSecond, 0, sizeof(m_bfmeSecond));
}
