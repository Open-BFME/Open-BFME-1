// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
//
// AptPalantir's one-time callback registration.  The callback names and
// handlers are retained from the retail string/data cross-references; the
// address-derived registration thunks are named directly at the call sites, as
// retail reaches them through ILT thunks.

#include "../../../../inputs/reference/shims/stringinline/StringInline.h"

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen_dtor_0046fb70@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoFV@BfmeThingFV@@QAEXHHH@Z" )() throw( ... );
extern "C" void __identifier( "??_GGen_dtor_0045ee60@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDD@BfmeThingDD@@QAEXHHHH@Z" )() throw( ... );

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString( const char *text );
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	void *m_data;
};

typedef void (__cdecl *BannerAptCallback)();

class BannerAptCallbackHolder
{
public:
	BannerAptCallbackHolder( BannerAptCallback callback );

private:
	void *m_callback;
};

struct PalantirFunctorSlot
{
	PalantirFunctorSlot( void *slot ) : m_slot( slot ) {}

	void *m_slot;
};

class PalantirFunctorWrapperHead
{
public:
	PalantirFunctorWrapperHead() : m_refCount( 0 ) {}
	virtual void anchor() = 0;

	unsigned int m_refCount;
public:
	BFME_TABLE_BASE
	virtual void palantirFunctorWrapperHeadSlot01() = 0;
};

class PalantirCallbackWrapper : public PalantirFunctorWrapperHead
{
public:
	__forceinline PalantirCallbackWrapper( const PalantirFunctorSlot &slot )
		: m_slot( slot ) {}

	PalantirFunctorSlot m_slot;
public:
	BFME_TABLE_SLOT( anchor, PalantirFunctorWrapperHead, "??_GGen_dtor_0045ee60@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( palantirFunctorWrapperHeadSlot01, PalantirFunctorWrapperHead, "?bfmeGoDD@BfmeThingDD@@QAEXHHHH@Z" )
};

class PalantirCallbackHolder
{
public:
	__forceinline PalantirCallbackHolder( const PalantirFunctorSlot &binding )
	{
		m_ptr = new PalantirCallbackWrapper( binding );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}

	PalantirCallbackWrapper *m_ptr;
};

class PalantirPlayerSideWrapper : public PalantirFunctorWrapperHead
{
public:
	__forceinline PalantirPlayerSideWrapper( const PalantirFunctorSlot &slot )
		: m_slot( slot ) {}

	PalantirFunctorSlot m_slot;
public:
	BFME_TABLE_SLOT( anchor, PalantirFunctorWrapperHead, "??_GGen_dtor_0046fb70@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( palantirFunctorWrapperHeadSlot01, PalantirFunctorWrapperHead, "?bfmeGoFV@BfmeThingFV@@QAEXHHH@Z" )
};

class PalantirPlayerSideHolder
{
public:
	__forceinline PalantirPlayerSideHolder( const PalantirFunctorSlot &binding )
	{
		m_ptr = new PalantirPlayerSideWrapper( binding );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}

