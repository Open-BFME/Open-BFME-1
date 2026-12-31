// Twenty-two tiny bodies that read ONE dword (or byte) out of an object or out
// of a global, test it, and -- only when it is non-zero -- leave through a tail
// `jmp`:
//
//     mov <reg>,<slot> / test <reg>,<reg> / jz .out / jmp <REL32> / .out: ret
//
// WHAT THE BYTES SHOW.  The `jz` always lands exactly on the trailing `ret`, so
// nothing follows the guarded call: the whole body is one `if`.  Control leaves
// through a `jmp`, so the callee's `ret` returns to OUR caller and its stack pop
// is this function's -- a bare `ret` at the callee makes both sides take no
// stack arguments.  Arity is therefore invisible across the jump and is not
// asserted here.
//
// THE REGISTER SPLITS THE FAMILY IN TWO, and that is the whole finding: the
// mnemonic sequence mov/test/jz/jmp/ret put all twenty-two together, but they
// are not one shape.
//
//   * `mov ecx,...` -- the loaded dword BECOMES the receiver.  It is a stored
//     pointer and the callee is a __thiscall member of what it points at.
//   * `mov eax,...` / `mov al,...` -- the loaded value is only TESTED.  eax is
//     dead across the jump, so the callee receives it nowhere: it is a plain
//     flag guarding a call to a free function.  A byte-sized load (`mov al`)
//     proves the flag is one byte wide; a dword load proves it is not.
//
// A third spelling appears once, at 0x005376D0: `test dword ptr [ecx+8],eax`
// tests TWO members against each other, which is an `&` of two fields, not a
// null check.
//
// The receiver/flag is held either in the object (`mov ecx,[ecx+K]`) or in a
// global (`mov ecx,ds:[G]`).  A global spelling touches no `this` at all, so
// those rows are free functions here; nothing in the bytes says otherwise.
//
// IDENTITY IS NOT RECOVERED, except where the ledger already names the body the
// REL32 reaches -- ShroudManager::Data::makeDirty, ControlBarScheme::update,
// BFMEConnectionManager::sendLoadCompleteCommand, TextureClass::Release_Ref and
// five `d_`-named free bodies are the real symbols at those addresses and need
// no pin.  Every other name here is derived from an address: `RvaXXXXXXXX` for a
// row, `GenXXXXXXXX` for a callee's class, `GloXXXXXXXX` for a global's type.
// The callee pins are address-derived and additive.
//
// TWO ROWS SHARE ONE GLOBAL.  0x00514D60 and 0x00514D80 both read the pointer at
// 0x012F4988 and jump to DIFFERENT callees, so that address gets ONE type with
// TWO members rather than two types at one address.

// ---------------------------------------------------------------- shape (a)
// member-held pointer, __thiscall callee

#define BFME_GUARDED_CALLEE( ADDR )                                       \
	class Gen##ADDR                                                       \
	{                                                                     \
	public:                                                               \
		void handle();                                                    \
	};

#define BFME_GUARDED_MEMBER_CALL( NAME, CALLEE, OFFSET )                  \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		void go();                                                        \
		char m_lead[ OFFSET ];                                            \
		CALLEE *m_receiver;                                               \
	};                                                                    \
	void NAME::go()                                                       \
	{                                                                     \
		if( m_receiver )                                                  \
			m_receiver->handle();                                         \
	}

#define BFME_GUARDED_MEMBER_CALL_HEAD( NAME, CALLEE )                     \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		void go();                                                        \
		CALLEE *m_receiver;                                               \
	};                                                                    \
	void NAME::go()                                                       \
	{                                                                     \
		if( m_receiver )                                                  \
			m_receiver->handle();                                         \
	}

#define BFME_GUARDED_MEMBER_DTOR_HEAD( NAME, CALLEE )                    \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		~NAME();                                                           \
		CALLEE *m_receiver;                                                \
	};                                                                    \
	NAME::~NAME()                                                         \
	{                                                                     \
		if( m_receiver )                                                   \
			m_receiver->handle();                                            \
	}

// Callees the ledger already names.
class ShroudManager
{
public:
	class Data;
};

class ShroudManager::Data
{
 public: void makeDirty(); 
};
class ControlBarScheme { public: void update(); };
class BFMEConnectionManager { public: void sendLoadCompleteCommand(); };
class TextureClass { public: void Release_Ref(); };

