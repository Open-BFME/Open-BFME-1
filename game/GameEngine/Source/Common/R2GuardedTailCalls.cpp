// Seventeen guarded bodies whose surviving path leaves through a REL32 -- the
// half of the mnemonic-only families anchored at 0x000C9580 and 0x0007C530
// that the byte comparison cannot settle on its own, because four of every
// body's bytes are the branch displacement.  Every callee here is pinned by
// ADDRESS in targets/game/reverse/symbols.csv under an address-derived name; twelve of the
// thirteen distinct targets are five-byte ILT entries, which is what the REL32
// actually encodes and therefore what is pinned.
//
// (A) EIGHT GUARDED TAIL CALLS ON A HELD POINTER (family 0x000C9580):
//
//     mov ecx,[ecx+<OFF>] / test ecx,ecx / je zero / jmp <REL32>
//     zero: xor eax,eax / ret      (or xor al,al)
//
// ecx is REPLACED by a pointer read out of the object and control leaves
// through `jmp`, so the callee's `ret` is this function's: both sides are
// __thiscall with no stack arguments and THE CALLEE'S RESULT IS THIS
// FUNCTION'S RESULT.  The zero arm decides the width -- `xor al,al` for two of
// the eight, `xor eax,eax` for six -- and the callee is declared to match.
// One member (0x006E17A0) reads its receiver from a GLOBAL rather than from
// `this`; it is otherwise identical.
//
// TWO OF THE PINS ARE CORROBORATED BY THE LEDGER.  0x0002162A and 0x000374B1
// forward to ILT entries whose ultimate targets are already-matched
// __thiscall accessors returning a four-byte value and taking no arguments,
// which is exactly the shape asserted here.  The rest are unnamed.
//
// (B) FIVE GUARDED CALLS ON A SECOND GLOBAL (family 0x0007C530):
//
//     mov eax,[<GUARD>] / test eax,eax / je out
//     mov ecx,[0x012F19E8] / jmp <REL32> / out: ret
//
// THE TESTED VALUE IS NOT THE RECEIVER.  eax holds a global that is only
// tested; ecx is loaded from a DIFFERENT global and that is what the callee
// gets.  Five distinct guard globals, one receiver, one callee.  Nothing is
// returned: the guarded path falls to a bare `ret` with no value materialised.
//
// (C) TWO GUARDED FORWARDS TO A HELD RECEIVER (0x00730CF0, 0x00730D10):
//
//     mov eax,[ecx+0x18] / test eax,eax / je out / mov ecx,[ecx+0x10]
//     jmp <REL32> / out: ret
//
// Again the tested field and the receiver are DIFFERENT fields of the same
// object.  The two differ only in callee.
//
// (D) ONE CLEAR-THEN-CALL (0x00417240):
//
//     mov al,[ecx+0x3AC] / test al,al / je out
//     mov byte ptr [ecx+0x3AC],0 / jmp <REL32> / out: ret
//
// ecx is NEVER TOUCHED before the jump, so the callee's `this` is this object:
// the target is a non-virtual member of the same class, and the flag it tests
// is cleared first.
//
// (E) ONE GUARDED RELEASE THROUGH A GLOBAL (0x006FCE10):
//
//     push esi / mov esi,ecx / mov eax,[esi+0x148] / test eax,eax / je out
//     mov ecx,[0x01306EEC] / push eax / call <REL32>
//     mov [esi+0x148],0 / out: pop esi / ret
//
// A __thiscall call, not a tail jump: the receiver comes from a global and the
// owned pointer is the single stack argument.  The `je` lands PAST the store of
// 0, so the clear is inside the source's own `if`.
//
// IDENTITY IS NOT RECOVERED.  Every class, member and extern name here is
// derived from an address, and so is every pin.

// ---------------------------------------------------------------------------
// (A)

// Retail calls ILT 0x0003AC38 (body 0x007B77E0) here.
#pragma comment(linker, "/alternatename:?handle@Gen0003AC38@@QAEXPAX@Z=?j_0003ac38@@YAXXZ")
// Retail calls ILT 0x00049FDA (body 0x0039B020) here.
#pragma comment(linker, "/alternatename:?handle@Gen00049FDA@@QAE_NXZ=?j_00049fda@@YAXXZ")

class W3DShadowManager;
extern W3DShadowManager *TheW3DShadowManager;

#define R2_TAIL_CALLEE( ADDR, TYPE )                                      \
	class Gen##ADDR                                                       \
	{                                                                     \
	public:                                                               \
		TYPE handle();                                                    \
	};

#define R2_GUARDED_TAIL_CALL( NAME, OFF, CALLEE, TYPE )                   \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		char m_leading[ OFF ];                                            \
		CALLEE *m_receiver;                                               \
		TYPE call();                                                      \
	};                                                                    \
	TYPE NAME::call()                                                     \
	{                                                                     \
		if ( m_receiver )                                                 \
		{                                                                 \
			return m_receiver->handle();                                  \
		}                                                                 \
		return 0;                                                         \
	}

