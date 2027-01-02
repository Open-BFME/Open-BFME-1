// cl: /Igame/Libraries/Source/WWVegas/WWLib
// 25 forty-six-byte __thiscall constructors with one shape:
//
//     push ecx / push esi / push ecx / mov esi,ecx / mov [esp+8],esp /
//     mov ecx,esp / push <offset literal> /
//     call ??0?$StringBase@D@@AAE@PBD@Z / mov eax,[esp+0x10] / push eax /
//     mov ecx,esi / call <base constructor> / mov [esi],<offset vftable> /
//     mov eax,esi / pop esi / pop ecx / ret 4
//
// WHAT THE BODY IS.  A four-byte temporary is built on the stack from a string
// literal by `StringBase<char>`'s private constructor -- the one already landed
// at 0x00888BC0 in game/Libraries/Source/WWVegas/WWLib/string_base.cpp -- and
// then the object's single dword argument and that temporary are handed to a
// base constructor, after which the derived vftable is written and `this`
// returned.  The vftable store landing AFTER the call is what makes the callee
// a base constructor rather than an ordinary member: a base constructor writes
// the same slot and the derived class's write has to come second.  Nothing
// destroys the temporary, which is MSVC 7.1 destroying by-value class
// parameters in the callee.
//
// WHAT THE LITERAL IS.  Every one of the 24 literals is a state class name --
// AIDockApproachState, AIHarvestApproachSiteState, SupplyTruckIdleState and so
// on -- and the base constructor takes (machine, name).  That is Zero Hour's
// `State( StateMachine *machine, AsciiString name )` and the idiom its
// subclasses use verbatim:
//
//     AIBusyState( StateMachine *machine ) : State( machine, "AIBusyState" ) {}
//
// so each of these bodies is a state subclass naming ITSELF to its base.
//
// THE NAMES HERE ARE STILL ADDRESS-DERIVED, AND DELIBERATELY.  The literal is
// what the constructor passes, not provably what the class is called: Zero
// Hour's own AIMoveAwayFromRepulsorsState passes "AIMoveAwayFromRepulsors",
// short of its class name, so the two are not the same fact.  The image carries
// no RTTI to settle it either -- it is built /GR-, and the dword ahead of each
// of these vftables is not a complete-object locator.  The literals are in the
// source where they belong and the build re-reads each against the retail bytes
// at the address it references, so promoting these rows is a mechanical repoint
// once the class names are recovered from somewhere that actually witnesses
// them.
//
// 2 distinct base constructors, 25 bodies.  Each base is reached through an
// incremental-link thunk and is pinned in `targets/game/reverse/symbols.csv` at that thunk's
// address, which is what the retail displacement encodes; the bodies they jump
// to are 0x000A19E0 and 0x0014F280.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address.

#include "../../../Libraries/Source/string/StringBase.h"

#include "ascii_string.h"

class Rva000A19E0StateBase
{
public:
	Rva000A19E0StateBase( void *machine, AsciiString name );

	virtual void stateBaseAnchor();
};

class AIInternalMoveToState
{
public:
	AIInternalMoveToState( void *machine, AsciiString name );
	virtual ~AIInternalMoveToState();
};

#define BFME_STATE_SELF_NAMING_CTOR( NAME, BASE, TEXT )                       \
	class NAME : public BASE                                                  \
	{                                                                         \
	public:                                                                   \
		NAME( void *machine );                                                \
	};                                                                        \
	NAME::NAME( void *machine ) : BASE( machine, AsciiString( TEXT ) ) {}

BFME_STATE_SELF_NAMING_CTOR( Rva0014F380State, AIInternalMoveToState, "AIDockApproachState" )
BFME_STATE_SELF_NAMING_CTOR( Rva0014F590State, AIInternalMoveToState, "AIDockMoveToDockState" )
BFME_STATE_SELF_NAMING_CTOR( Rva0014F690State, AIInternalMoveToState, "AIDockMoveToExitState" )
BFME_STATE_SELF_NAMING_CTOR( Rva0015CE80State, Rva000A19E0StateBase, "AIGuardIdleState" )
BFME_STATE_SELF_NAMING_CTOR( Rva0015FD00State, AIInternalMoveToState, "AIHarvestApproachSiteState" )
BFME_STATE_SELF_NAMING_CTOR( Rva00170F30State, Rva000A19E0StateBase, "AIStartAttackObjState" )
BFME_STATE_SELF_NAMING_CTOR( Rva00171250State, Rva000A19E0StateBase, "AIWaitUntilFinishedFiringState" )
BFME_STATE_SELF_NAMING_CTOR( Rva001714E0State, Rva000A19E0StateBase, "AIHordeEnterState" )
BFME_STATE_SELF_NAMING_CTOR( Rva00171540State, Rva000A19E0StateBase, "AIHordeExitState" )
BFME_STATE_SELF_NAMING_CTOR( Rva00171930State, Rva000A19E0StateBase, "AICowerState" )
BFME_STATE_SELF_NAMING_CTOR( Rva001719A0State, Rva000A19E0StateBase, "AIQuarrelState" )
BFME_STATE_SELF_NAMING_CTOR( Rva0018ACA0State, Rva000A19E0StateBase, "AITNGuardIdleState" )
BFME_STATE_SELF_NAMING_CTOR( Rva00180050State, AIInternalMoveToState, "AICombineState" )
BFME_STATE_SELF_NAMING_CTOR( Rva002B77F0State, Rva000A19E0StateBase, "DozerPrimaryGoingHomeState" )
// 0x002C6100: identified by the matched SupplyTruckStateMachine constructor
// (0x002C6430), which builds this state inline with the same literal, base and
// vftable 0x010C9308; Zero Hour signature. identity_evidence/002c6100-supplytruck-wants-to-pickup-state.md
class StateMachine;

