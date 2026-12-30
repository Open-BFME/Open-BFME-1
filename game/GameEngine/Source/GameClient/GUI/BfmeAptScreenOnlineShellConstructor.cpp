#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// OnlineShell constructor, RVA 0x0055D150, full 1060 bytes through ret4 at
// 0x0055D571. Factory createAptScreenOnlineShell (0x00104C40) names the
// constructor. The matched destructor at 0x0055CB50 establishes the +0x218
// secondary view and vector/string members. Registration and image loading
// both belong to the first-instance branch; every instance initializes its
// vector, name, current-screen pointer and OnlineLogin filename.
// The two real polymorphic base views reproduce the EDI secondary pointer.
// By-value temporary holders and the scoped label recover the retail frame.
// stlport
#include <vector>
#include "../../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
inline UnicodeString::UnicodeString(const UnicodeString &that) { ((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&that); }
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
struct UnicodeStringData
{
	unsigned int m_refCount;
	unsigned short m_length;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class GameTextInterface
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09();
	virtual UnicodeString fetch( const char *label, bool *exists = 0 );
};

extern GameTextInterface *TheGameText;

class WindowManager { public: void bfme_setAptText(const AsciiString &name, const UnicodeString &text); };
// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A
// (data_rows.csv, GUI/WindowManager.cpp); g_theWindowManager was only a pin.
extern WindowManager *g_rva012F19E8WindowManager;
#define g_theWindowManager g_rva012F19E8WindowManager
// Erased eight-byte multiple-inheritance member pointer. The constructor
// only binds these code addresses; their argument-bearing callbacks are
// invoked by the existing wrappers, never through this erased carrier.
class __multiple_inheritance FunctorTarget;
typedef void (FunctorTarget::*FunctorMethod)( void );

struct FunctorBinding
{
	FunctorBinding( FunctorMethod method, FunctorTarget *target )
		: m_target( target ), m_method( method ) {}

	FunctorTarget *m_target;
	char m_alignmentPadding[4];
	FunctorMethod m_method;
};

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?m@Gen_0055dae0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477DD0@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeNotifyZS@BfmeOwnerZS@@QAEHPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva0055BD60@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?has@Rva004653C0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva004653F0True@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?handleLogoffKey@BfmeAptScreenOnlineShell@@QAEHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeClear@Gen_0055CCE0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_004653e0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477D80@@QBE_NXZ" )() throw( ... );

// Primary APT/GameWindow view: 14 slots including the deleting destructor.
// Placeholder slot names preserve observed stack widths and return carriers;
// they are not proposed original method names.
class BfmeAptScreenBase
{
public:
	BFME_TABLE_BASE
	virtual ~BfmeAptScreenBase();
	virtual void aptSlot1();
	virtual void aptSlot2();
	virtual void aptSlot3();
	virtual void aptSlot4();
	// Retail primary vtable 0x01108F48 entry +0x14 (slot 5) holds the ILT
	// thunk 0x00009219, which routes to the body at 0x0055D680 that
	// OnlineShellShutdown.cpp already defines under its real name. C++
	// overrides a virtual by NAME as well as signature, so this base slot
	// carries the same name: the derived declaration then occupies entry
	// +0x14 instead of being appended as a fifteenth entry. The base's own
	// vftable is not emitted in this TU, so no symbol is claimed for it.
	virtual int shutdown();
	virtual void aptSlot6();
	virtual void aptSlot7();
	virtual void aptSlot8();
	virtual void aptSlot9();
	virtual void aptSlot10();
	virtual void aptSlot11();
	virtual void aptSlot12();
	virtual void aptSlot13();
private:
	BfmeAptScreenBaseLayout<> m_primaryStorage;
};
class S4Owner
{
public:
	virtual ~S4Owner();
private:
	char m_unmodelled[0x30];
};
class _bfme_AptGameWindow : public BfmeAptScreenBase, public S4Owner
{
public:
	_bfme_AptGameWindow(void *context);
	virtual ~_bfme_AptGameWindow();
private:
	char m_tail[0xC];
};

class BfmeAptScreenRef;
class BfmeAptScreenOnlineShell;
BfmeAptScreenOnlineShell *g_obj12F4ACC = 0;

// These are the two by-value holder instantiations used by OnlineShell's
// retail constructor.  Their real constructors are the matched bodies at
// 0x0055CA70 and 0x0055CAE0; keeping the address-derived types here preserves
// the exact wrapper vtables without defining another holder body.
class Rva0055CA70FunctorHolder
{
public:
	Rva0055CA70FunctorHolder( FunctorBinding binding );

	void *m_ptr;
};

class Rva0055CAE0FunctorHolder
{
public:
	Rva0055CAE0FunctorHolder( FunctorBinding binding );

	void *m_ptr;
};

extern "C" void __identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z")() throw(...);
extern "C" void __identifier("?_bfme_showAptScreenWithArg@_bfme_AptGameWindow@@QAEXABVAsciiString@@PAXVRva0050F920FunctorHolder@@@Z")() throw(...);

// These routes are the already matched AptScreenShow.cpp methods at
// 0x00464ED0 and 0x00464FE0, entered through ILTs 338ED/ACFE. The retail ABI
// consumes one pointer-sized intrusive holder. The explicit four-byte member
// pointer bridge preserves that thiscall ABI with the OnlineShell holder
// specializations, without inventing additional names or pins for the body.
class __single_inheritance ShellCallbackRegistry
{
public:
	typedef void (ShellCallbackRegistry::*PlainRegistrar)(const AsciiString &, Rva0055CA70FunctorHolder);
	typedef void (ShellCallbackRegistry::*ArgRegistrar)(const AsciiString &, void *, Rva0055CAE0FunctorHolder);
	static __forceinline PlainRegistrar plainRegistrar()
	{
		union Bits { PlainRegistrar member; void (*code)(); } bits;
		bits.code = __identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z");
		return bits.member;
	}
	static __forceinline ArgRegistrar argRegistrar()
	{
		union Bits { ArgRegistrar member; void (*code)(); } bits;
		bits.code = __identifier("?_bfme_showAptScreenWithArg@_bfme_AptGameWindow@@QAEXABVAsciiString@@PAXVRva0050F920FunctorHolder@@@Z");
		return bits.member;
	}
};

class Image;
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Image.h
class ImageCollection
{
public:
	const Image *findImageByName( const AsciiString &name );
};

extern ImageCollection *TheMappedImageCollection;

// OnlineShell.apt, retail 0x0055D150, object 0x280 bytes.  The factory at
// 0x00104C40 is the named caller; this constructor's two vtable views,
// callback names, and ping-image literals independently anchor its identity.
class __multiple_inheritance BfmeAptScreenOnlineShell
	: public _bfme_AptGameWindow
{
public:
	BfmeAptScreenOnlineShell( void *context );
	virtual ~BfmeAptScreenOnlineShell();
	BFME_TABLE_SLOT( aptSlot1, BfmeAptScreenBase, "?handleLogoffKey@BfmeAptScreenOnlineShell@@QAEHHHH@Z" )
	BFME_TABLE_SLOT( aptSlot2, BfmeAptScreenBase, "?bfmeNotifyZS@BfmeOwnerZS@@QAEHPAX00@Z" )
	BFME_TABLE_SLOT( aptSlot3, BfmeAptScreenBase, "?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z" )
	BFME_TABLE_SLOT( aptSlot4, BfmeAptScreenBase, "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )
	// Retail primary vtable 0x01108F48 entry +0x14 (slot 5) holds the ILT
	// thunk 0x00009219, which routes to the body at 0x0055D680 that
	// OnlineShellShutdown.cpp already defines under its real name. Spelling
	// this slot with that name and with shutdown's public-virtual int(void)
	// signature lets the emitted vftable resolve instead of dangling, and
	// overriding the base's same-named slot keeps the table at fourteen
	// entries.
	virtual int shutdown();
	BFME_TABLE_SLOT( aptSlot6, BfmeAptScreenBase, "?is@Rva00477D80@@QBE_NXZ" )
	BFME_TABLE_SLOT( aptSlot7, BfmeAptScreenBase, "?m@Gen_0055dae0@@QAEIXZ" )
	BFME_TABLE_SLOT( aptSlot8, BfmeAptScreenBase, "?is@Rva00477DD0@@QBE_NXZ" )
	BFME_TABLE_SLOT( aptSlot9, BfmeAptScreenBase, "?has@Rva004653C0@@QAE_NXZ" )
	BFME_TABLE_SLOT( aptSlot10, BfmeAptScreenBase, "?m@Gen_004653e0@@QAE_NXZ" )
	BFME_TABLE_SLOT( aptSlot11, BfmeAptScreenBase, "?Rva004653F0True@@YA_NXZ" )
	BFME_TABLE_SLOT( aptSlot12, BfmeAptScreenBase, "?apply@Rva0055BD60@@QAEXXZ" )
	BFME_TABLE_SLOT( aptSlot13, BfmeAptScreenBase, "?bfmeClear@Gen_0055CCE0@@QAEXXZ" )

private:
	bool m_active;
	char m_pad259[3];
	std::vector<BfmeAptScreenRef *> m_refs;
	AsciiString m_name;
	BfmeAptScreenRef *m_current;
	AsciiString m_fileName;
	const Image *m_pingImage03;
	const Image *m_pingImage02;
	const Image *m_pingImage01;
};

extern void j_0002ba1c();
extern void j_0004253c();
extern void j_0000a58d();
extern void j_000074f0();
extern void j_00046402();
extern void j_000384c9();

typedef char ShellBaseSize[(sizeof(BfmeAptScreenBase) == 0x218) ? 1 : -1];
typedef char ShellRegistrySize[(sizeof(S4Owner) == 0x34) ? 1 : -1];
typedef char ShellAptBaseSize[(sizeof(_bfme_AptGameWindow) == 0x258) ? 1 : -1];
typedef char ShellObjectSize[(sizeof(BfmeAptScreenOnlineShell) == 0x280) ? 1 : -1];
typedef char ShellBindingSize[(sizeof(FunctorBinding) == 16) ? 1 : -1];
typedef char ShellHolderSize[(sizeof(Rva0055CA70FunctorHolder) == 4) ? 1 : -1];

union OnlineShellMethodBits
{
	FunctorMethod m_method;
	unsigned int m_words[ 2 ];
};

BfmeAptScreenOnlineShell::BfmeAptScreenOnlineShell( void *context )
	: _bfme_AptGameWindow( context ), m_current( 0 ), m_fileName( "OnlineLogin" )
{
	if( reinterpret_cast<int &>(g_obj12F4ACC) == 0 )
	{
		reinterpret_cast<int &>(g_obj12F4ACC) = (int)this;
		ShellCallbackRegistry *registry =
			(ShellCallbackRegistry *)( (char *)this + 0x218 );

		{
			OnlineShellMethodBits methodBits;
			methodBits.m_words[ 0 ] = (unsigned int)j_0004253c;
			methodBits.m_words[ 1 ] = 0;
			AsciiString name( "AptOnline::OnInitialized" );
			(registry->*ShellCallbackRegistry::plainRegistrar())( name,
				FunctorBinding( methodBits.m_method, (FunctorTarget *)this ) );
		}

		{
			OnlineShellMethodBits methodBits;
			methodBits.m_words[ 0 ] = (unsigned int)j_0000a58d;
			methodBits.m_words[ 1 ] = 0;
			AsciiString name( "AptOnline::ShellLoadScreen" );
			(registry->*ShellCallbackRegistry::plainRegistrar())( name,
				FunctorBinding( methodBits.m_method, (FunctorTarget *)this ) );
		}

		{
			OnlineShellMethodBits methodBits;
			methodBits.m_words[ 0 ] = (unsigned int)j_000074f0;
			methodBits.m_words[ 1 ] = 0;
			AsciiString name( "AptOnline::ShellUnloadScreen" );
			(registry->*ShellCallbackRegistry::plainRegistrar())( name,
				FunctorBinding( methodBits.m_method, (FunctorTarget *)this ) );
		}

		{
			OnlineShellMethodBits methodBits;
			methodBits.m_words[ 0 ] = (unsigned int)j_00046402;
			methodBits.m_words[ 1 ] = 0;
			AsciiString name( "AptOnline::Options" );
			(registry->*ShellCallbackRegistry::plainRegistrar())( name,
				FunctorBinding( methodBits.m_method, (FunctorTarget *)this ) );
		}

		{
			OnlineShellMethodBits methodBits;
			methodBits.m_words[ 0 ] = (unsigned int)j_000384c9;
			methodBits.m_words[ 1 ] = 0;
			AsciiString name( "AptOnline::ShellExit" );
			(registry->*ShellCallbackRegistry::plainRegistrar())( name,
				FunctorBinding( methodBits.m_method, (FunctorTarget *)this ) );
		}

		{
			OnlineShellMethodBits methodBits;
			methodBits.m_words[ 0 ] = (unsigned int)j_0002ba1c;
			methodBits.m_words[ 1 ] = 0;
			AsciiString name( "OnlineShellStartScreen" );
			(registry->*ShellCallbackRegistry::argRegistrar())( name, (void *)0,
				FunctorBinding( methodBits.m_method, (FunctorTarget *)this ) );
		}

		{
			OnlineShellMethodBits methodBits;
			methodBits.m_words[ 0 ] = (unsigned int)j_0002ba1c;
			methodBits.m_words[ 1 ] = 0;
			AsciiString name( "OnlineAdvMode" );
			(registry->*ShellCallbackRegistry::argRegistrar())( name, (void *)1,
				FunctorBinding( methodBits.m_method, (FunctorTarget *)this ) );
		}

		{
			AsciiString onlineOrNetwork( "APT:OnlineOrNetwork" );
			g_theWindowManager->bfme_setAptText( onlineOrNetwork,
				TheGameText->fetch( "APT:Online", 0 ) );
		}
		m_pingImage03 = TheMappedImageCollection->findImageByName(
			AsciiString( "AptPing03" ) );
		m_pingImage02 = TheMappedImageCollection->findImageByName(
			AsciiString( "AptPing02" ) );
		m_pingImage01 = TheMappedImageCollection->findImageByName(
			AsciiString( "AptPing01" ) );
	}
}
