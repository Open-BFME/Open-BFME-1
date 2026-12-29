#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// stlport
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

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
extern "C" void __identifier( "?Rva005165C0Constant@@YAIXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_004653e0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00511210Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )() throw( ... );
extern "C" void __identifier( "?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00511220Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva004653F0True@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva00514A40@AptInGameChat@@QAEHHPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?update@AptInGameChat@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Rva00511830Owner@@QAEHIII@Z" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477DD0@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?has@Rva004653C0@@QAE_NXZ" )() throw( ... );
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
	virtual void aptSlot5();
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

extern "C" void __identifier( "??0GenBase00479230@@QAE@XZ" )() throw( ... );
class BfmeThingTC { public: __forceinline void bfmeBaseTC(  )
	{
		union { void (*symbol)(); void (BfmeThingTC::*member)(  ); } call;
		call.symbol = &__identifier( "??0GenBase00479230@@QAE@XZ" );
		(this->*call.member)(  );
	} };
// Retail table 0x011051EC is the vftable of Rva011051ECSkirmishField, the
// defining name recorded for that address in dir32_addresses.csv.
extern "C" const void *__identifier("??_7Rva011051ECSkirmishField@@6B@")[];
#define g_bfmeRva011051ECVt __identifier("??_7Rva011051ECSkirmishField@@6B@")

class Rva005127A0InGameChat;
extern Rva005127A0InGameChat *g_Rva005127A0InGameChat;   // 0x012F4988

// Opaque 16-byte gadget hook view. The existing constructor route 21FFD
// initializes the 12-byte base at 479230; its matching teardown at 479A30
// detaches the owner callback and restores the base table. Table 11051EC has
// deleting-destructor, input, and system slots; this view does not emit it.
class InGameChatSlot
{
public:
	InGameChatSlot()
	{
		((BfmeThingTC *)this)->bfmeBaseTC();
		m_bfmeVft = (void *)g_bfmeRva011051ECVt;
		m_bfmeWhat = (void *)4;
	}
	~InGameChatSlot();


	void *m_bfmeVft;
	unsigned char m_bfmeGap[ 8 ];
	void *m_bfmeWhat;
};

class Rva00512B70FunctorHolder
{
public:
	Rva00512B70FunctorHolder( FunctorBinding binding );
	Rva00512B70FunctorHolder( const Rva00512B70FunctorHolder &other ) throw()
	{
		m_ptr = other.m_ptr;
		if (m_ptr) ++((unsigned int *)m_ptr)[1];
	}
	~Rva00512B70FunctorHolder();

private:
	void *m_ptr;
};

class Rva00512BE0FunctorHolder
{
public:
	Rva00512BE0FunctorHolder( FunctorBinding binding );
	Rva00512BE0FunctorHolder( const Rva00512BE0FunctorHolder &other ) throw()
	{
		m_ptr = other.m_ptr;
		if (m_ptr) ++((unsigned int *)m_ptr)[1];
	}
	~Rva00512BE0FunctorHolder();

private:
	void *m_ptr;
};

class Rva00512C50FunctorHolder
{
public:
	Rva00512C50FunctorHolder( FunctorBinding binding );
	Rva00512C50FunctorHolder( const Rva00512C50FunctorHolder &other ) throw()
	{
		m_ptr = other.m_ptr;
		if (m_ptr) ++((unsigned int *)m_ptr)[1];
	}
	~Rva00512C50FunctorHolder();

private:
	void *m_ptr;
};

extern "C" void __identifier("?_bfme_setAptScreenRef@@YAXABVAsciiString@@VRva0050F840FunctorHolder@@@Z")() throw(...);
extern "C" void __identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z")() throw(...);
extern "C" void __identifier("?_bfme_showAptScreenWithArg@_bfme_AptGameWindow@@QAEXABVAsciiString@@PAXVRva0050F920FunctorHolder@@@Z")() throw(...);
typedef void (*InitRegistrar)(const AsciiString &, Rva00512B70FunctorHolder);

// Already identified registrar routes: the cdecl InitGadgets entry 3DF14,
// and S4Owner methods 338ED/ACFE, whose pointer-sized holder ABI is shared
// by these three concrete, already matched wrapper constructor types.
class __single_inheritance InGameChatRegistry
{
public:
 typedef void (InGameChatRegistry::*PlainRegistrar)(const AsciiString &, Rva00512BE0FunctorHolder);
 typedef void (InGameChatRegistry::*ArgRegistrar)(const AsciiString &, void *, Rva00512C50FunctorHolder);
 static __forceinline PlainRegistrar plainRegistrar()
 {
  union Bits { PlainRegistrar member; void (*code)(); } bits;
  bits.code=__identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z"); return bits.member;
 }
 static __forceinline ArgRegistrar argRegistrar()
 {
  union Bits { ArgRegistrar member; void (*code)(); } bits;
  bits.code=__identifier("?_bfme_showAptScreenWithArg@_bfme_AptGameWindow@@QAEXABVAsciiString@@PAXVRva0050F920FunctorHolder@@@Z"); return bits.member;
 }
};

// InGameChat.apt, retail 0x001050C0, object 0x2A4 bytes.
class __multiple_inheritance AptInGameChat
	: public _bfme_AptGameWindow
{
public:
	AptInGameChat( void *context );
	virtual ~AptInGameChat();
	BFME_TABLE_SLOT( aptSlot1, BfmeAptScreenBase, "?handle@Rva00511830Owner@@QAEHIII@Z" )
	BFME_TABLE_SLOT( aptSlot2, BfmeAptScreenBase, "?rva00514A40@AptInGameChat@@QAEHHPAX0@Z" )
	BFME_TABLE_SLOT( aptSlot3, BfmeAptScreenBase, "?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z" )
	BFME_TABLE_SLOT( aptSlot4, BfmeAptScreenBase, "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )
	BFME_TABLE_SLOT( aptSlot5, BfmeAptScreenBase, "?update@AptInGameChat@@UAEHXZ" )
	BFME_TABLE_SLOT( aptSlot6, BfmeAptScreenBase, "?is@Rva00477D80@@QBE_NXZ" )
	BFME_TABLE_SLOT( aptSlot7, BfmeAptScreenBase, "?Rva005165C0Constant@@YAIXZ" )
	BFME_TABLE_SLOT( aptSlot8, BfmeAptScreenBase, "?is@Rva00477DD0@@QBE_NXZ" )
	BFME_TABLE_SLOT( aptSlot9, BfmeAptScreenBase, "?has@Rva004653C0@@QAE_NXZ" )
	BFME_TABLE_SLOT( aptSlot10, BfmeAptScreenBase, "?m@Gen_004653e0@@QAE_NXZ" )
	BFME_TABLE_SLOT( aptSlot11, BfmeAptScreenBase, "?Rva004653F0True@@YA_NXZ" )
	BFME_TABLE_SLOT( aptSlot12, BfmeAptScreenBase, "?Rva00511210Noop@@YAXXZ" )
	BFME_TABLE_SLOT( aptSlot13, BfmeAptScreenBase, "?Rva00511220Noop@@YAXXZ" )
private:
	int m_field258;
	char m_padding25C[ 4 ];
	int m_field260;
	int m_field264;
	int m_field268;
	char m_padding26C[ 4 ];
	InGameChatSlot m_firstControl;
	InGameChatSlot m_secondControl;
	bool m_field290;
	bool m_field291;
	bool m_field292;
	bool m_field293;
	bool m_field294;
	bool m_field295;
	char m_padding296[ 2 ];
	int m_field298;
	int m_field29C;
	int m_field2A0;
};

typedef char ChatObjectSize[(sizeof(AptInGameChat)==0x2A4)?1:-1];
typedef char ChatAptBaseSize[(sizeof(_bfme_AptGameWindow)==0x258)?1:-1];
typedef char ChatControlSize[(sizeof(InGameChatSlot)==0x10)?1:-1];
union InGameChatMethodBits { FunctorMethod member; unsigned int words[2]; };
extern void j_00010280();
extern void j_00014231();
extern void j_00019d3f();
extern void j_0001b40a();
extern void j_00040d90();
extern void j_0001ce63();
extern void j_00018dd1();
extern void j_0002263d();

AptInGameChat::AptInGameChat( void *context )
	: _bfme_AptGameWindow( context ), m_field258(0), m_field260(0), m_field264(0), m_field268(0)
{
	InGameChatRegistry *registry =
		(InGameChatRegistry *)( (char *)this + 0x218 );

	m_field290 = true;
	m_field291 = false;
	m_field292 = true;
	m_field293 = false;
	m_field294 = true;
	m_field295 = false;
	m_field298 = 0;
	m_field29C = 0;
	m_field2A0 = 0;

	if( g_Rva005127A0InGameChat == 0 )
	{
		g_Rva005127A0InGameChat = (Rva005127A0InGameChat *)this;

		{
			InGameChatMethodBits callback;
			callback.words[0]=(unsigned int)j_00010280;
			callback.words[1]=0;
			AsciiString name( "AptInGameChat::InitGadgets" );
			((InitRegistrar)__identifier("?_bfme_setAptScreenRef@@YAXABVAsciiString@@VRva0050F840FunctorHolder@@@Z"))( name,
				Rva00512B70FunctorHolder( FunctorBinding( callback.member, (FunctorTarget *)this ) ) );
		}

		{
			InGameChatMethodBits callback;
			callback.words[0]=(unsigned int)j_00014231;
			callback.words[1]=0;
			AsciiString name( "AptInGameChat::OnInitialized" );
			(registry->*InGameChatRegistry::plainRegistrar())( name,
				Rva00512BE0FunctorHolder( FunctorBinding( callback.member, (FunctorTarget *)this ) ) );
		}

		{
			InGameChatMethodBits callback;
			callback.words[0]=(unsigned int)j_00019d3f;
			callback.words[1]=0;
			AsciiString name( "AptInGameChat::OnClosed" );
			(registry->*InGameChatRegistry::plainRegistrar())( name,
				Rva00512BE0FunctorHolder( FunctorBinding( callback.member, (FunctorTarget *)this ) ) );
		}

		{
			InGameChatMethodBits callback;
			callback.words[0]=(unsigned int)j_0001b40a;
			callback.words[1]=0;
			AsciiString name( "AptInGameChat::Close" );
			(registry->*InGameChatRegistry::plainRegistrar())( name,
				Rva00512BE0FunctorHolder( FunctorBinding( callback.member, (FunctorTarget *)this ) ) );
		}

		{
			InGameChatMethodBits callback;
			callback.words[0]=(unsigned int)j_00040d90;
			callback.words[1]=0;
			AsciiString name( "AptInGameChat::Send" );
			(registry->*InGameChatRegistry::plainRegistrar())( name,
				Rva00512BE0FunctorHolder( FunctorBinding( callback.member, (FunctorTarget *)this ) ) );
		}

		{
			InGameChatMethodBits callback;
			callback.words[0]=(unsigned int)j_0001ce63;
			callback.words[1]=0;
			AsciiString name( "AptInGameChat::OnBttnAddFriend" );
			(registry->*InGameChatRegistry::plainRegistrar())( name,
				Rva00512BE0FunctorHolder( FunctorBinding( callback.member, (FunctorTarget *)this ) ) );
		}

		{
			InGameChatMethodBits callback;
			callback.words[0]=(unsigned int)j_00018dd1;
			callback.words[1]=0;
			AsciiString name( "AptInGameChat::OnBttnRemoveFriend" );
			(registry->*InGameChatRegistry::plainRegistrar())( name,
				Rva00512BE0FunctorHolder( FunctorBinding( callback.member, (FunctorTarget *)this ) ) );
		}

		{
			InGameChatMethodBits callback;
			callback.words[0]=(unsigned int)j_0002263d;
			callback.words[1]=0;
			AsciiString name( "ScreenType" );
			(registry->*InGameChatRegistry::argRegistrar())( name, (void *)0,
				Rva00512C50FunctorHolder( FunctorBinding( callback.member, (FunctorTarget *)this ) ) );
		}
	}
}


Rva005127A0InGameChat *g_Rva005127A0InGameChat;
