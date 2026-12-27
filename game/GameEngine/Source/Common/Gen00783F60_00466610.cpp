// cl: /DNDEBUG /MD /EHsc

// Retail global at 0x012F19E8; canonical mangled spelling is
// ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A.  Only the null test and
// the clear below touch it here, so no TU-local view of the pointee is needed.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;
extern "C" void __identifier("?bfmeClearESP@BfmeHostESP@@QAEDI@Z")() throw(...);
extern void __cdecl dup_00894A90(int);
extern "C" void __identifier("?bfmeStep1_004647E0@@YAXXZ")() throw(...);

typedef void (__stdcall *BfmeStdIntCall)( int );

class Gen00783F60_00466610
{
public:
	void gen00466610();

private:
	char m_padding[ 0xB8 ];
	unsigned char m_flags;
};

void Gen00783F60_00466610::gen00466610()
{
	if ( g_rva012F19E8WindowManager != 0 )
	{
		if ( (m_flags & 2) != 0 )
			(reinterpret_cast<BfmeStdIntCall>( __identifier("?bfmeClearESP@BfmeHostESP@@QAEDI@Z") ))( 0 );
		dup_00894A90(1);
		__identifier("?bfmeStep1_004647E0@@YAXXZ")();
		g_rva012F19E8WindowManager = 0;
	}
}
