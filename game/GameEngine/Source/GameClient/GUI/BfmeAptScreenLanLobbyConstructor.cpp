#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Retail 0x00519F90, 1193 bytes. LanLobby.apt factory and the matched
// destructor at 5199A0 establish the three interfaces at +0/+218/+258,
// Skirmish state at +25C, LAN preferences at +390 and chat hook at +3C0.
// The opaque state extent is 0x134 from both enclosing objects; its matched
// constructor writes through +128 and leaves the final eight bytes untouched.
// stlport
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
struct UnicodeStringData
{
	unsigned int m_refCount;
	unsigned short m_length;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
class UnicodeString
{
public:
	static UnicodeString TheEmptyString;

	UnicodeString() : m_data( 0 ) {}
	UnicodeString( const unsigned short *text );
	UnicodeString( const UnicodeString &other )
	{
		((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(
			*(const StringBase<unsigned short> *)&other );
	}
	~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }
	void format( UnicodeString format, ... );
	void format( const unsigned short *format, ... );
	void concat( const unsigned short *text, int length );
	void set( const UnicodeString &other )
	{
		((StringBase<unsigned short> *)this)->set(
			*(const StringBase<unsigned short> *)&other );
	}
	void trim()
	{
		((StringBase<unsigned short> *)this)->trim();
	}
	bool isEmpty() const { return !m_data || m_data->m_length == 0; }

private:
	UnicodeStringData *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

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
extern WindowManager *g_rva012F19E8WindowManager;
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
extern "C" void __identifier( "?get@Rva00519B60FieldAddress@@QAEPADXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoLE@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva005169A0Ret4@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?wrap@Rva005169B0@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoECI@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477DD0@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1078B@BfmeQ1078@@QAEHHDD@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_004653e0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva004653F0True@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva00519150@BfmeAptScreenLanLobby@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?showError@BfmeAptScreenLanLobby@@QAEXABVUnicodeString@@H@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva00518BF0LobbyView@@QAE_NPAVGameSlot@@H@Z" )() throw( ... );
extern "C" void __identifier( "?applySlotPlayerTemplate@BfmeAptScreenLanLobby@@QAE_NPAVGameSlot@@H@Z" )() throw( ... );
extern "C" void __identifier( "?applySlotTeam@BfmeAptScreenLanLobby@@QAE_NPAVGameSlot@@H@Z" )() throw( ... );
extern "C" void __identifier( "?rva00517B60@BfmeAptScreenLanLobby@@QAE_NPAVGameSlot@@W4SlotState@@H@Z" )() throw( ... );
extern "C" void __identifier( "?applySlotStartPos@BfmeAptScreenLanLobby@@QAE_NPAVGameSlot@@H@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeMapChanged@BfmeAptScreenLanLobby@@QAE_NPBVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?wrap@Rva005169E0@@QAEEH@Z" )() throw( ... );
extern "C" void __identifier( "?copyLanNameRva005171A0@BfmeAptScreenLanLobby@@QAEXAAVUnicodeString@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva00517220@BfmeAptScreenLanLobby@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva00516A30@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?apply@Rva0051A5A0Host@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )() throw( ... );
extern "C" void __identifier( "?has@Rva004653C0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?update256@AlphaEdgeTextureClass@@IAEHPAVWorldHeightMap@@@Z" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477D80@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0051a6b0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?rva00518610@BfmeAptScreenLanLobby@@UAEHIII@Z" )() throw( ... );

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


// Actual additional interface table1105690: deleting destructor followed by
// fifteen pure slots. Derived table1105A28 preserves their observed carriers
// and stack widths; placeholder names do not assert original spellings.
class BfmeAptScreenSecondary
{
public:
	BFME_TABLE_BASE
 virtual ~BfmeAptScreenSecondary() {}
 virtual void ownerSlot1()=0;
 virtual void ownerSlot2()=0;
 virtual void ownerSlot3()=0;
 virtual void ownerSlot4()=0;
 virtual void ownerSlot5()=0;
 virtual void ownerSlot6()=0;
 virtual void ownerSlot7()=0;
 virtual void ownerSlot8()=0;
 virtual void ownerSlot9()=0;
 virtual void ownerSlot10()=0;
 virtual void ownerSlot11()=0;
 virtual void ownerSlot12()=0;
 virtual void ownerSlot13()=0;
 virtual void ownerSlot14()=0;
 virtual void ownerSlot15()=0;
};
class Gen00529110Owner;
class SkirmishScreenState
{
public:
 SkirmishScreenState(Gen00529110Owner *,int);
 ~SkirmishScreenState();
private:
 char m_extent[0x134];
};
class LANPreferences
{
public:
 LANPreferences();
 virtual ~LANPreferences();
private:
 char m_extent[0x10];
};
extern "C" void __identifier( "??0GenBase00479230@@QAE@XZ" )() throw( ... );
class BfmeThingTC { public: __forceinline void bfmeBaseTC(  )
	{
		union { void (*symbol)(); void (BfmeThingTC::*member)(  ); } call;
		call.symbol = &__identifier( "??0GenBase00479230@@QAE@XZ" );
		(this->*call.member)(  );
	} };
// Direct reference to the retail table ??_7Rva005166B0@@6B@, spelled with
// __identifier as the repo does elsewhere; defines no table. The array type
// keeps the decay-to-pointer that retail's `mov dword ptr [eax], imm32` needs.
extern "C" const char __identifier("??_7Rva005166B0@@6B@")[];
// Opaque gadget hook. Existing17B base route479230 initializes the first
// twelve bytes; real table11056DC has deleting-destructor/input/system slots.
// The screen configures the remaining payload after this constructor returns.
class LanLobbyTail
{
public:
 LanLobbyTail()
 {
  ((BfmeThingTC *)this)->bfmeBaseTC();
  m_vptr=(void *)__identifier("??_7Rva005166B0@@6B@");
 }
 ~LanLobbyTail();
public:
 void *m_vptr; char m_base[8]; int m_value;
 bool m_flag0,m_flag1,m_flag2,m_flag3;
 int m_kind; bool m_flag4; char m_pad[3];
};
class Rva00518B10FunctorHolder
{
public:
 Rva00518B10FunctorHolder(FunctorBinding binding);
 Rva00518B10FunctorHolder(const Rva00518B10FunctorHolder &other) throw() : m_ptr(other.m_ptr)
 { if(m_ptr) ++((unsigned int*)m_ptr)[1]; }
 ~Rva00518B10FunctorHolder();
private:
 void *m_ptr;
};
class Rva00518B80FunctorHolder
{
public:
 Rva00518B80FunctorHolder(FunctorBinding binding);
 Rva00518B80FunctorHolder(const Rva00518B80FunctorHolder &other) throw() : m_ptr(other.m_ptr)
 { if(m_ptr) ++((unsigned int*)m_ptr)[1]; }
 ~Rva00518B80FunctorHolder();
private:
 void *m_ptr;
};
extern "C" void __identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z")() throw(...);
extern "C" void __identifier("?_bfme_setAptScreenRef@@YAXABVAsciiString@@VRva0050F840FunctorHolder@@@Z")() throw(...);
extern "C" void __identifier("?restorePreferencesRva005195B0@BfmeAptScreenLanLobby@@QAEXXZ")() throw(...);
typedef void (*LanInitRegistrar)(const AsciiString &,Rva00518B80FunctorHolder);
class __single_inheritance LanRegistry
{
public:
 typedef void (LanRegistry::*Plain)(const AsciiString &,Rva00518B10FunctorHolder);
 static __forceinline Plain registrar()
 { union Bits { Plain member; void(*code)(); } bits; bits.code=__identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z");return bits.member; }
};
class BfmeAptScreenLanLobby :public _bfme_AptGameWindow, public BfmeAptScreenSecondary
{
public:
 BfmeAptScreenLanLobby(void *context);
 virtual ~BfmeAptScreenLanLobby();
	BFME_TABLE_SLOT( aptSlot1, BfmeAptScreenBase, "?bfmeGo1078B@BfmeQ1078@@QAEHHDD@Z" )
	BFME_TABLE_SLOT( aptSlot2, BfmeAptScreenBase, "?rva00518610@BfmeAptScreenLanLobby@@UAEHIII@Z" )
	BFME_TABLE_SLOT( aptSlot3, BfmeAptScreenBase, "?update256@AlphaEdgeTextureClass@@IAEHPAVWorldHeightMap@@@Z" )
	BFME_TABLE_SLOT( aptSlot4, BfmeAptScreenBase, "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )
	BFME_TABLE_SLOT( aptSlot5, BfmeAptScreenBase, "?rva00519150@BfmeAptScreenLanLobby@@QAEHXZ" )
	BFME_TABLE_SLOT( aptSlot6, BfmeAptScreenBase, "?is@Rva00477D80@@QBE_NXZ" )
	BFME_TABLE_SLOT( aptSlot7, BfmeAptScreenBase, "?m@Gen_0051a6b0@@QAEIXZ" )
	BFME_TABLE_SLOT( aptSlot8, BfmeAptScreenBase, "?is@Rva00477DD0@@QBE_NXZ" )
	BFME_TABLE_SLOT( aptSlot9, BfmeAptScreenBase, "?has@Rva004653C0@@QAE_NXZ" )
	BFME_TABLE_SLOT( aptSlot10, BfmeAptScreenBase, "?m@Gen_004653e0@@QAE_NXZ" )
	BFME_TABLE_SLOT( aptSlot11, BfmeAptScreenBase, "?Rva004653F0True@@YA_NXZ" )
	BFME_TABLE_SLOT( aptSlot12, BfmeAptScreenBase, "?method@Rva00516A30@@UAEXXZ" )
	BFME_TABLE_SLOT( aptSlot13, BfmeAptScreenBase, "?apply@Rva0051A5A0Host@@QAEXXZ" )
 BFME_TABLE_SLOT( ownerSlot1, BfmeAptScreenSecondary, "?get@Rva00519B60FieldAddress@@QAEPADXZ" )
 BFME_TABLE_SLOT( ownerSlot2, BfmeAptScreenSecondary, "?showError@BfmeAptScreenLanLobby@@QAEXABVUnicodeString@@H@Z" )
 BFME_TABLE_SLOT( ownerSlot3, BfmeAptScreenSecondary, "?apply@Rva00518BF0LobbyView@@QAE_NPAVGameSlot@@H@Z" )
 BFME_TABLE_SLOT( ownerSlot4, BfmeAptScreenSecondary, "?applySlotPlayerTemplate@BfmeAptScreenLanLobby@@QAE_NPAVGameSlot@@H@Z" )
 BFME_TABLE_SLOT( ownerSlot5, BfmeAptScreenSecondary, "?applySlotTeam@BfmeAptScreenLanLobby@@QAE_NPAVGameSlot@@H@Z" )
 BFME_TABLE_SLOT( ownerSlot6, BfmeAptScreenSecondary, "?rva00517B60@BfmeAptScreenLanLobby@@QAE_NPAVGameSlot@@W4SlotState@@H@Z" )
 BFME_TABLE_SLOT( ownerSlot7, BfmeAptScreenSecondary, "?applySlotStartPos@BfmeAptScreenLanLobby@@QAE_NPAVGameSlot@@H@Z" )
 BFME_TABLE_SLOT( ownerSlot8, BfmeAptScreenSecondary, "?bfmeMapChanged@BfmeAptScreenLanLobby@@QAE_NPBVAsciiString@@@Z" )
 BFME_TABLE_SLOT( ownerSlot9, BfmeAptScreenSecondary, "?wrap@Rva005169E0@@QAEEH@Z" )
 BFME_TABLE_SLOT( ownerSlot10, BfmeAptScreenSecondary, "?copyLanNameRva005171A0@BfmeAptScreenLanLobby@@QAEXAAVUnicodeString@@@Z" )
 BFME_TABLE_SLOT( ownerSlot11, BfmeAptScreenSecondary, "?Rva005169A0Ret4@@YGXPAX@Z" )
 BFME_TABLE_SLOT( ownerSlot12, BfmeAptScreenSecondary, "?bfmeGoECI@@YA_NXZ" )
 BFME_TABLE_SLOT( ownerSlot13, BfmeAptScreenSecondary, "?wrap@Rva005169B0@@QAEXHH@Z" )
 BFME_TABLE_SLOT( ownerSlot14, BfmeAptScreenSecondary, "?rva00517220@BfmeAptScreenLanLobby@@QAEX_N@Z" )
 BFME_TABLE_SLOT( ownerSlot15, BfmeAptScreenSecondary, "?bfmeGoLE@@YAXXZ" )

private:
 SkirmishScreenState m_state;
 LANPreferences m_prefs;
 UnicodeString m_name;
 int m_3A8,m_3AC,m_3B0,m_3B4,m_3B8,m_3BC;
 LanLobbyTail m_tail;
};
union LanMethodBits { FunctorMethod member; unsigned int words[2]; };
extern void j_00017094();
extern void j_0000a588();
extern void j_0000ccca();
extern void j_000344b4();
extern void j_0003c547();
extern void j_00031818();
extern void j_00043734();
extern void j_0002cf84();
extern void j_0001acee();
extern BfmeAptScreenLanLobby *g_rva012F4998LanLobby;
typedef char LanSize[(sizeof(BfmeAptScreenLanLobby)==0x3DC)?1:-1];
BfmeAptScreenLanLobby::BfmeAptScreenLanLobby(void *context)
 :_bfme_AptGameWindow(context),m_state((Gen00529110Owner *)(BfmeAptScreenSecondary *)this,0),
 m_3A8(0),m_3AC(0),m_3B0(0),m_3B4(0),m_3B8(0),m_3BC(0)
{
 m_tail.m_value=0;
 m_tail.m_flag0=false; m_tail.m_flag1=false; m_tail.m_flag2=false; m_tail.m_flag3=false;
 m_tail.m_kind=2; m_tail.m_flag4=false;
 if(reinterpret_cast<void * &>(g_rva012F4998LanLobby)==0)
 {
  reinterpret_cast<void * &>(g_rva012F4998LanLobby)=this;
  LanRegistry *registry=(LanRegistry *)((char *)this+0x218);
  {
   LanMethodBits callback;callback.words[0]=(unsigned int)j_00017094;callback.words[1]=0;
   AsciiString name("AptLanLobby::OnInitialized");
   (registry->*LanRegistry::registrar())(name,Rva00518B10FunctorHolder(FunctorBinding(callback.member,(FunctorTarget *)this)));
  }
  {
   LanMethodBits callback;callback.words[0]=(unsigned int)j_0000a588;callback.words[1]=0;
   AsciiString name("AptLanLobby::Cancel");
   (registry->*LanRegistry::registrar())(name,Rva00518B10FunctorHolder(FunctorBinding(callback.member,(FunctorTarget *)this)));
  }
  {
   LanMethodBits callback;callback.words[0]=(unsigned int)j_0000ccca;callback.words[1]=0;
   AsciiString name("AptLanLobby::Exit");
   (registry->*LanRegistry::registrar())(name,Rva00518B10FunctorHolder(FunctorBinding(callback.member,(FunctorTarget *)this)));
  }
  {
   LanMethodBits callback;callback.words[0]=(unsigned int)j_000344b4;callback.words[1]=0;
   AsciiString name("AptLanLobby::StartGame");
   (registry->*LanRegistry::registrar())(name,Rva00518B10FunctorHolder(FunctorBinding(callback.member,(FunctorTarget *)this)));
  }
  {
   LanMethodBits callback;callback.words[0]=(unsigned int)j_0003c547;callback.words[1]=0;
   AsciiString name("AptLanLobby::CreateGame");
   (registry->*LanRegistry::registrar())(name,Rva00518B10FunctorHolder(FunctorBinding(callback.member,(FunctorTarget *)this)));
  }
  {
   LanMethodBits callback;callback.words[0]=(unsigned int)j_00031818;callback.words[1]=0;
   AsciiString name("AptLanLobby::JoinGameButtonPressed");
   (registry->*LanRegistry::registrar())(name,Rva00518B10FunctorHolder(FunctorBinding(callback.member,(FunctorTarget *)this)));
  }
  {
   LanMethodBits callback;callback.words[0]=(unsigned int)j_00043734;callback.words[1]=0;
   AsciiString name("AptLanLobby::Chat::OnBttnEnterText");
   (registry->*LanRegistry::registrar())(name,Rva00518B10FunctorHolder(FunctorBinding(callback.member,(FunctorTarget *)this)));
  }
  {
   LanMethodBits callback;callback.words[0]=(unsigned int)j_0002cf84;callback.words[1]=0;
   AsciiString name("AptLanLobby::Options");
   (registry->*LanRegistry::registrar())(name,Rva00518B10FunctorHolder(FunctorBinding(callback.member,(FunctorTarget *)this)));
  }
  {
   LanMethodBits callback;callback.words[0]=(unsigned int)j_0001acee;callback.words[1]=0;
   AsciiString name("AptLanLobby::InitGadgets");
   ((LanInitRegistrar)__identifier("?_bfme_setAptScreenRef@@YAXABVAsciiString@@VRva0050F840FunctorHolder@@@Z"))(name,Rva00518B80FunctorHolder(FunctorBinding(callback.member,(FunctorTarget *)this)));
  }
  ((void(__fastcall *)(BfmeAptScreenLanLobby *))__identifier("?restorePreferencesRva005195B0@BfmeAptScreenLanLobby@@QAEXXZ"))(this);
  {
   AsciiString name("APT:OnlineOrNetwork");
   g_rva012F19E8WindowManager->bfme_setAptText(name,TheGameText->fetch("APT:Network"));
  }
 }
}

BfmeAptScreenLanLobby *g_rva012F4998LanLobby;
