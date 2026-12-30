extern "C" char __identifier( "??_7BfmeThingSI@@6B@" )[];

class Win32Mouse;
extern Win32Mouse *TheWin32Mouse;

// The Mouse base destructor at 0x005A5500.
extern "C" void __identifier( "??1Mouse@@UAE@XZ" )() throw( ... );

class BfmeThingSI
{
public:
	__forceinline void bfmeTailSI()
	{
		union { void ( *symbol )(); void ( BfmeThingSI::*member )(); } call;
		call.symbol = &__identifier( "??1Mouse@@UAE@XZ" );
		( this->*call.member )();
	}
	void bfmeResetSI();
	void *m_bfmeVft;
};

void BfmeThingSI::bfmeResetSI()
{
	m_bfmeVft = __identifier( "??_7BfmeThingSI@@6B@" );
	TheWin32Mouse = 0;
	bfmeTailSI();
}

class Win32MouseBodyView {};

// The complete Win32Mouse destructor is the body above, matched under another name.
class __declspec( novtable ) Win32Mouse
{
public:
	virtual ~Win32Mouse();
};

// ??1Win32Mouse@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
Win32Mouse::~Win32Mouse()
{
	// A member pointer keeps this a jump instead of a second copy of the body.
	union { void ( BfmeThingSI::*body )(); void ( Win32MouseBodyView::*member )(); } call;
	call.body = &BfmeThingSI::bfmeResetSI;
	( ( ( Win32MouseBodyView * )( void * )this )->*call.member )();
}
