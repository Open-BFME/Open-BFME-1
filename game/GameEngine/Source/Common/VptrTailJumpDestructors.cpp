// Eleven-byte __thiscall members with one shape:
//
//     mov dword ptr [ecx],<offset vftable> / jmp <rel32>
//
// WHAT THE BODY IS.  A destructor of a derived class with an empty body: MSVC
// 7.1 re-seats the vptr to the class being destroyed and then tail-jumps into
// the base destructor, which is a jump rather than a call precisely because
// nothing follows it.  It cannot be a constructor -- MSVC returns `this` in eax
// from every constructor and none is set up here -- and the absence of any
// `this` adjustment before the jump proves the base sub-object sits at +0x00,
// which in turn means the vptr belongs to the base and the destructor being
// jumped to is virtual.
//
// WHERE THE JUMP GOES.  The displacement is decoded from the retail bytes, so
// each base is an ADDRESS first and a name second.  4 of the 29 distinct
// targets are already a named virtual destructor in the ledger, and those bases
// are declared here under that name so the relocation resolves through the
// ledger with no pin.  The other 25 are addresses nothing has named: each gets
// an address-derived base declared here and a `targets/game/reverse/symbols.csv` pin at the
// address the displacement decodes to.  A pin is a candidate, not a proof --
// but these are not guesses: the address IS the jump target, read off the
// instruction, and the name attached to it asserts nothing beyond "the virtual
// destructor this body jumps into".
//
// Several derived classes share a base, which is what a base class is for; the
// bases are declared once each below.
//
// IDENTITY IS NOT RECOVERED for the derived classes.  Every name is derived
// from an address.

class Rva00009E35TailBase
{
public:
	virtual ~Rva00009E35TailBase();
};

class Rva0001AA9BTailBase
{
public:
	virtual ~Rva0001AA9BTailBase();
};

class Rva00020BA3TailBase
{
public:
	virtual ~Rva00020BA3TailBase();
};

class Rva00020D9CTailBase
{
public:
	virtual ~Rva00020D9CTailBase();
};

class Rva00021FC1TailBase
{
public:
	virtual ~Rva00021FC1TailBase();
};

class WindowManager
{
public:
	virtual ~WindowManager();
};

class Rva00028763TailBase
{
public:
	virtual ~Rva00028763TailBase();
};

class Rva00028ECATailBase
{
public:
	virtual ~Rva00028ECATailBase();
};

class Rva0002B8C8TailBase
{
public:
	virtual ~Rva0002B8C8TailBase();
};

// 0x00031D5E is retail's ILT to the matched StateMachine destructor
// (??1StateMachine@@MAE@XZ at 0x000A1130); the base is retail's real
// StateMachine, whose destructor is protected.
class StateMachine
{
protected:
	virtual ~StateMachine();
};

