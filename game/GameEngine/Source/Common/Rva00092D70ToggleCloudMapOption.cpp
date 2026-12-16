// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME7: the 154-byte routine at 0x00092D70.  It reloads
// Data\INI\OptionRegistry.ini through the loader at 0x00093F70 then opens the
// Render.UseCloudMap option entry (the 4-byte lookup handle whose constructor
// is 0x0007F560) reads its current Bool writes it straight back and finally
// writes the negation: the option ends up toggled.  The getter (0x0007F460)
// and setter (0x0007F440) forward through the handle.  Address-derived names.

#include "../../Include/Common/ScalarTypes.h"

#include "ascii_string.h"

void rva00093f70( const AsciiString &path );

class Rva0007F560
{
public:
	Rva0007F560( const char *name );
	Bool get( void );
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001b74d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?get@Rva0007F560@@QAE_NXZ=?j_0001b74d@@YAXXZ")
	Rva0007F560 *set( Bool value );
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001492f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?set@Rva0007F560@@QAEPAV1@_N@Z=?j_0001492f@@YAXXZ")

private:
	void *m_ptr;
};

// ?Rva00092D70ToggleCloudMapOption@@YAXXZ
void Rva00092D70ToggleCloudMapOption( void )
{
	{
		AsciiString path( "Data\\INI\\OptionRegistry.ini" );
		rva00093f70( path );
	}

	Rva0007F560 option( "Render.UseCloudMap" );
	Bool current = option.get();
	option.set( current );
	option.set( !option.get() );
}
