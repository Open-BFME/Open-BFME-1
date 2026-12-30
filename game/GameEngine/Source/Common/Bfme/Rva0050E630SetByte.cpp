// cl: /DNDEBUG /MD /EHsc

class Rva0050E630
{
	unsigned char padding[0x260];
	unsigned char value;

public:
	void reset( int ignored );
};

void Rva0050E630::reset( int ignored )
{
	value = 1;
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?reset@Rva0050E630@@QAEXH@Z" )();
// ?_bfme_onInitialized@BfmeAptScreenDisconnectScreen@@QAEXPBD@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?_bfme_onInitialized@BfmeAptScreenDisconnectScreen@@QAEXPBD@Z" )()
{
	__identifier( "?reset@Rva0050E630@@QAEXH@Z" )();
}
