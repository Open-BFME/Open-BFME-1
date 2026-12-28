// cl: /DNDEBUG /MD /EHsc
//
// Address-derived reconstruction of retail RVA 0x002BCEE0 (124 bytes).
// The body constructs the native three-element delayed-Lua event list,
// copies the witnessed Object ID at +0x74 into the first event, and dispatches event
// 8 through the already matched BfmeOwnerBR wrapper.  No caller or emitter
// proves a semantic owner for this body, so the owner name remains opaque.

#include "../Object/object.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva000EDC20NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeTakeIP@BfmeThingIP@@QAEXPAVBfmeItemIP@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_000edc30@@QAEIXZ")() throw(...);

class BfmeDelayedLuaEvent
{
public:
	BfmeDelayedLuaEvent(void);             // ILT 0x0003A1C5
	~BfmeDelayedLuaEvent(void);            // ILT 0x00041362

	char m_pad0[0x0c];
	unsigned int m_value;
	char m_pad1[0x04];
	unsigned int m_count;
};

// Base vtable 01073744 is the Snapshot base vtable (dir32 records it as
// ??_7BfmeSnapshotBase@@6B@, mirroring Team_notifyTeamOfObjectDeath.cpp).
class BfmeSnapshotBase
{
public:
	virtual ~BfmeSnapshotBase(void) {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class __declspec(novtable) DelayedLuaEventList : public BfmeSnapshotBase
{
public:
	DelayedLuaEventList(void);             // ILT 0x00019CF9
	__forceinline ~DelayedLuaEventList(void) {}

	BfmeDelayedLuaEvent m_events[3];
	BFME_TABLE_SLOT( tableSlot01, BfmeSnapshotBase, "?Rva000EDC20NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeSnapshotBase, "?m@Gen_000edc30@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeSnapshotBase, "?bfmeTakeIP@BfmeThingIP@@QAEXPAVBfmeItemIP@@@Z" )
};

class BfmeOwnerBR
{
public:
	void bfmeGo939B(int, Object *, DelayedLuaEventList *);
};

// VA 0x012F060C is TheLuaScriptEngine (data_rows.csv, defined in
// Team_updateState.cpp); BfmeOwnerBR is the address-derived view whose
// matched bfmeGo939B this body calls.
class LuaScriptEngine;
extern LuaScriptEngine *TheLuaScriptEngine;

class Rva002BCEE0
{
public:
	void dispatch(void);

private:
	char m_pad[0x08];
	Object *m_object;
};

// ?dispatch@Rva002BCEE0@@QAEXXZ
void Rva002BCEE0::dispatch(void)
{
	DelayedLuaEventList events;
	Object *object = m_object;
	events.m_events[0].m_value = object->m_id;
	events.m_events[0].m_count = 3;
	((BfmeOwnerBR *)TheLuaScriptEngine)->bfmeGo939B(8, object, &events);
}