BFME_GUARDED_CALLEE( 003C7570 )
BFME_GUARDED_CALLEE( 0060CF20 )
// The +0x28C object is the named LivingWorldEyeTower parsed at 0x0060CD80.
class LivingWorldEyeTower { public: void handle(); };
BFME_GUARDED_CALLEE( 00663230 )
BFME_GUARDED_CALLEE( 006BA220 )
BFME_GUARDED_CALLEE( 006DEB70 )

class Rva001BF380 { public: void go(); char m_lead[ 0x3b0 ]; ShroudManager::Data *m_receiver; };
void Rva001BF380::go() { if( m_receiver ) m_receiver->makeDirty(); }

class Rva004AD970 { public: void go(); ControlBarScheme *m_receiver; };
void Rva004AD970::go() { if( m_receiver ) m_receiver->update(); }

class Rva00681A80 { public: void go(); char m_lead[ 8 ]; BFMEConnectionManager *m_receiver; };
void Rva00681A80::go() { if( m_receiver ) m_receiver->sendLoadCompleteCommand(); }

class Rva007D2360 { public: ~Rva007D2360(); char m_lead[ 8 ]; TextureClass *m_receiver; };
Rva007D2360::~Rva007D2360() { if( m_receiver ) m_receiver->Release_Ref(); }

class Rva007D3580 { public: ~Rva007D3580(); char m_lead[ 8 ]; TextureClass *m_receiver; };
Rva007D3580::~Rva007D3580() { if( m_receiver ) m_receiver->Release_Ref(); }

BFME_GUARDED_MEMBER_CALL( Rva003BCA20, Gen003C7570, 0x28 )
BFME_GUARDED_MEMBER_CALL( Rva0060D5E0, Gen0060CF20, 0x28c )
BFME_GUARDED_MEMBER_CALL( Rva0060D620, LivingWorldEyeTower, 0x28c )
BFME_GUARDED_MEMBER_CALL( Rva006819B0, Gen00663230, 8 )
BFME_GUARDED_MEMBER_DTOR_HEAD( Rva00690FF0Handle, Gen006BA220 )
BFME_GUARDED_MEMBER_DTOR_HEAD( Rva006910F0Handle, Gen006BA220 )
BFME_GUARDED_MEMBER_CALL( Rva006C8BE0, Gen006DEB70, 0x30b4 )

// ---------------------------------------------------------------- shape (b)
// global-held pointer, __thiscall callee

#define BFME_GUARDED_GLOBAL_CALL( NAME, CALLEE, GLOBAL )                  \
	extern CALLEE *GLOBAL;                                                \
	void NAME()                                                           \
	{                                                                     \
		if( GLOBAL )                                                      \
			GLOBAL->handle();                                             \
	}

BFME_GUARDED_CALLEE( 0072F080 )
BFME_GUARDED_CALLEE( 00754850 )

// The pointer at 0x012F3330 is also read by 0x00382960 (see
// R1GuardedReleaseHelpers.cpp), which calls a DIFFERENT member of it, so this
// address gets one type with two members.
class Glo00EF3330
{
public:
	void h00489410();
	void h004893E0();
};
// Retail 0x012F3330: use the existing data owner; retain the local pointee view.
extern class GameWindowTransitionsHandler *TheTransitionHandler;
void Rva00382980() { if( reinterpret_cast<Glo00EF3330 *>(TheTransitionHandler) ) reinterpret_cast<Glo00EF3330 *>(TheTransitionHandler)->h00489410(); }

class BannerUI { public: void rva005847F0(); };
extern BannerUI *TheBannerUI;
void Rva0050D3B0() { if( TheBannerUI ) TheBannerUI->rva005847F0(); }
class TerrainTracksRenderObjClassSystem;
extern TerrainTracksRenderObjClassSystem *TheTerrainTracksRenderObjClassSystem;
void Rva00730FE0() { if (TheTerrainTracksRenderObjClassSystem) reinterpret_cast<Gen0072F080 *>(TheTerrainTracksRenderObjClassSystem)->handle(); }
class BfmeHelperYS;
extern BfmeHelperYS *g_bfmeCurrentYS;
void Rva00754A10() { if( g_bfmeCurrentYS ) ((Gen00754850 *)g_bfmeCurrentYS)->handle(); }

