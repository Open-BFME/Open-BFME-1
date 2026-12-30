#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva000EDC20NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeTakeIP@BfmeThingIP@@QAEXPAVBfmeItemIP@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_000edc30@@QAEIXZ")() throw(...);

extern "C" void __identifier("??0Rva000ED460@@QAE@XZ")() throw(...);
// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DelayedLuaEventList::DelayedLuaEventList, retail 0x000EDBB0, 84
// bytes. The body carried only a machine byte-dump row; targets/game/reverse/reloc_names.csv
// holds the name with identity=real.
//
// The constructor's whole job is the vtable store at +0 and one call to the EH
// vector constructor iterator at 0x009F6EE4. Its five arguments spell the
// member out: the array starts at +4, the elements are 0x18 bytes, there are
// three of them, and each has both a constructor and a destructor -- which is
// why this is the EH iterator rather than a plain loop.

class BfmeDelayedLuaEvent
{
public:
	__forceinline BfmeDelayedLuaEvent() { union { void (*raw)(); void (BfmeDelayedLuaEvent::*call)(); } u; u.raw = __identifier("??0Rva000ED460@@QAE@XZ"); (this->*u.call)(); }				// ILT 0x0003A1C5
	~BfmeDelayedLuaEvent(void);				// ILT 0x00041362

private:
	char m_bfmeBody[0x18];
};

// The frame is an unwind frame with one state, which means something already
// constructed has to be torn down if the array constructor throws. The vtable
// store is the only other thing the body does, so the something is a base
// that shares the vtable pointer, which is why the array starts at +4.
// The base is Snapshot itself, whose destructor is virtual: retail's cleanup
// jumps to 0x0005C520 with the object pointer unchanged.
class __declspec( novtable ) Snapshot
{
public:
	virtual ~Snapshot();
};

class DelayedLuaEventList : public Snapshot
{
public:
	DelayedLuaEventList(void);

	virtual ~DelayedLuaEventList(void);

private:
	BfmeDelayedLuaEvent m_bfmeEvents[3];			// +0x04
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, DelayedLuaEventList, "?Rva000EDC20NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, DelayedLuaEventList, "?m@Gen_000edc30@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, DelayedLuaEventList, "?bfmeTakeIP@BfmeThingIP@@QAEXPAVBfmeItemIP@@@Z" )
};

// ??0DelayedLuaEventList@@QAE@XZ
DelayedLuaEventList::DelayedLuaEventList(void)
{
}
