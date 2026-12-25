// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Native BFME constructor/layout view. The full SupplyTruckAIUpdate.cpp uses
// Zero Hour State and StateMachine headers with different layouts/signatures.
// Identity and ABI evidence: targets/game/reverse/identity_evidence/002C6430-supply-truck-constructor.md
// The condition tables encode each predicate's ILT thunk, not its body, so
// retail's DIR32 operand for one reads e.g. 0x00425C7A while the function sits at
// 0x006C5C10. targets/game/reverse/symbols.csv therefore pins the predicate at
// the thunk; ilt_oracle confirms each pinned name against that thunk's slot.
// Names, so that `repair_queue.py pass-test` can find this unit (three other
// units declare the class): ?ownerIdle@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z,
// ?isForcedIntoWantingState@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z and
// ?ownerAvailableForSupplying@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z.
// One sibling is not pinnable and stays baselined: the ILT window of slot 22336
// is too wide for p_false < 1e-3 on
// ?isForcedIntoBusyState@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z.
// These virtual declarations select the existing retail vtables; they do not
// claim the complete virtual interfaces. State is 0x24 and StateMachine 0x44.
#include "ascii_string.h"
class Object;
class StateMachine;
class State {
public:
    State(StateMachine *, AsciiString);
    virtual ~State();
private:
    char m_04[0x20]; // Retail State constructor initializes through +0x20.
};
typedef bool (*StateTransFuncPtr)(State *, void *);
struct StateConditionInfo {
    StateTransFuncPtr test;
    unsigned int toStateID;
    void *userData;
    StateConditionInfo(StateTransFuncPtr t, unsigned int id, void *ud) : test(t), toStateID(id), userData(ud) {}
};
class StateMachine {
public:
    StateMachine(Object *, AsciiString, bool = false);
protected:
    // retail's StateMachine destructor is protected: ??1StateMachine@@MAE@XZ
    virtual ~StateMachine();