class Rva00035D46TailBase
{
public:
	virtual ~Rva00035D46TailBase();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UserPreferences.h
class UserPreferences
{
public:
	virtual ~UserPreferences();
};

class Rva0004584ATailBase
{
public:
	virtual ~Rva0004584ATailBase();
};

class ThingFactory
{
public:
	virtual ~ThingFactory();
};

class Rva0004B227TailBase
{
public:
	virtual ~Rva0004B227TailBase();
};

// STLport 4.5.3 locale::facet's destructor (src/locale_impl.cpp: an empty body).
// Retail 0x00832090 re-seats the vptr to 0x0112E940, the facet vftable retail
// RTTI names, and returns; the messages destructors at 0x00848A30/0x00848B20
// and the facet destructors in stlport_locale_facet_destructors.cpp reach it as
// 1facet@locale@_STL@@MAE@XZ (decorated, leading ?? dropped).
class Rva009EB810TailBaseBodyView {};
extern "C" void __identifier( "?bfmeResetUB@BfmeThingUB@@QAEXXZ" )() throw( ... );

namespace _STL
{
class locale
{
public:
	class facet
	{
	protected:
		virtual ~facet();
	};
};
}

class Rva008B2DF0TailBase
{
public:
	virtual ~Rva008B2DF0TailBase();
};

class Rva008D5F70TailBase
{
public:
	virtual ~Rva008D5F70TailBase();
};

class Rva0092B6A0TailBase
{
public:
	virtual ~Rva0092B6A0TailBase();
};

class Rva00943E70TailBase
{
public:
	virtual ~Rva00943E70TailBase();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/dx8renderer.h
class DX8FVFCategoryContainer
{
public:
	virtual ~DX8FVFCategoryContainer();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/LocalFile.h
class LocalFile
{
public:
	virtual ~LocalFile();
};

class __declspec( novtable ) Rva009EB810TailBase
{
public:
	virtual __declspec( noinline ) ~Rva009EB810TailBase()
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( Rva009EB810TailBaseBodyView::*member )(); } call;
		call.symbol = &__identifier( "?bfmeResetUB@BfmeThingUB@@QAEXXZ" );
		( ( ( Rva009EB810TailBaseBodyView * )( void * )this )->*call.member )();
	}
};

#define BFME_VPTR_TAIL_JUMP_DTOR( NAME, BASE )                                \
	class NAME : public BASE                                                  \
	{                                                                         \
	public:                                                                   \
		virtual ~NAME();                                                      \
	};                                                                        \
	NAME::~NAME()                                                             \
	{                                                                         \
	}

BFME_VPTR_TAIL_JUMP_DTOR( Rva0006B140TailDtor, SubsystemInterface )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0006B690TailDtor, SubsystemInterface )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00086320TailDtor, UserPreferences )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0009C1E0TailDtor, UserPreferences )
BFME_VPTR_TAIL_JUMP_DTOR( Rva000AAFC0TailDtor, UserPreferences )
BFME_VPTR_TAIL_JUMP_DTOR( Rva000AAFD0TailDtor, UserPreferences )
BFME_VPTR_TAIL_JUMP_DTOR( Rva000C4040TailDtor, SubsystemInterface )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00105350TailDtor, SubsystemInterface )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00121D10TailDtor, Rva0002B8C8TailBase )
// 0x0015B9D0 is AIGuardMachine's destructor: it installs vftable 0x01095FE0, the
// one the matched AIGuardMachine ctor (0x0015D1D0) installs, and is reached via
// ILT 0x00035D46 from the matched ??_GAIGuardMachine (0x0015C030).
class AIGuardMachine : public StateMachine
{
public:
	virtual ~AIGuardMachine();
	virtual void aIGuardMachineSlot01();
	virtual void aIGuardMachineSlot02();
	virtual void aIGuardMachineSlot03();
	virtual void aIGuardMachineSlot04();
	virtual void aIGuardMachineSlot05();
	virtual void aIGuardMachineSlot06();
	virtual void aIGuardMachineSlot07();
	virtual void aIGuardMachineSlot08();
	virtual void aIGuardMachineSlot09();
	virtual void aIGuardMachineSlot10();
	virtual void aIGuardMachineSlot11();
	virtual void aIGuardMachineSlot12();
	virtual void aIGuardMachineSlot13();
	virtual void aIGuardMachineSlot14();
	virtual void aIGuardMachineSlot15();
};

