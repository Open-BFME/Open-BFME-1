// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// BfmeAptScreenQuitMenu constructor, retail 0x0056A2F0, 1024 bytes.

#include "../../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
inline UnicodeString::UnicodeString(const UnicodeString &that) { ((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&that); }
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }


#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen_dtor_00569d10@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00569CC0FunctorInvoke@@QAEXXZ" )() throw( ... );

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

class WindowManager
{
public:
	__declspec( noinline ) void bfme_showBackground( int kind );
	void bfme_setAptText( const AsciiString &name, const UnicodeString &text );
};

extern WindowManager *g_rva012F19E8WindowManager;

class __multiple_inheritance FunctorTarget;
typedef void (FunctorTarget::*FunctorMethod)( void );

// The registered addresses are retail's incremental-link thunks.
#define optionsScreenThunk j_00007be9
void optionsScreenThunk();
#define restartMissionThunk j_0000a010
void restartMissionThunk();
#define returnToGameThunk j_0000dbf2
void returnToGameThunk();
#define saveMenuThunk j_000198c1
void saveMenuThunk();
#define exitMissionThunk j_0003754c
void exitMissionThunk();

union BfmeObjectivesMethodBits
{
	FunctorMethod method;
	struct
	{
		void (*code)();
		int delta;
	} raw;
};

__forceinline FunctorMethod bfmeObjectivesMethodFromThunk( void (*code)() )
{
	BfmeObjectivesMethodBits bits;
	bits.raw.code = code;
	bits.raw.delta = 0;
	return bits.method;
}

struct FunctorBinding
{
	FunctorBinding( FunctorMethod method, FunctorTarget *target )
		: m_target( target ), m_method( method ) {}

	FunctorTarget *m_target;
	unsigned int m_unmodelled;
	FunctorMethod m_method;
};

class FunctorWrapperHead
{
public:
	FunctorWrapperHead() : m_refCount( 0 ) {}
	virtual void invoke() = 0;

	unsigned int m_refCount;
public:
	BFME_TABLE_BASE
	virtual void functorWrapperHeadSlot01() = 0;
};

class Rva00569C80FunctorWrapper : public FunctorWrapperHead
{
public:
	Rva00569C80FunctorWrapper( const FunctorBinding &binding )
		: m_binding( binding ) {}

	FunctorBinding m_binding;
public:
	BFME_TABLE_SLOT( invoke, FunctorWrapperHead, "??_GGen_dtor_00569d10@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( functorWrapperHeadSlot01, FunctorWrapperHead, "?invoke@Rva00569CC0FunctorInvoke@@QAEXXZ" )
};

class Rva0056A280FunctorHolder
{
public:
	__forceinline Rva0056A280FunctorHolder( FunctorBinding binding )
	{
		m_ptr = new Rva00569C80FunctorWrapper( binding );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}
	Rva0056A280FunctorHolder( const Rva0056A280FunctorHolder &other )
		: m_ptr( other.m_ptr ) {}

