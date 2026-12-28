// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIMoveOntoWallState.
// Vtable 0x00C98540 slots name this class (?xfer@AIMoveOntoWallState@@MAEXPAVXfer@@@Z); its slot zero routes
// through ILT 0x0003125A to this 30-byte wrapper, whose complete destructor
// route ILT 0x00010C4E reaches cleanup body 0x00171DB0.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00171da0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@AIMoveOntoWallState@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIMoveOntoWallState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?clear@Rva0016AD40Owner@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoTNC@BfmeThingTNC@@QAEHXZ" )() throw( ... );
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

// Complete destructor 0x00171DB0: re-seats ??_7AIMoveOntoWallState@@6B@, shuts
// down and deletes the owned object at +0x24 through its vtable (slot 15, then
// the deleting destructor), then calls the base ~State through ILT 0x00016725.
class AIMoveOntoWallStateOwned
{
public:
	virtual ~AIMoveOntoWallStateOwned();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void shutdown();
};

// The base destructor 0x000A1B30 is ledgered as ??1State@@UAE@XZ (State::~State);
// reach it the way Q4OwnedPtrDtors.cpp does, without a base vptr store.
class State { public: virtual ~State(); };

class __declspec(novtable) OwnedPtrBase000A1B30
{
public:
	virtual ~OwnedPtrBase000A1B30() { reinterpret_cast<State *>(this)->State::~State(); }
};

class AIMoveOntoWallState : public OwnedPtrBase000A1B30
{
public:
	virtual ~AIMoveOntoWallState();

private:
	char m_gap[0x24 - 4];
	AIMoveOntoWallStateOwned *m_owned;

	friend void forceAIMoveOntoWallStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot01, AIMoveOntoWallState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot02, AIMoveOntoWallState, "?m@Gen_00171da0@@QAEIXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot03, AIMoveOntoWallState, "?xfer@AIMoveOntoWallState@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot04, AIMoveOntoWallState, "?onEnter@AIMoveOntoWallState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot05, AIMoveOntoWallState, "?clear@Rva0016AD40Owner@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot06, AIMoveOntoWallState, "?bfmeGoTNC@BfmeThingTNC@@QAEHXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot07, AIMoveOntoWallState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot08, AIMoveOntoWallState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot09, AIMoveOntoWallState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot10, AIMoveOntoWallState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot11, AIMoveOntoWallState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot12, AIMoveOntoWallState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot13, AIMoveOntoWallState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot14, AIMoveOntoWallState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot15, AIMoveOntoWallState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveOntoWallStateSlot16, AIMoveOntoWallState, "?rva000A1AE0@State@@UAEXXZ" )
};

AIMoveOntoWallState::~AIMoveOntoWallState()
{
	if (m_owned)
	{
		m_owned->shutdown();
		delete m_owned;
		m_owned = 0;
	}
}

void forceAIMoveOntoWallStateDeletingDestructor()
{
	AIMoveOntoWallState value;
}