// Recovered state classes: each constructor stores the vftable whose ??_G is
// the class's matched scalar-deleting destructor, ilt_oracle CONFIRMS the
// name, and the literal is Zero Hour's (AIDockAdvancePositionState passes
// "AIDockApproachState" there too).
// identity_evidence/0014f510-aidock-movetoentry-ctor.md, aidock-state-ctors.md
#define BFME_DOCK_STATE_CTOR( NAME, SLOT, TEXT ) \
	class NAME : public AIInternalMoveToState \
	{ \
	public: \
		NAME( StateMachine *machine ); \
		virtual ~NAME(); \
		virtual void SLOT##01(); \
		virtual void SLOT##02(); \
		virtual void SLOT##03(); \
		virtual void SLOT##04(); \
		virtual void SLOT##05(); \
		virtual void SLOT##06(); \
		virtual void SLOT##07(); \
		virtual void SLOT##08(); \
		virtual void SLOT##09(); \
		virtual void SLOT##10(); \
		virtual void SLOT##11(); \
		virtual void SLOT##12(); \
		virtual void SLOT##13(); \
		virtual void SLOT##14(); \
		virtual void SLOT##15(); \
		virtual void SLOT##16(); \
		virtual void SLOT##17(); \
	}; \
	NAME::NAME( StateMachine *machine ) : AIInternalMoveToState( machine, AsciiString( TEXT ) ) {}

BFME_DOCK_STATE_CTOR( AIDockAdvancePositionState, aIDockAdvancePositionStateSlot, "AIDockApproachState" )
BFME_DOCK_STATE_CTOR( AIDockMoveToEntryState, aIDockMoveToEntryStateSlot, "AIDockMoveToEntryState" )
BFME_DOCK_STATE_CTOR( AIDockMoveToRallyState, aIDockMoveToRallyStateSlot, "AIDockMoveToRallyState" )
class SupplyTruckWantsToPickUpOrDeliverBoxesState : public Rva000A19E0StateBase
{
public:
	SupplyTruckWantsToPickUpOrDeliverBoxesState( StateMachine *machine );
};
SupplyTruckWantsToPickUpOrDeliverBoxesState::SupplyTruckWantsToPickUpOrDeliverBoxesState( StateMachine *machine )
	: Rva000A19E0StateBase( machine, AsciiString( "SupplyTruckWantsToPickUpOrDeliverBoxesState" ) ) {}
BFME_STATE_SELF_NAMING_CTOR( Rva002C6170State, Rva000A19E0StateBase, "RegroupingState" )
BFME_STATE_SELF_NAMING_CTOR( Rva002C61F0State, Rva000A19E0StateBase, "DockingState" )
BFME_STATE_SELF_NAMING_CTOR( Rva002C6260State, Rva000A19E0StateBase, "HarvestingState" )
BFME_STATE_SELF_NAMING_CTOR( Rva002C62D0State, Rva000A19E0StateBase, "SupplyTruckBusyState" )
BFME_STATE_SELF_NAMING_CTOR( Rva002C63A0State, Rva000A19E0StateBase, "SupplyTruckIdleState" )
// 0x002C9180 / 0x002C91F0 are already claimed as ActAsDozerState /
// ActAsSupplyTruckState in WorkerAIUpdateStateConstructors.cpp (StateMachine*
// thiscall).  These TU-local shims take void* so their mangled names stay off
// those pins; they exist so the same 46 bytes ICF with the claimed bodies.
BFME_STATE_SELF_NAMING_CTOR( ActAsDozerNamedState, Rva000A19E0StateBase, "ActAsDozerState" )
BFME_STATE_SELF_NAMING_CTOR( ActAsSupplyTruckNamedState, Rva000A19E0StateBase, "ActAsSupplyTruckState" )