AIGuardMachine::~AIGuardMachine()
{
}
BFME_VPTR_TAIL_JUMP_DTOR( Rva0015E730TailDtor, StateMachine )
// 0x0015F730 is AIHarvestMachine's protected destructor: it installs vftable
// 0x01096650, the one the matched AIHarvestMachine ctor (0x0015FE90) installs,
// and is reached via ILT 0x000289FC from the matched ??_GAIHarvestMachine (0x0015FA60).
class AIHarvestMachine : public StateMachine
{
protected:
	virtual ~AIHarvestMachine();
public:
	// AIHarvestMachine.cpp defines the fifteen slots after the deleting destructor.
	virtual void stateMachineSlot01();
	virtual void stateMachineSlot02();
	virtual void stateMachineSlot03();
	virtual void stateMachineSlot04();
	virtual void stateMachineSlot05();
	virtual void stateMachineSlot06();
	virtual void stateMachineSlot07();
	virtual void stateMachineSlot08();
	virtual void stateMachineSlot09();
	virtual void stateMachineSlot10();
	virtual void stateMachineSlot11();
	virtual void stateMachineSlot12();
	virtual void stateMachineSlot13();
	virtual void stateMachineSlot14();
	virtual void stateMachineSlot15();
};
AIHarvestMachine::~AIHarvestMachine()
{
}
BFME_VPTR_TAIL_JUMP_DTOR( Rva0016AB00TailDtor, StateMachine )
// 0x0016AB50 is AttackMeleeStateMachine's protected destructor: it installs
// vftable 0x010971D0, the one its constructor (0x00180EE0) installs, and is
// reached via ILT 0x0000F349 from the matched ??_GAttackMeleeStateMachine
// (0x0016E5A0).
class AttackMeleeStateMachine : public StateMachine
{
protected:
	virtual ~AttackMeleeStateMachine();
};
AttackMeleeStateMachine::~AttackMeleeStateMachine()
{
}
// 0x0016ABA0 is AttackHordeStateMachine's protected destructor (ilt_oracle: MAE):
// it installs vtable 0x01097238, the one the matched constructor (0x001812B0)
// installs, and slot 2 of that table returns the class name.
class AttackHordeStateMachine : public StateMachine
{
protected:
	virtual ~AttackHordeStateMachine();
};
AttackHordeStateMachine::~AttackHordeStateMachine()
{
}
// 0x0016ABF0 is AttackFireWhileMovingMachine's protected destructor: it installs
// vftable 0x010972A0, the one its constructor (0x00181670) installs, and is
// reached via ILT 0x0002F8AB from the matched ??_GAttackFireWhileMovingMachine
// (0x0016E600).
class AttackFireWhileMovingMachine : public StateMachine
{
protected:
	virtual ~AttackFireWhileMovingMachine();
};
AttackFireWhileMovingMachine::~AttackFireWhileMovingMachine()
{
}
// 0x0016AC40 is AttackContesterStateMachine's protected destructor: it installs
// vftable 0x01097310, the one its constructor (0x00171B40) installs, whose name
// getter 0x0016AC50 returns "AttackContesterStateMachine"; the matched
// ??_GAttackContesterStateMachine (0x0016E630) reaches it via ILT 0x0001BD65.
class AttackContesterStateMachine : public StateMachine
{
protected:
	virtual ~AttackContesterStateMachine();
};
AttackContesterStateMachine::~AttackContesterStateMachine()
{
}
BFME_VPTR_TAIL_JUMP_DTOR( Rva0016AC60TailDtor, StateMachine )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0016ACE0TailDtor, StateMachine )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0016B230TailDtor, StateMachine )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0016B5A0TailDtor, StateMachine )
// 0x0016CB60: ILT 0x00006BDB, called by the matched scalar-deleting
// destructor ??_GAIAttackThenIdleStateMachine (0x0016F310).
class AIAttackThenIdleStateMachine : public StateMachine
{
protected:
	virtual ~AIAttackThenIdleStateMachine();
};
AIAttackThenIdleStateMachine::~AIAttackThenIdleStateMachine()
{
}
// 0x00189B00 is AITNGuardMachine's public destructor (ilt_oracle: UAE exact): it installs vftable
// 0x0109B4B0, the one the matched AITNGuardMachine ctor (0x0018AFB0) installs,
// and is reached via ILT 0x0003D4C9 from the matched ??_GAITNGuardMachine (0x00189E10).
class AITNGuardMachine : public StateMachine
{
public:
	virtual ~AITNGuardMachine();
	virtual void aITNGuardMachineSlot01();
	virtual void aITNGuardMachineSlot02();
	virtual void aITNGuardMachineSlot03();
	virtual void aITNGuardMachineSlot04();
	virtual void aITNGuardMachineSlot05();
	virtual void aITNGuardMachineSlot06();
	virtual void aITNGuardMachineSlot07();
	virtual void aITNGuardMachineSlot08();
	virtual void aITNGuardMachineSlot09();
	virtual void aITNGuardMachineSlot10();
	virtual void aITNGuardMachineSlot11();
	virtual void aITNGuardMachineSlot12();
	virtual void aITNGuardMachineSlot13();
	virtual void aITNGuardMachineSlot14();
	virtual void aITNGuardMachineSlot15();
};
AITNGuardMachine::~AITNGuardMachine()
{
}
// 0x0018C2D0 is TurretStateMachine's public destructor (ilt_oracle: UAE): it
// installs vtable 0x0109B828, the one the matched constructor (0x0018DB60) installs.
BFME_VPTR_TAIL_JUMP_DTOR( TurretStateMachine, StateMachine )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0024F3F0TailDtor, Rva0004B227TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva002B6420TailDtor, StateMachine )
BFME_VPTR_TAIL_JUMP_DTOR( Rva002BBAC0TailDtor, StateMachine )
BFME_VPTR_TAIL_JUMP_DTOR( Rva002BBCF0TailDtor, Rva00035D46TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva002C0360TailDtor, Rva00020D9CTailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva002C59E0TailDtor, StateMachine )
BFME_VPTR_TAIL_JUMP_DTOR( Rva002ED430TailDtor, SubsystemInterface )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00321FE0TailDtor, SubsystemInterface )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0033C070TailDtor, Rva00020BA3TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( VictoryConditionsInterface, SubsystemInterface )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0048CCD0TailDtor, SubsystemInterface )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0052CC80TailDtor, Rva00021FC1TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0059D1E0TailDtor, Rva0001AA9BTailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0059FB40TailDtor, Rva0001AA9BTailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00602EC0TailDtor, Rva0002B8C8TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00602F10TailDtor, Rva0002B8C8TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00603120TailDtor, Rva0002B8C8TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00604550TailDtor, Rva0002B8C8TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0063FC80TailDtor, SubsystemInterface )
BFME_VPTR_TAIL_JUMP_DTOR( Rva006C0590TailDtor, ThingFactory )
BFME_VPTR_TAIL_JUMP_DTOR( W3DFunctionLexicon, Rva00028763TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva006E1730TailDtor, Rva00009E35TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00711B20TailDtor, Rva00943E70TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00750230TailDtor, Rva0002B8C8TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva007502D0TailDtor, Rva0002B8C8TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00751700TailDtor, Rva0004584ATailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00759350TailDtor, Rva0002B8C8TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0077F250TailDtor, Rva0002B8C8TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0078ABD0TailDtor, WindowManager )
BFME_VPTR_TAIL_JUMP_DTOR( Rva008B3980TailDtor, Rva008B2DF0TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva008D5FD0TailDtor, Rva008D5F70TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva008D5FF0TailDtor, Rva008D5F70TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva0092BAC0TailDtor, Rva0092B6A0TailBase )
BFME_VPTR_TAIL_JUMP_DTOR( Rva009471E0TailDtor, DX8FVFCategoryContainer )
BFME_VPTR_TAIL_JUMP_DTOR( Rva00972950TailDtor, Rva009EB810TailBase )