	PalantirPlayerSideWrapper *m_ptr;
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
	void registerAptCallback( const BFMERetailAsciiString &name,
		BannerAptCallbackHolder callback );
};

// Retail calls these three registration entry points through ILT thunks, so the
// call sites name the thunks directly instead of a member of WindowManager.
extern void j_00043ad6();
extern void j_00026328();
extern void j_0003a0bc();

extern WindowManager *g_rva012F19E8WindowManager;

// Globals the retail image holds at fixed addresses.  dir32_addresses.csv
// records the names below for these addresses; none of them is a literal
// cast any more, so the linked build resolves them by name.
extern unsigned char g_aptPalantirCallbacksRegistered;					// retail 0x012F4AFC
extern unsigned char g_aptPalantirShowRequested;		// retail 0x012F4AFD
extern unsigned char g_aptPalantirCloseRequested;							// retail 0x012F4AFE
extern const char *volatile g_012B7D7C;	// retail 0x012B7D7C, player-side name; volatile keeps retail's eax load
extern int g_aptPalantirWindow;						// retail 0x012B7D80
extern unsigned char g_aptPalantirClosed;		// retail 0x012B7D84

// Native filename global constructed by retail initializer 0x00C6BCB0.
extern AsciiString g_rva012F4B00;

// Apt callback entry points.  Retail stores the address of each callback's
// incremental-link thunk, so each reference names the thunk the ledger owns
// at that address; the comment names the matched body the thunk jumps to.
void j_0001f62c();		// ILT 0x0041F62C -> aptPalantirOnInitialized, OnInitialized
void j_00034022();		// ILT 0x00434022 -> aptPalantirOnClosed, OnClosed
void j_000127ba();		// ILT 0x004127BA -> aptPalantirOnButtonAlert, OnBttnAlert
void j_00001942();		// ILT 0x00401942 -> aptPalantirOnButtonCommand, OnBttnCommand
void j_00020428();		// ILT 0x00420428 -> aptPalantirOnRollOverButtonCommand, OnRollOverBttnCommand
void j_0003b0c5();		// ILT 0x0043B0C5 -> aptPalantirOnButtonSkillUpgrade, OnBttnSkillUpgrade
void j_0003f6e8();		// ILT 0x0043F6E8 -> aptPalantirOnButtonSpell, OnBttnSpell
void j_00041597();		// ILT 0x00441597 -> aptPalantirOnButtonSpellStore, OnBttnSpellStore
void j_00048c07();		// ILT 0x00448C07 -> aptPalantirOnButtonOptions, OnBttnOptions
void j_0004a606();		// ILT 0x0044A606 -> aptPalantirOnButtonHeroSelect, OnBttnHeroSelect
void j_0002f01d();		// ILT 0x0042F01D -> aptPalantirOnSpellBookUIShown, OnSpellBookUIShown
void j_0001cff3();		// ILT 0x0041CFF3 -> aptPalantirOnRegionPortraitClosed, OnRegionPortraitClosed
void j_00015253();		// ILT 0x00415253 -> rva005655C0CopyDefaultText, player-side functor
void j_00044544();		// ILT 0x00444544 -> aptPalantirRenderRadar, RenderRadar functor
void j_00019501();		// ILT 0x00419501 -> aptPalantirRenderRadarViewBox, RenderRadarViewBox functor
void j_0003e4e6();		// ILT 0x0043E4E6 -> aptPalantirClipRadar, ClipRadar functor
void j_0001a0f0();		// ILT 0x0041A0F0 -> aptPalantirRenderMovie, RenderMovie functor
void j_0002d09c();		// ILT 0x0042D09C -> aptPalantirRenderGlobe, RenderGlobe functor

void d_00565f30()
{
	if( g_rva012F19E8WindowManager == 0 || g_aptPalantirCallbacksRegistered != 0 )
		return;

	int windowIndex = g_rva012F19E8WindowManager->loadAptWindow(
		"Apt\\",
		g_rva012F4B00, 0, 0, -1 );
	g_aptPalantirWindow = windowIndex;
	if( windowIndex == -1 )
		return;

	typedef void (WindowManager::*SetupPalantirFn)();
	union { void (*fn)(); SetupPalantirFn call; } setupPalantir = { j_00043ad6 };
	(g_rva012F19E8WindowManager->*setupPalantir.call)();

	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnInitialized" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_0001f62c ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnClosed" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_00034022 ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnBttnAlert" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_000127ba ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnBttnCommand" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_00001942 ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnRollOverBttnCommand" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_00020428 ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnBttnSkillUpgrade" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_0003b0c5 ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnBttnSpell" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_0003f6e8 ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnBttnSpellStore" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_00041597 ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnBttnOptions" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_00048c07 ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnBttnHeroSelect" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_0004a606 ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnSpellBookUIShown" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_0002f01d ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::OnRegionPortraitClosed" );
		g_rva012F19E8WindowManager->registerAptCallback( name,
			reinterpret_cast<BannerAptCallback>( &j_0001cff3 ) );
	}

	{
		const char *playerSide = g_012B7D7C;
		BFMERetailAsciiString name( playerSide );
		typedef void (WindowManager::*RegisterPalantirPlayerSideFn)(
			const BFMERetailAsciiString &, int, PalantirPlayerSideHolder );
		union { void (*fn)(); RegisterPalantirPlayerSideFn call; }
			registerPalantirPlayerSide = { j_0003a0bc };
		(g_rva012F19E8WindowManager->*registerPalantirPlayerSide.call)( name, 0,
			PalantirFunctorSlot( reinterpret_cast<void *>( &j_00015253 ) ) );
	}

	typedef void (WindowManager::*RegisterPalantirCallbackFn)(
		const BFMERetailAsciiString &, PalantirCallbackHolder );
	union { void (*fn)(); RegisterPalantirCallbackFn call; }
		registerPalantirCallback = { j_00026328 };

	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::RenderRadar" );
		(g_rva012F19E8WindowManager->*registerPalantirCallback.call)( name,
			PalantirFunctorSlot( reinterpret_cast<void *>( &j_00044544 ) ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::RenderRadarViewBox" );
		(g_rva012F19E8WindowManager->*registerPalantirCallback.call)( name,
			PalantirFunctorSlot( reinterpret_cast<void *>( &j_00019501 ) ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::ClipRadar" );
		(g_rva012F19E8WindowManager->*registerPalantirCallback.call)( name,
			PalantirFunctorSlot( reinterpret_cast<void *>( &j_0003e4e6 ) ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::RenderMovie" );
		(g_rva012F19E8WindowManager->*registerPalantirCallback.call)( name,
			PalantirFunctorSlot( reinterpret_cast<void *>( &j_0001a0f0 ) ) );
	}
	if( g_rva012F19E8WindowManager )
	{
		BFMERetailAsciiString name( "AptPalantir::RenderGlobe" );
		(g_rva012F19E8WindowManager->*registerPalantirCallback.call)( name,
			PalantirFunctorSlot( reinterpret_cast<void *>( &j_0002d09c ) ) );
	}

	g_aptPalantirShowRequested = 0;
	g_aptPalantirCloseRequested = false;
	g_aptPalantirClosed = 1;
	g_aptPalantirCallbacksRegistered = 1;
}