R2_TAIL_CALLEE( 00046AA6, int )
R2_TAIL_CALLEE( 00049FDA, bool )
R2_TAIL_CALLEE( 009794F0, int )

R2_GUARDED_TAIL_CALL( Rva001BE3D0, 0x1EC, Gen00046AA6, int )
R2_GUARDED_TAIL_CALL( Rva00970690, 0x14, Gen009794F0, int )
// Network_getFrameHeadroom.cpp owns the retail6819E0 body. The unused
// address-named call copy formerly emitted here has no ledger identity.
class ConnectionManager
{
public:
	unsigned int getPacketRouterSlot();
};

class Rva00681B40
{
public:
	char m_leading[0x08];
	ConnectionManager *m_receiver;
	int call();
};

int Rva00681B40::call()
{
	if (m_receiver)
		return (int)m_receiver->getPacketRouterSlot();
	return 0;
}

class AIPlayer
{
public:
	bool isSupplySourceAttacked();
};

class Rva000C9580
{
public:
	char m_leading[0x220];
	AIPlayer *m_receiver;
	bool call();
};

bool Rva000C9580::call()
{
	if (m_receiver)
		return m_receiver->isSupplySourceAttacked();
	return false;
}

// These two tail jumps go directly to the existing retail ledger bodies.
// Their declarations and layouts are the canonical providers' own views.
class MeshModelClass;
class Rva0092C4B0Box
{
public:
	int ramSize() const;
	char m_pad[0xC8];
	MeshModelClass *m_model;
};

struct Rva00980B60Definition
{
	char m_reserved[0x18];
	unsigned int m_count18;
	char m_reserved1c[0x3c];
	const char *m_name58;
	unsigned int encodedLength() const;
};

class Rva00970BE0
{
public:
	char m_leading[0x14];
	Rva0092C4B0Box *m_receiver;
	int call();
};

int Rva00970BE0::call()
{
	if (m_receiver)
		return m_receiver->ramSize();
	return 0;
}

class Rva00971B50
{
public:
	char m_leading[0x14];
	Rva00980B60Definition *m_receiver;
	int call();
};

int Rva00971B50::call()
{
	if (m_receiver)
		return (int)m_receiver->encodedLength();
	return 0;
}

// Retail 0x012F0FE0: use the existing data owner; retain the local pointee view.
extern struct RetailGlobalWeatherSystem *TheGlobalWeatherSystem;
// Retail 0x00049FDA is matched as ?j_00049fda@@YAXXZ (game/gen_small/thunks_035.cpp).
// Retail 0x0003AC38 is matched as ?j_0003ac38@@YAXXZ (game/gen_small/thunks_028.cpp).
extern "C" void __identifier("?j_00049fda@@YAXXZ")(void);
extern "C" void __identifier("?j_0003ac38@@YAXXZ")(void);

static __forceinline bool callGen00049FDA_LocalView(void *self)
{
	typedef bool (Gen00049FDA::*Fn)(void);
	union { void (*raw)(void); Fn fn; } u;
	u.raw = __identifier("?j_00049fda@@YAXXZ");
	return (reinterpret_cast<Gen00049FDA *>(self)->*u.fn)();
}

bool Rva006E17A0()
{
	if ( reinterpret_cast<Gen00049FDA *>(TheGlobalWeatherSystem) )
	{
		return callGen00049FDA_LocalView(TheGlobalWeatherSystem);
	}
	return false;
}

// ---------------------------------------------------------------------------
// (B)

// Native ledger body465B80: a niladic ECX byte setter.
class Rva00465B80
{
public:
	void apply();
};
// Retail global 0x012F19E8, canonical name and pointee type; Rva00465B80 is
// this TU's view of the pointee these forwarders call through.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

static inline Rva00465B80 *R2Ptr012F19E8()
{
	return (Rva00465B80 *)g_rva012F19E8WindowManager;
}

#define R2_GUARDED_GLOBAL_FORWARD( NAME, GUARD )                          \
	/* Guard declarations are typed at their call sites. */                                                   \
	void NAME()                                                           \
	{                                                                     \
		if ( GUARD )                                                      \
		{                                                                 \
			R2Ptr012F19E8()->apply();                                     \
		}                                                                 \
	}

extern void *g_obj12F495C;
R2_GUARDED_GLOBAL_FORWARD( Rva0050D910, g_obj12F495C )
class BfmeAptScreenLanLobby;
extern BfmeAptScreenLanLobby *g_rva012F4998LanLobby;
void Rva00516690()
{
	if (g_rva012F4998LanLobby)
		R2Ptr012F19E8()->apply();
}
class BfmeAptScreenOnlineShell;
extern BfmeAptScreenOnlineShell *g_obj12F4ACC;
R2_GUARDED_GLOBAL_FORWARD( Rva0055BD40, g_obj12F4ACC )
class BfmeAptScreenSaveLoad;
extern BfmeAptScreenSaveLoad *TheAptSaveLoad;
R2_GUARDED_GLOBAL_FORWARD( Rva0056A810, TheAptSaveLoad )
class BfmeAptScreenSkirmish;
extern BfmeAptScreenSkirmish *Rva012F4B54Skirmish;
R2_GUARDED_GLOBAL_FORWARD( Rva00579040, Rva012F4B54Skirmish )

