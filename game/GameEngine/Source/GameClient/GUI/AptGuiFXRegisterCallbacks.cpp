// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringinline
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
//
// GuiFX.apt window load plus its OnInitialized and ToolTipText callback
// registrations.  Retail strings identify the window and both callbacks.

#include "StringInline.h"

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString( const char *text );
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	void *m_data;
};

typedef void (__cdecl *AptGuiFxCallback)();

// Retail wrapper vtables hold two slots, the deleting destructor and the call
// that forwards its arguments to the stored function: 0x010F6F90 has 0x0045EEA0
// and 0x0045EE00, 0x010F6F84 has 0x0045EE60 and 0x0045EDA0.
class GuiFxCallbackHead
{
public:
	GuiFxCallbackHead() : m_refCount( 0 ) {}
	virtual ~GuiFxCallbackHead() {}

	unsigned int m_refCount;
};

class GuiFxInitializedWrapper : public GuiFxCallbackHead
{
public:
	GuiFxInitializedWrapper( AptGuiFxCallback callback ) : m_callback( callback ) {}
	virtual void invoke( void *a ) { ((void (__cdecl *)( void * ))m_callback)( a ); }

	AptGuiFxCallback m_callback;
};

class GuiFxTooltipWrapper : public GuiFxCallbackHead
{
public:
	GuiFxTooltipWrapper( AptGuiFxCallback callback ) : m_callback( callback ) {}
	virtual void invoke( int a, int b, int c, int d )
	{
		((void (__cdecl *)( int, int, int, int ))m_callback)( a, b, c, d );
	}

	AptGuiFxCallback m_callback;
};

class BannerAptCallbackHolder
{
public:
	BannerAptCallbackHolder( AptGuiFxCallback callback )
	{
		m_ptr = new GuiFxInitializedWrapper( callback );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}

	BannerAptCallbackHolder( const BannerAptCallbackHolder &other )
		: m_ptr( other.m_ptr ) {}

	~BannerAptCallbackHolder() {}

	GuiFxInitializedWrapper *m_ptr;
};

class AptMapPreviewFunctorHolder
{
public:
	AptMapPreviewFunctorHolder( AptGuiFxCallback callback )
	{
		m_ptr = new GuiFxTooltipWrapper( callback );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}

	AptMapPreviewFunctorHolder( const AptMapPreviewFunctorHolder &other )
		: m_ptr( other.m_ptr ) {}

	~AptMapPreviewFunctorHolder() {}

	GuiFxTooltipWrapper *m_ptr;
};

class WindowManager
{
public:
	#define WINDOW_MANAGER_SLOT( n ) virtual void windowManagerSlot##n() = 0
	WINDOW_MANAGER_SLOT( 0 ); WINDOW_MANAGER_SLOT( 1 ); WINDOW_MANAGER_SLOT( 2 );
	WINDOW_MANAGER_SLOT( 3 ); WINDOW_MANAGER_SLOT( 4 ); WINDOW_MANAGER_SLOT( 5 );
	WINDOW_MANAGER_SLOT( 6 ); WINDOW_MANAGER_SLOT( 7 ); WINDOW_MANAGER_SLOT( 8 );
	WINDOW_MANAGER_SLOT( 9 ); WINDOW_MANAGER_SLOT( 10 ); WINDOW_MANAGER_SLOT( 11 );
	WINDOW_MANAGER_SLOT( 12 ); WINDOW_MANAGER_SLOT( 13 ); WINDOW_MANAGER_SLOT( 14 );
	#undef WINDOW_MANAGER_SLOT
	virtual int loadAptWindow( AsciiString directory, AsciiString file,
		int unknown1, int unknown2, int unknown3 ) = 0;
	void registerAptCallback( const AsciiString &name,
		AptMapPreviewFunctorHolder callback );
};

extern "C" void __identifier("?bindShown@WindowManager@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z")() throw(...);

extern WindowManager *g_rva012F19E8WindowManager;
int g_guiFxWindowHandle = -1;
AsciiString g_guiFxFile( "GuiFX.apt" );
unsigned char g_guiFxLoaded = 0;
extern void construct00510AC0();
extern "C" void __identifier("?Rva00510DB0SetFlag@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeMark1264@@YAXPAUBfmeVec1264@@0@Z")() throw(...);

void registerGuiFXCallbacks00510FA0()
{
	if( g_rva012F19E8WindowManager == 0 )
		return;

	g_guiFxLoaded = 0;
	g_guiFxWindowHandle = g_rva012F19E8WindowManager->loadAptWindow(
		"Apt\\", g_guiFxFile, 1, 0, 11 );

	if( g_rva012F19E8WindowManager != 0 )
	{
		BFMERetailAsciiString name( "AptGuiFX::OnInitialized" );
		typedef void (WindowManager::*Register)( const BFMERetailAsciiString &,
			BannerAptCallbackHolder );
		union { void (*fn)(); Register call; } reg = { __identifier("?bindShown@WindowManager@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z") };
		( g_rva012F19E8WindowManager->*reg.call )( name,
			BannerAptCallbackHolder(
				__identifier("?Rva00510DB0SetFlag@@YAXXZ") ) );
	}

	{
		AsciiString name( "ToolTipText" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			AptMapPreviewFunctorHolder(
				__identifier("?bfmeMark1264@@YAXPAUBfmeVec1264@@0@Z") ) );
	}

	construct00510AC0();
}