// 0x0014E640 re-seats AIDockMachine's vftable (the vtable its matched
// constructor 0x0014F7C0 installs) and is reached from the matched
// scalar deleting destructor 0x0014F120 through ILT 0x0000B7C6
// (identity_evidence/0014e640-aidockmachine-dtor.md).
class AIDockMachine : public StateMachine
{
protected:
	virtual ~AIDockMachine();
public:
	virtual void aIDockMachineSlot01();
	virtual void aIDockMachineSlot02();
	virtual void aIDockMachineSlot03();
	virtual void aIDockMachineSlot04();
	virtual void aIDockMachineSlot05();
	virtual void aIDockMachineSlot06();
	virtual void aIDockMachineSlot07();
	virtual void aIDockMachineSlot08();
	virtual void aIDockMachineSlot09();
	virtual void aIDockMachineSlot10();
	virtual void aIDockMachineSlot11();
	virtual void aIDockMachineSlot12();
	virtual void aIDockMachineSlot13();
	virtual void aIDockMachineSlot14();
	virtual void aIDockMachineSlot15();
};

AIDockMachine::~AIDockMachine()
{
}

// 0x009EE5F0 re-seats vftable 0x011457BC (recorded as ??_7Rva009EEA70CleanupDeleting@@6B@
// in dir32_addresses.csv) and tail-jumps to 0x009EDD30 (?Remove_All@?$SList@VTagBlockIndex@@@@UAEXXZ).
// Because a lone vftable store in a destructor can belong to ~V or any trivially-destructible
// descendant, the class keeps an address-derived name with novtable.
extern "C" void *__identifier("??_7Rva009EEA70CleanupDeleting@@6B@")[];
extern "C" void __cdecl __identifier("?Remove_All@?$SList@VTagBlockIndex@@@@UAEXXZ")();

class Rva009EE5F0CleanupTarget
{
public:
	void run();
};

class __declspec(novtable) Rva009EE5F0TailDtor
{
public:
	virtual ~Rva009EE5F0TailDtor();
};

Rva009EE5F0TailDtor::~Rva009EE5F0TailDtor()
{
	*(volatile void **)this = (void *)__identifier("??_7Rva009EEA70CleanupDeleting@@6B@");
	union
	{
		void (__cdecl *symbol)();
		void (Rva009EE5F0CleanupTarget::*member)();
	} cleanup;
	cleanup.symbol = &__identifier("?Remove_All@?$SList@VTagBlockIndex@@@@UAEXXZ");
	(((Rva009EE5F0CleanupTarget *)this)->*cleanup.member)();
}