// ---------------------------------------------------------------------------
// (C)

// Existing ledger receiver views; no objects are instantiated here.
class Rva006C8D70
{
public:
	void invoke();
};
class Rva006C8D60
{
public:
	void invoke();
};
class Rva00730CF0
{
public:
	char m_leading[0x10];
	Rva006C8D70 *m_receiver;
	char m_padding[4];
	void *m_guard;
	void run();
};
void Rva00730CF0::run()
{
	if (m_guard)
		m_receiver->invoke();
}
class Rva00730D10
{
public:
	char m_leading[0x10];
	Rva006C8D60 *m_receiver;
	char m_padding[4];
	void *m_guard;
	void run();
};
void Rva00730D10::run()
{
	if (m_guard)
		m_receiver->invoke();
}

// ---------------------------------------------------------------------------
// (D)

class R2RelationResult
{
public:
	#define R2_RELATION_SLOT(n) virtual void slot##n();
	R2_RELATION_SLOT(00) R2_RELATION_SLOT(01) R2_RELATION_SLOT(02) R2_RELATION_SLOT(03)
	R2_RELATION_SLOT(04) R2_RELATION_SLOT(05) R2_RELATION_SLOT(06) R2_RELATION_SLOT(07)
	R2_RELATION_SLOT(08) R2_RELATION_SLOT(09) R2_RELATION_SLOT(10) R2_RELATION_SLOT(11)
	R2_RELATION_SLOT(12) R2_RELATION_SLOT(13) R2_RELATION_SLOT(14) R2_RELATION_SLOT(15)
	R2_RELATION_SLOT(16) R2_RELATION_SLOT(17) R2_RELATION_SLOT(18) R2_RELATION_SLOT(19)
	R2_RELATION_SLOT(20) R2_RELATION_SLOT(21) R2_RELATION_SLOT(22) R2_RELATION_SLOT(23)
	R2_RELATION_SLOT(24) R2_RELATION_SLOT(25) R2_RELATION_SLOT(26) R2_RELATION_SLOT(27)
	R2_RELATION_SLOT(28) R2_RELATION_SLOT(29) R2_RELATION_SLOT(30) R2_RELATION_SLOT(31)
	R2_RELATION_SLOT(32) R2_RELATION_SLOT(33) R2_RELATION_SLOT(34) R2_RELATION_SLOT(35)
	R2_RELATION_SLOT(36) R2_RELATION_SLOT(37) R2_RELATION_SLOT(38) R2_RELATION_SLOT(39)
	R2_RELATION_SLOT(40) R2_RELATION_SLOT(41) R2_RELATION_SLOT(42) R2_RELATION_SLOT(43)
	R2_RELATION_SLOT(44) R2_RELATION_SLOT(45) R2_RELATION_SLOT(46) R2_RELATION_SLOT(47)
	R2_RELATION_SLOT(48) R2_RELATION_SLOT(49) R2_RELATION_SLOT(50) R2_RELATION_SLOT(51)
	#undef R2_RELATION_SLOT
};

class Object
{
public:
	bool isLocallyControlled() const;
	void *unidentified_001BFE20() const;
};

class Rva004141C0
{
public:
	void broadcast();
};

class R2GameClient
{
public:
	unsigned char m_padding[0xB4];
	unsigned int m_r2B4;
};

class GameClient;
extern GameClient *TheGameClient;
#define R2TheGameClient ((R2GameClient *)TheGameClient)

class Rva00417240
{
public:
	char m_leading[ 0xFC ];
	Object *m_object;
	char m_middle[ 0x3AC - 0x100 ];
	bool m_flag;
	void handle();
	void run();
};
void Rva00417240::handle()
{
	Object *object = m_object;
	if (object && object->isLocallyControlled())
	{
		R2TheGameClient->m_r2B4 = 0;
		R2RelationResult *relation = (R2RelationResult *)object->unidentified_001BFE20();
		if (relation)
			relation->slot51();
		else if (object->isLocallyControlled())
			reinterpret_cast<Rva004141C0 *>(this)->broadcast();
	}
}

void Rva00417240::run()
{
	if ( m_flag )
	{
		m_flag = false;
		handle();
	}
}

// ---------------------------------------------------------------------------
// (E)

class Gen0003AC38
{
};

static __forceinline void callGen0003AC38_LocalView(void *self, void *victim)
{
	typedef void (Gen0003AC38::*Fn)(void *);
	union { void (*raw)(void); Fn fn; } u;
	u.raw = __identifier("?j_0003ac38@@YAXXZ");
	(reinterpret_cast<Gen0003AC38 *>(self)->*u.fn)(victim);
}

class Rva006FCE10
{
public:
	char m_leading[ 0x148 ];
	void *m_owned;
	void release();
};
void Rva006FCE10::release()
{
	if ( m_owned )
	{
		callGen0003AC38_LocalView(TheW3DShadowManager, m_owned);
		m_owned = 0;
	}
}
