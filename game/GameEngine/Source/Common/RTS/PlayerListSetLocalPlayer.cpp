// cl: /DNDEBUG /MD /EHs-c-
// readable body of ?init@PlayerList@@: game/GameEngine/Source/Common/RTS/PlayerList.cpp
// readable body of ?setLocalPlayer@PlayerList@@: game/GameEngine/Source/Common/RTS/PlayerList.cpp
// Open-BFME5: PlayerList::setLocalPlayer, retail 0x000DF3C0, 97 bytes,
// converted out of game/gen_asm/d_000d6fb0.asm. zh_sweep packet 000df3c0
// carries the earlier investigation; this finishes it.
//
// Zero Hour's body covers the first 45 bytes exactly and stops there. BFME
// appends 52 bytes that notify two subsystems, each with a function pointer,
// and the second notification is a tail call with the incoming argument slot
// overwritten. Both are outside the `player != m_local` guard -- retail's
// `je 0x000DF3ED` jumps past the swap and lands on the first of them -- so they
// run on every call, not only when the local player actually changes.
//
// What the two globals are:
//
//   0x012ED5BC  TheShroudManager. The engine-init block at 0x0038A2AC stores
//               the freshly constructed object here and then sets its name from
//               the literal "TheShroudManager" at 0x010EB3E0, the same
//               constructor-tag evidence that named TheRadar. Its neighbours
//               agree: 0x012ED5C4 takes "TheCollisionManager" twenty bytes
//               later in the same block.
//
//   0x012ED5C0  TheTaintManager. Startup passes this cell and its EA name to
//               the registration helper at 0x00074D50, which stores through it.
//
// The two methods are forwarders of the same shape, `mov ecx,[ecx+0x0C]; jmp`,
// which is why they are named for their addresses rather than guessed at: the
// body behind 0x008F7380 stores its two arguments at +0x64 and +0x6C of the
// object hanging off +0x0C, and nothing here says what those fields mean.
//
// The two function pointers are the ledger's own d_001072A0 and d_001072F0,
// 58-byte siblings 0x50 apart that each notify TheDisplay through vtable slot
// 0x10C/0x118 and TheRadar through 0x24/0x2C. Their addresses are relocation
// sites, so the byte gate does not depend on which one is which -- but the
// shapes match the two calls, and taking their address is what retail does.

#include "../../../Include/Common/ScalarTypes.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	void *m_name;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	~Snapshot() {}
	virtual void crc() = 0;
	virtual void xfer() = 0;
	virtual void loadPostProcess() = 0;
};

class PlayerTemplate;



// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Player.h
class Player
{
public:
	void becomingLocalPlayer( bool becoming );
	void init( const PlayerTemplate *pt );

	unsigned char m_unreconstructed_00[0x24];
	Int m_playerIndex;									///< +0x24, handed to the shroud manager
};

// The ledger's names for the two callbacks; see the header comment. The first
// is real C++ in SubsystemRefreshCallbacks.cpp and takes its three arguments;
// the second remains a byte dump under the no-argument name.
void d_001072a0( Int a1, Int a2, Int a3 );
extern "C" void __identifier("?d_001072f0@@YAXHHE@Z")() throw(...);
static __forceinline void d_001072f0()
{
    typedef void (__cdecl *Function)();
    reinterpret_cast<Function>(&__identifier("?d_001072f0@@YAXHHE@Z"))();
}

typedef void (*SubsystemRefreshProc3)( Int, Int, Int );
typedef void (*SubsystemRefreshProc)( void );

class ShroudManager
{
public:
	__declspec(noinline) void m_008F7380( Int tag, SubsystemRefreshProc3 refresh );
};

// The ledger's defining name for the 8-byte forwarder at 0x00880E10 is
// `?m@Gen_00880e10@@QAEXXZ` -- a zero-parameter member, which matches the
// forwarder itself: it only reloads ecx from [ecx+0x0C] and tail-jumps, and
// the argument is already sitting in the caller's outgoing slot when it gets
// there. Retail's call site proves the argument: 0x000DF3C0 stores
// d_001072f0 at [esp+4] and then tail-jumps here, and the target 0x008811B0
// reads that slot into [ecx+0x2C] and returns with `ret 4`.
//
// So the declaration keeps the ledger's zero-parameter signature and the call
// site below reinterprets the member pointer, which is what puts the one
// stored argument back into the outgoing slot and still references the
// defining symbol exactly. Declaring the parameter instead would mangle to
// `?m@Gen_00880e10@@QAEXP6AXXZ@Z`, which nothing in the ledger defines.
// (A default argument does not help: MSVC encodes the parameter type in the
// mangled name whether or not it has a default.)
class Gen_00880e10
{
public:
	void m( void );
};