    void defineState(unsigned int, State *, unsigned int, unsigned int, const StateConditionInfo *);
    char m_04[0x40];
};
class SupplyTruckStateMachine : public StateMachine {
public:
    SupplyTruckStateMachine(Object *);
    virtual ~SupplyTruckStateMachine();
    static bool ownerIdle(State *, void *);
    static bool ownerDocking(State *, void *);
    // BFME-only condition: owner AI state equals 0x2f. Semantic name unproved.
    // Retail takes it through ILT slot 0x32DD, so the table below names the
    // thunk ?j_000032dd (reaching ?bfmeGoBVD at 0x002C5BE0) instead.
    static bool condition002C5BE0(State *, void *);
    static bool isForcedIntoBusyState(State *, void *);
    static bool isForcedIntoWantingState(State *, void *);
    static bool ownerAvailableForSupplying(State *, void *);
};
extern void j_000032dd();
// Retail's thunk 0x0040C5E0 reaches the matched predicate at 0x002C5CA0. ZH's
// table has ownerNotDockingOrIdle here, but ilt_oracle CONTRADICTS that name at
// this slot, so the entry uses the ledger's own name for the body.
struct BfmeState956;
char bfmeReadyB956(BfmeState956 *, void *);
// 0x010C94C8 and 0x010C9538 are the vftables the dir32 record owns as
// ??_7Rva002C62D0State@@6B@ and ??_7Rva002C63A0State@@6B@. Same shape as
// RegroupingState/DockingState above: novtable suppresses the private vftable
// and the inline ctor stores the recorded one, so every body keeps its bytes.
// retired debt: ??_7SupplyTruckBusyState@@6B@ replaced with ??_7Rva002C62D0State@@6B@
// retired debt: ??_7SupplyTruckIdleState@@6B@ replaced with ??_7Rva002C63A0State@@6B@
extern "C" void *__identifier("??_7Rva002C62D0State@@6B@")[];
extern "C" void *__identifier("??_7Rva002C63A0State@@6B@")[];
class __declspec(novtable) SupplyTruckBusyState : public State {
public:
    SupplyTruckBusyState(StateMachine *m) : State(m, AsciiString("SupplyTruckBusyState")) { *(volatile void **)this = (void *)__identifier("??_7Rva002C62D0State@@6B@"); }
    virtual ~SupplyTruckBusyState();
};
class __declspec(novtable) SupplyTruckIdleState : public State {
public:
    SupplyTruckIdleState(StateMachine *m) : State(m, AsciiString("SupplyTruckIdleState")) { *(volatile void **)this = (void *)__identifier("??_7Rva002C63A0State@@6B@"); }
    virtual ~SupplyTruckIdleState();
};
class SupplyTruckWantsToPickUpOrDeliverBoxesState : public State {
public:
    SupplyTruckWantsToPickUpOrDeliverBoxesState(StateMachine *m) : State(m, AsciiString("SupplyTruckWantsToPickUpOrDeliverBoxesState")) {}
    virtual ~SupplyTruckWantsToPickUpOrDeliverBoxesState();
};
// 0x010C9390 is the vftable the dir32 record owns as
// ??_7Rva002C6170State@@6B@; this class's own vftable was the unrecorded name
// the dir32 gate debt at 0x010C9390 retires.  novtable suppresses it; the
// explicit store of the recorded vtable in the inline ctor is the vptr stamp.
// retired debt: ??_7RegroupingState@@6B@ replaced with ??_7Rva002C6170State@@6B@
extern "C" void *__identifier("??_7Rva002C6170State@@6B@")[];
class __declspec(novtable) RegroupingState : public State {
public:
    RegroupingState(StateMachine *m) : State(m, AsciiString("RegroupingState")) { *(volatile void **)this = (void *)__identifier("??_7Rva002C6170State@@6B@"); }
    virtual ~RegroupingState();
};
// 0x010C93F8 and 0x010C9460 are the vftables the dir32 record owns as
// ??_7Rva002C61F0State@@6B@ and ??_7Rva002C6260State@@6B@; the two private
// class names below were the unrecorded spelling of those debts. Same shape as
// RegroupingState above: novtable suppresses the private vftable, and the
// inline ctor stores the recorded one.
// retired debt: ??_7DockingState@@6B@ replaced with ??_7Rva002C61F0State@@6B@
// retired debt: ??_7HarvestingState@@6B@ replaced with ??_7Rva002C6260State@@6B@
extern "C" void *__identifier("??_7Rva002C61F0State@@6B@")[];
extern "C" void *__identifier("??_7Rva002C6260State@@6B@")[];
class __declspec(novtable) DockingState : public State {
public:
    DockingState(StateMachine *m) : State(m, AsciiString("DockingState")) { *(volatile void **)this = (void *)__identifier("??_7Rva002C61F0State@@6B@"); }
    virtual ~DockingState();
};
class __declspec(novtable) HarvestingState : public State {
public:
    HarvestingState(StateMachine *m) : State(m, AsciiString("HarvestingState")) { *(volatile void **)this = (void *)__identifier("??_7Rva002C6260State@@6B@"); }
    virtual ~HarvestingState();
};
SupplyTruckStateMachine::SupplyTruckStateMachine(Object *owner)
    : StateMachine(owner, AsciiString("SupplyTruckStateMachine"), false)
{
    static const StateConditionInfo busyConditions[] = {
        StateConditionInfo(ownerIdle, 0, 0),
        StateConditionInfo(ownerDocking, 4, 0),
        StateConditionInfo((StateTransFuncPtr)j_000032dd, 5, 0),
        StateConditionInfo(0, 0, 0)
    };
    static const StateConditionInfo idleConditions[] = {
        StateConditionInfo(isForcedIntoBusyState, 1, 0),
        StateConditionInfo(isForcedIntoWantingState, 2, 0),
        StateConditionInfo(ownerDocking, 4, 0),
        StateConditionInfo((StateTransFuncPtr)j_000032dd, 5, 0),
        StateConditionInfo((StateTransFuncPtr)bfmeReadyB956, 1, 0),
        StateConditionInfo(0, 0, 0)
    };
    static const StateConditionInfo wantingConditions[] = {
        StateConditionInfo(ownerDocking, 4, 0),
        StateConditionInfo((StateTransFuncPtr)j_000032dd, 5, 0),
        StateConditionInfo((StateTransFuncPtr)bfmeReadyB956, 1, 0),
        StateConditionInfo(0, 0, 0)
    };
    static const StateConditionInfo regroupingConditions[] = {
        StateConditionInfo(ownerIdle, 0, 0),
        StateConditionInfo(ownerDocking, 4, 0),
        StateConditionInfo((StateTransFuncPtr)j_000032dd, 5, 0),
        StateConditionInfo(0, 0, 0)
    };
    static const StateConditionInfo dockingConditions[] = {
        StateConditionInfo(isForcedIntoBusyState, 1, 0),
        StateConditionInfo(ownerAvailableForSupplying, 2, 0),
        StateConditionInfo((StateTransFuncPtr)bfmeReadyB956, 1, 0),
        StateConditionInfo(0, 0, 0)
    };
    defineState(1, new SupplyTruckBusyState(this), 1, 1, busyConditions);
    defineState(0, new SupplyTruckIdleState(this), 1, 1, idleConditions);
    defineState(2, new SupplyTruckWantsToPickUpOrDeliverBoxesState(this), 1, 3, wantingConditions);
    defineState(3, new RegroupingState(this), 2, 1, regroupingConditions);
    defineState(4, new DockingState(this), 1, 1, dockingConditions);
    defineState(5, new HarvestingState(this), 1, 1, dockingConditions);
}
