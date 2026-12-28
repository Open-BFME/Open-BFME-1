// cl: /DNDEBUG /MD /EHsc
//
// ActAsDozerState is defined in WorkerAIUpdate.cpp.  The focused declaration
// keeps its compiler-generated scalar deleting destructor available as a
// standalone byte-match candidate.

// The destructor is implicit: retail ~ActAsDozerState at 0x002C9BF0 (own ILT 0x0003C943) is a
// bare tail jump to State::~State (ILT 0x00016725) with no vptr reset,
// the shape VC7.1 gives an implicit virtual destructor; both ILTs are
// ilt_oracle CONFIRMED exact.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva002C91E0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002c91c0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Rva002C91D0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002c8260@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002C8280@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002C8270@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );

// novtable: this one-slot view must not emit a rival copy of State's vftable.
class __declspec(novtable) State
{
public:
	virtual ~State();
public:
	BFME_TABLE_BASE
	virtual void stateSlot01() = 0;
	virtual void stateSlot02() = 0;
	virtual void stateSlot03() = 0;
	virtual void stateSlot04() = 0;
	virtual void stateSlot05() = 0;
	virtual void stateSlot06() = 0;
	virtual void stateSlot07() = 0;
	virtual void stateSlot08() = 0;
	virtual void stateSlot09() = 0;
	virtual void stateSlot10() = 0;
	virtual void stateSlot11() = 0;
	virtual void stateSlot12() = 0;
	virtual void stateSlot13() = 0;
	virtual void stateSlot14() = 0;
	virtual void stateSlot15() = 0;
	virtual void stateSlot16() = 0;
};

class ActAsDozerState : public State
{
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?Rva002C91E0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?m@Gen_002c91c0@@QAEHXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?m@Rva002C91D0@@QAEXH@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?m@Gen_002c8260@@QAEHXZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?Rva002C8280@@YGXH@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?Rva002C8270@@YAHXZ" )
	BFME_TABLE_SLOT( stateSlot07, State, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot08, State, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot09, State, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot10, State, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot11, State, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot12, State, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot13, State, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot14, State, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot15, State, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot16, State, "?rva000A1AE0@State@@UAEXXZ" )
};

void Force_ActAsDozerState_Deleting_Destructor(ActAsDozerState *state)
{
	delete state;
}

// Constructing one emits the vtable and with it the scalar-deleting destructor.
void Force_ActAsDozerState_Vtable() { ActAsDozerState value; }