	Rva00569C80FunctorWrapper *m_ptr;
};

#define QuitMenuHolder Rva0056A210FunctorHolder
class QuitMenuHolder
{
public:
	QuitMenuHolder( FunctorBinding binding );

private:
	void *m_ptr;
};

class QuitMenuRegistry
{
public:
	void showAptScreen( const AsciiString &name, QuitMenuHolder callback );
	void showAptScreenWithArg( const AsciiString &name, void *argument,
		Rva0056A280FunctorHolder callback );
};
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z")() throw(...);
typedef void (QuitMenuRegistry::*ShowAptScreenBodyFn)(const AsciiString &, QuitMenuHolder);
static __forceinline ShowAptScreenBodyFn showAptScreenBody()
{
	union { void (*symbol)(); ShowAptScreenBodyFn member; } body;
	body.symbol = &__identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z");
	return body.member;
}
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?_bfme_showAptScreenWithArg@_bfme_AptGameWindow@@QAEXABVAsciiString@@PAXVRva0050F920FunctorHolder@@@Z")() throw(...);
typedef void (QuitMenuRegistry::*ShowAptScreenWithArgBodyFn)(const AsciiString &, void *, Rva0056A280FunctorHolder);
static __forceinline ShowAptScreenWithArgBodyFn showAptScreenWithArgBody()
{
	union { void (*symbol)(); ShowAptScreenWithArgBodyFn member; } body;
	body.symbol = &__identifier("?_bfme_showAptScreenWithArg@_bfme_AptGameWindow@@QAEXABVAsciiString@@PAXVRva0050F920FunctorHolder@@@Z");
	return body.member;
}

class _bfme_AptGameWindow
{
public:
	_bfme_AptGameWindow( void *context );
	virtual ~_bfme_AptGameWindow();

private:
	char m_unmodelled[ 0x254 ];
};

class BfmeAptFunctorMarker {};

class BfmeH1065;

// ILT 0x00015235 reaches the native eight-word dispatcher at 0x004675F0.
class BfmeLevelAN
{
public:
	char *bfmeBuildAN( unsigned int level, int p2, int p3, int p4,
		int p5, int p6, int p7, int p8 );
};

int bfmeAptLevel00465CE0( BfmeH1065 *self );

enum RecorderModeType
{
	RECORDERMODETYPE_RECORD,
	RECORDERMODETYPE_PLAYBACK,
	RECORDERMODETYPE_NONE
};

class RecorderClass
{
public:
	RecorderModeType getMode();
};

extern RecorderClass *TheRecorder;

class GameLogic
{
public:
	char m_unmodelled[ 0x10C ];
	int m_gameMode;
};

extern GameLogic *TheGameLogic;

class Glo012F1028Type
{
public:
	char m_unmodelled[ 0x2C ];
	unsigned char m_campaignLoaded;
	unsigned char m_campaignActive;
};

// Retail 0x012F1028 is EA's TheLivingWorldLogic (data_rows.csv owns
// ?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A, LivingWorldLogic.cpp); the
// Glo012F1028 spelling is only a pin nothing defines.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
#define Glo012F1028 ( reinterpret_cast<Glo012F1028Type *>( TheLivingWorldLogic ) )

// ILT 0x00025A77 targets the ledger-owned 0x003BED00 predicate.
class Rva003BDEC0
{
public:
	bool allowed();
};

class Gen_00609320
{
public:
	char m_unmodelled[ 4 ];
	void *m_at04;
};

// Retail 0x012F7048 is ?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A (data_rows.csv,
// GameClient/LivingWorld.cpp); g_bfmeStateDF was only a pin.
class Rva006092D0State;
extern Rva006092D0State *g_rva012F7048LivingWorld;
#define g_bfmeStateDF ( *(Gen_00609320 **)&g_rva012F7048LivingWorld )

extern "C" const void *__identifier("??_7BfmeAptScreenQuitMenu@@6B_bfme_AptGameWindow@@@")[];
#define BfmeAptScreenQuitMenuVftable __identifier("??_7BfmeAptScreenQuitMenu@@6B_bfme_AptGameWindow@@@")
extern "C" const void *__identifier("??_7BfmeAptScreenQuitMenu@@6BBfmeAptScreenQuitMenuSecondary@@@")[];
#define BfmeAptScreenQuitMenuSecondaryVftable __identifier("??_7BfmeAptScreenQuitMenu@@6BBfmeAptScreenQuitMenuSecondary@@@")
class BfmeAptScreenQuitMenu;
BfmeAptScreenQuitMenu *g_obj12F4B40 = 0;
extern const char *g_012B7E30;

class __declspec(novtable) __multiple_inheritance BfmeAptScreenQuitMenu
	: public _bfme_AptGameWindow, public BfmeAptFunctorMarker
{
public:
	BfmeAptScreenQuitMenu( void *context );

	void _bfme_onInitialized( const char *name );
	void _bfme_loadMenu005694E0(const char *);
	void _bfme_hasFocus();

private:
	bool m_field258;
	bool m_field259;
	bool m_field25A;
	int m_field25C;
};

// Retail callback is ILT VA00410B86 (E9 -> RVA005691A0).
// Keep its address identity; the callback ABI is not invoked here.
extern "C" void __identifier("?bfmeFormat@@YGXHPAD_N@Z")() throw(...);

union QuitMenuMethodBits
{
	FunctorMethod m_method;
	unsigned int m_words[ 2 ];
};

BfmeAptScreenQuitMenu::BfmeAptScreenQuitMenu( void *context )
	: _bfme_AptGameWindow( context )
{
	*(const void ***)( (char *)this ) = BfmeAptScreenQuitMenuVftable;
	*(const void ***)( (char *)this + 0x218 ) =
		BfmeAptScreenQuitMenuSecondaryVftable;
	m_field258 = false;
	m_field259 = false;
	m_field25A = false;
	m_field25C = 0;
	FunctorMethod callback;
	QuitMenuMethodBits methodBits;

	if( reinterpret_cast<void * &>(g_obj12F4B40) == 0 )
	{
		reinterpret_cast<void * &>(g_obj12F4B40) = this;
		QuitMenuRegistry *registry =
			(QuitMenuRegistry *)( (char *)this + 0x218 );

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenQuitMenu::_bfme_onInitialized;
			AsciiString name( "AptQuitMenu::OnInitialized" );
			(registry->*showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( restartMissionThunk );
			AsciiString name( "AptQuitMenu::RestartMission" );
			(registry->*showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( exitMissionThunk );
			AsciiString name( "AptQuitMenu::ExitMission" );
			(registry->*showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( optionsScreenThunk );
			AsciiString name( "AptQuitMenu::OptionsScreen" );
			(registry->*showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( returnToGameThunk );
			AsciiString name( "AptQuitMenu::ReturnToGame" );
			(registry->*showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( saveMenuThunk );
			AsciiString name( "AptQuitMenu::SaveMenu" );
			(registry->*showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenQuitMenu::_bfme_loadMenu005694E0;
			AsciiString name( "AptQuitMenu::LoadMenu" );
			(registry->*showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			methodBits.m_words[ 0 ] = reinterpret_cast<unsigned int>( &__identifier("?bfmeFormat@@YGXHPAD_N@Z") );
			methodBits.m_words[ 1 ] = 0;
			callback = methodBits.m_method;
			FunctorBinding binding( callback, (FunctorTarget *)this );
			const char *hasFocus = *(const char *volatile *)&g_012B7E30;
			AsciiString name( hasFocus );
			(registry->*showAptScreenWithArgBody())( name, (void *)0,
				Rva0056A280FunctorHolder( binding ) );
		}

		g_rva012F19E8WindowManager->bfme_showBackground( 2 );

		GameLogic *gameLogic = TheGameLogic;
		if( gameLogic && ( gameLogic->m_gameMode == 1 ||
			gameLogic->m_gameMode == 5 ) )
		{
			AsciiString pause( "APT:Pause" );
			g_rva012F19E8WindowManager->bfme_setAptText(
				pause, TheGameText->fetch( "GUI:Menu" ) );
		}
	}
}

void BfmeAptScreenQuitMenu::_bfme_onInitialized( const char * )
{
	if( TheGameLogic &&
		( TheGameLogic->m_gameMode == 1 ||
		  TheGameLogic->m_gameMode == 5 ) )
		goto disableRestart;

	if( !TheRecorder || TheRecorder->getMode() != RECORDERMODETYPE_PLAYBACK )
	{
		if( !Glo012F1028 || !Glo012F1028->m_campaignLoaded ||
			!Glo012F1028->m_campaignActive )
			return;

		((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN(
			bfmeAptLevel00465CE0( (BfmeH1065 *)this ), reinterpret_cast<int>("disableButton"), 1, reinterpret_cast<int>("Restart"),
			0, 0, 0, 0 );

		if( !((Rva003BDEC0 *)Glo012F1028)->allowed() )
			goto disableSaveLoad;
		if( g_bfmeStateDF->m_at04 )
			return;
		goto disableSaveLoad;
	}

	disableRestart:
	((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN(
		bfmeAptLevel00465CE0( (BfmeH1065 *)this ), reinterpret_cast<int>("disableButton"), 1, reinterpret_cast<int>("Restart"),
		0, 0, 0, 0 );

	goto disableSaveLoad;

	disableSaveLoad:
	((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN(
		bfmeAptLevel00465CE0( (BfmeH1065 *)this ), reinterpret_cast<int>("disableButton"), 1, reinterpret_cast<int>("Save"),
		0, 0, 0, 0 );
	((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN(
			bfmeAptLevel00465CE0( (BfmeH1065 *)this ), reinterpret_cast<int>("disableButton"), 1, reinterpret_cast<int>("Load"),
			0, 0, 0, 0 );
}