class Glo00EF4988
{
public:
	void h005143D0();
	void h00514560();
};
class Rva005127A0InGameChat;
extern Rva005127A0InGameChat *g_Rva005127A0InGameChat;
void Rva00514D60() { if( reinterpret_cast<Glo00EF4988 * &>(g_Rva005127A0InGameChat) ) reinterpret_cast<Glo00EF4988 * &>(g_Rva005127A0InGameChat)->h005143D0(); }
void Rva00514D80() { if( reinterpret_cast<Glo00EF4988 * &>(g_Rva005127A0InGameChat) ) reinterpret_cast<Glo00EF4988 * &>(g_Rva005127A0InGameChat)->h00514560(); }

// ---------------------------------------------------------------- shape (c/d)
// flag guard, free callee.  The five callees keep their ledger names.

void d_003f9140();
// 0x0076CB10 is Rva0076CB10Owner::run (Rva0076CB10RenderFlags.cpp), a
// __thiscall member on this same owner; the guard tail-jumps with this in ecx.
class Rva0076CB10Owner { public: void run(); };
// 0x00609710 is Rva00609710Owner::rva00609710 (U4Blend00609600.cpp, 5521ab7a48), a
// __thiscall member; the guard tail-jumps to it with this still in ecx.
class Rva00609710Owner { public: void rva00609710(); };
void registerAptLivingWorldUICallbacks();
void d_0083e8f0();

class Rva003D5780 { public: void go(); char m_lead[ 0x10 ]; int m_flag; };
void Rva003D5780::go() { if( m_flag ) d_003f9140(); }

class Rva0076EFE0 { public: void go(); char m_lead[ 0x34 ]; int m_flag; };
void Rva0076EFE0::go() { if( m_flag ) reinterpret_cast<Rva0076CB10Owner *>( this )->run(); }

class Rva00609850 { public: void go(); char m_lead[ 0x60 ]; bool m_flag; };
void Rva00609850::go() { if( m_flag ) reinterpret_cast<Rva00609710Owner *>( this )->rva00609710(); }

// 0x0046B3B0 (see R1ForwardToStoredObject.cpp) calls a __thiscall member
// through this same global, so it is typed as a pointer here rather than as a
// plain int flag; the test compiles identically either way and the pointer
// spelling is the one the other reader forces.
class Glo00EF19E8
{
public:
	void h0046B2B0( int value );
};
// Retail global 0x012F19E8; canonical definition in GameClient/GUI/WindowManager.cpp.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;
void Rva00584E20() { if( g_rva012F19E8WindowManager ) registerAptLivingWorldUICallbacks(); }

// ---------------------------------------------------------------- shape (f)
// two members ANDed together, free callee

class Rva005376D0
{
public:
	void go();
	char m_lead[ 8 ];
	int m_mask;
	char m_mid[ 8 ];
	int m_bits;
};
void Rva005376D0::go() { if( m_mask & m_bits ) d_0083e8f0(); }

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?d_003f9140@@YAXXZ=?classifyMap@Pathfinder@@IAEXXZ")

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?d_0083e8f0@@YAXXZ=?_M_throw_failure@ios_base@_STL@@IAEXXZ")
#pragma comment(linker, "/alternatename:?handle@Gen003C7570@@QAEXXZ=?bfmeGo923F@BfmeThing923F@@QAEXXZ")
#pragma comment(linker, "/alternatename:?handle@Gen0060CF20@@QAEXXZ=?bfmeFlush@Gen_0060CF20@@QAEXXZ")
#pragma comment(linker, "/alternatename:?handle@Gen00663230@@QAEXXZ=?initTransport@ConnectionManager@@QAEXXZ")
#pragma comment(linker, "/alternatename:?handle@Gen006BA220@@QAEXXZ=?release@Gen0002857E@@QAEXXZ")
#pragma comment(linker, "/alternatename:?handle@Gen006DEB70@@QAEXXZ=?rva006DEB70@Rva006DED60RoadBuffer@@QAEXXZ")
#pragma comment(linker, "/alternatename:?handle@Gen0072F080@@QAEXXZ=?setDetail@TerrainTracksRenderObjClassSystem@@QAEXXZ")
