// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail 0x0046FD40, 1228 B, SEH frame.  Called from WindowManager::init
// (WindowManagerInit.cpp) through ILT 0x00025086.  Registers eleven Apt
// callbacks on g_rva012F19E8WindowManager (0x012F19E8); the callback names are the
// retail string literals at 0x010F7424-0x010F74D0.  The three registration
// overloads are the pinned ILT thunks 0x00023083 (bindShown, wrapper vtable
// 0x010F6F90), 0x0003A0BC (bindShownWithArg, wrapper vtable 0x010F7348) and
// 0x00026328 (registerAptCallback, wrapper vtable 0x010F6F84), the same
// wrapper/holder shapes AptGuiFXRegisterCallbacks.cpp and
// AptPalantirRegisterCallbacks.cpp land.  The handlers are ILT thunks whose
// identities are not recovered, so they keep their address names.

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

typedef void (__cdecl *AptCallback)();

// Each retail wrapper vtable holds two slots, the deleting destructor and the
// call that forwards its arguments to the stored function: 0x010F6F90 has
// 0x0045EEA0 and 0x0045EE00, 0x010F7348 has 0x0046FB70 and 0x0046F180, and
// 0x010F6F84 has 0x0045EE60 and 0x0045EDA0.
class AptCallbackHead
{
public:
	AptCallbackHead() : m_refCount( 0 ) {}
	virtual ~AptCallbackHead() {}

	unsigned int m_refCount;
};

class BannerAptCallbackWrapper : public AptCallbackHead
{
public:
	BannerAptCallbackWrapper( AptCallback callback ) : m_callback( callback ) {}
	virtual void invoke( void *a ) { ((void (__cdecl *)( void * ))m_callback)( a ); }

	AptCallback m_callback;
};

class PalantirPlayerSideWrapper : public AptCallbackHead
{
public:
	PalantirPlayerSideWrapper( AptCallback callback ) : m_callback( callback ) {}
	virtual void invoke( int a, int b, int c )
	{
		((void (__cdecl *)( int, int, int ))m_callback)( a, b, c );
	}

	AptCallback m_callback;
};

class PalantirCallbackWrapper : public AptCallbackHead
{
public:
	PalantirCallbackWrapper( AptCallback callback ) : m_callback( callback ) {}
	virtual void invoke( int a, int b, int c, int d )
	{
		((void (__cdecl *)( int, int, int, int ))m_callback)( a, b, c, d );
	}

	AptCallback m_callback;
};

class Rva0050F8B0FunctorHolder
{
public:
	Rva0050F8B0FunctorHolder( AptCallback callback )
	{
		m_ptr = new BannerAptCallbackWrapper( callback );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}

	Rva0050F8B0FunctorHolder( const Rva0050F8B0FunctorHolder &other )
		: m_ptr( other.m_ptr ) {}

	~Rva0050F8B0FunctorHolder() {}

	BannerAptCallbackWrapper *m_ptr;
};

class Rva0050F920FunctorHolder
{
public:
	Rva0050F920FunctorHolder( AptCallback callback )
	{
		m_ptr = new PalantirPlayerSideWrapper( callback );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}

	Rva0050F920FunctorHolder( const Rva0050F920FunctorHolder &other )
		: m_ptr( other.m_ptr ) {}

	~Rva0050F920FunctorHolder() {}

	PalantirPlayerSideWrapper *m_ptr;
};

class AptMapPreviewFunctorHolder
{
public:
	AptMapPreviewFunctorHolder( AptCallback callback )
	{
		m_ptr = new PalantirCallbackWrapper( callback );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}

	AptMapPreviewFunctorHolder( const AptMapPreviewFunctorHolder &other )
		: m_ptr( other.m_ptr ) {}

	~AptMapPreviewFunctorHolder() {}

	PalantirCallbackWrapper *m_ptr;
};

class WindowManager
{
public:
	void bindShown( const AsciiString &name,
		Rva0050F8B0FunctorHolder callback );
	void bindShownWithArg( const AsciiString &name,
		void * unknown, Rva0050F920FunctorHolder callback );
	void registerAptCallback( const AsciiString &name,
		AptMapPreviewFunctorHolder callback );
};

extern WindowManager *g_rva012F19E8WindowManager;

extern void j_00026111();
extern void j_000480b3();
extern void j_00002e0f();
extern void j_0000cd5b();
extern void j_00035f5d();
extern void j_00028cb3();
extern void j_000183f4();
extern void j_0004aae8();
extern void j_0001d8a4();
extern void j_00008f71();
extern void j_00003fa8();

void registerAptCallbacks0046FD40()
{
	if( g_rva012F19E8WindowManager != 0 )
	{
		AsciiString name( "MouseSetVisibility" );
		g_rva012F19E8WindowManager->bindShown( name, j_00026111 );
	}
	if( g_rva012F19E8WindowManager != 0 )
	{
		AsciiString name( "CloseWindow" );
		g_rva012F19E8WindowManager->bindShown( name, j_000480b3 );
	}
	if( g_rva012F19E8WindowManager != 0 )
	{
		AsciiString name( "PlaySound" );
		g_rva012F19E8WindowManager->bindShown( name, j_00002e0f );
	}
	if( g_rva012F19E8WindowManager != 0 )
	{
		AsciiString name( "OnClickThroughPress" );
		g_rva012F19E8WindowManager->bindShown( name, j_0000cd5b );
	}
	if( g_rva012F19E8WindowManager != 0 )
	{
		AsciiString name( "OnClickThroughRelease" );
		g_rva012F19E8WindowManager->bindShown( name, j_00035f5d );
	}
	if( g_rva012F19E8WindowManager != 0 )
	{
		AsciiString name( "SetBackground" );
		g_rva012F19E8WindowManager->bindShown( name, j_00028cb3 );
	}
	{
		AsciiString name( "InGame" );
		g_rva012F19E8WindowManager->bindShownWithArg( name, 0, j_000183f4 );
	}
	{
		AsciiString name( "DoTrace" );
		g_rva012F19E8WindowManager->bindShownWithArg( name, 0, j_0004aae8 );
	}
	{
		AsciiString name( "RenderImage" );
		g_rva012F19E8WindowManager->registerAptCallback( name, j_0001d8a4 );
	}
	{
		AsciiString name( "RenderImageDisabled" );
		g_rva012F19E8WindowManager->registerAptCallback( name, j_00008f71 );
	}
	{
		AsciiString name( "TimerOverlay" );
		g_rva012F19E8WindowManager->registerAptCallback( name, j_00003fa8 );
	}
}

// Retail reaches these callees at the addresses below, where the matched bodies
// carry the names on the right.
// 0x0046DE20
// 0x0046DBC0