// The retail forwarder method names remain address-derived. The
// ShroudManager owner is anchored by its constructor tag; 0x012ED5C0 remains
// unnamed. Their declarations preserve the incoming argument widths so the
// compiler emits the target's `ret 4`/`ret 8`.
//
// 0x008F7380 tail-jumps to 0x008F8C30, whose body is
// ?set@Rva008F8C30@@QAEXHH@Z (Rva008F8C30Set.cpp, 17 bytes): a thiscall that
// reads both arguments from the stack, stores them at +0x64 and +0x6C and
// returns `ret 8`.  The caller here pushes the callback's address as a plain
// four-byte value, so the second parameter is a plain `int`, matching that
// mangling.  The class mirrors the one Rva008F8C30Set.cpp declares; only the
// method is called here.
class Rva008F8C30
{
	char m_lead[0x64];
	int m_64;
	char m_mid[4];
	int m_6c;

public:
	void set( int a, int b );
};

extern ShroudManager *TheShroudManager;
class TaintManager;
extern TaintManager *TheTaintManager;


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/PlayerList.h
class PlayerList : public SubsystemInterface, public Snapshot
{
public:
	virtual void init( void );
	void setLocalPlayer( Player *player );
	Player *getNthPlayer( Int i );
	Player *getNeutralPlayer( void ) { return m_players[0]; }

private:
	Player *m_local;										///< +0x0C
	int m_playerCount;										///< +0x10
	Player *m_players[32];									///< +0x14
};

// ?m_008F7380@ShroudManager@@QAEXHP6AXHHH@Z@Z
// Select-any: PlayerListNewGame.cpp keeps an equal copy of this and of setLocalPlayer.
inline __declspec(noinline) void ShroudManager::m_008F7380( Int tag, SubsystemRefreshProc3 refresh )
{
	((Rva008F8C30 *)*(void **)((char *)this + 12))->set( tag, (int)(void *)refresh );
}

//-----------------------------------------------------------------------------
// ?setLocalPlayer@PlayerList@@QAEXPAVPlayer@@@Z
inline void PlayerList::setLocalPlayer( Player *player )
{
	if (player == 0)
		player = getNeutralPlayer();

	if (player != m_local)
	{
		if (m_local)
			m_local->becomingLocalPlayer(false);
		m_local = player;
		player->becomingLocalPlayer(true);
	}

	if (TheShroudManager)
		TheShroudManager->m_008F7380(player->m_playerIndex, d_001072a0);

	// Retail's tail call to the 0x00880E10 forwarder, with the one argument
	// it consumes stored at [esp+4] on the way in; see the class comment.
	if ((*reinterpret_cast<Gen_00880e10 **>(&TheTaintManager)))
		( ((*reinterpret_cast<Gen_00880e10 **>(&TheTaintManager))->*( (void (Gen_00880e10::*)( SubsystemRefreshProc ) ) &Gen_00880e10::m )) )( d_001072f0 );
}

//-----------------------------------------------------------------------------
// ?init@PlayerList@@UAEXXZ
//
// 128 bytes at 0x000DFA80, and its tail is setLocalPlayer inlined -- the same
// two subsystem notifications, reached the same way. That is what says the two
// bodies belong together: the standalone copy above is still emitted, and this
// one carries an inlined duplicate of it.
void PlayerList::init()
{
	m_playerCount = 1;
	m_players[0]->init(0);

	for (int i = 1; i < 32; i++)
		m_players[i]->init(0);

	// call setLocalPlayer so that becomingLocalPlayer() gets called appropriately
	setLocalPlayer(m_players[0]);

}

//-----------------------------------------------------------------------------
// ?forcePlayerListSetLocalPlayer@@YAXPAVPlayerList@@PAVPlayer@@@Z absent-from-retail
// Emits the select-any setLocalPlayer in this file.
void forcePlayerListSetLocalPlayer( PlayerList *list, Player *player )
{
	void (PlayerList::*volatile address)( Player * ) = &PlayerList::setLocalPlayer;
	(list->*address)( player );
}

// getNthPlayer (retail 0x000DF240) is matched from PlayerList.cpp.
