// ??0ScriptList@@QAE@ABV0@@Z
// Retail 0x0035E3B0: 123-byte ScriptList copy constructor. Identity comes from
// the vtable it installs: 0x010E8CA8 is ??_7ScriptList@@6B@ (dir32_addresses.csv),
// and the Snapshot base installs ??_7Snapshot@@6B@ at 0x01073744, whose cleanup
// (EH state 0) is the matched ??1Snapshot@@UAE@XZ at 0x0005C520. The matched caller
// Rva0019F890FillHelper.cpp constructs a 0x4C ScriptList through ILT 0x00020D92
// (target FUN_0075e3b0); the copy-ctor shape follows the Q4NewOwnerFactories
// family, landed at 0x005EC600 as ??0Rva005EC600@@QAE@ABV0@@Z.
// cl: /DNDEBUG /MD /EHsc

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??3Rva008A9120HeaderedDelete@@SAXPAXI@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@ScriptList@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva0035BC10Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@ScriptList@@MAEXPAVXfer@@@Z")() throw(...);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Snapshot
{
public:
	__forceinline Snapshot() { _ReadWriteBarrier(); }
	virtual ~Snapshot();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class Rva003525E0Pair
{
public:
	Rva003525E0Pair(const Rva003525E0Pair &other);
	__forceinline ~Rva003525E0Pair() { union { void (*raw)(); void (Rva003525E0Pair::*call)(); } u; u.raw = __identifier("??3Rva008A9120HeaderedDelete@@SAXPAXI@Z"); (this->*u.call)(); }

private:
	void *m_a;
	void *m_b;
};

static Rva003525E0Pair &rva0035E3B0Link(const void *other)
{
	return *(Rva003525E0Pair *)(other ? (const char *)other + 4 : 0);
}

class Rva0035E030BodyView {};
extern "C" void __identifier( "??1Gen_0035B8A0@@QAE@XZ" )() throw( ... );

class Rva0035E030
{
public:
	Rva0035E030(const Rva0035E030 &other);
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~Rva0035E030()
	{
		union { void ( *symbol )(); void ( Rva0035E030BodyView::*member )(); } call;
		call.symbol = &__identifier( "??1Gen_0035B8A0@@QAE@XZ" );
		( ( ( Rva0035E030BodyView * )( void * )this )->*call.member )();
	}
private:
	unsigned char m_data[0x20];
};

extern "C" void __identifier("??0Rva00359530StringRecordTable@@QAE@ABV0@@Z")() throw(...);
class NestedAt2C
{
public:
	__forceinline NestedAt2C(const NestedAt2C &other)
	{
		union { void (*symbol)(); void (NestedAt2C::*member)(const NestedAt2C &); } call;
		call.symbol = &__identifier("??0Rva00359530StringRecordTable@@QAE@ABV0@@Z");
		(this->*call.member)(other);
	}
private:
	unsigned char m_data[0x20];
};

class ScriptList : public Snapshot, public Rva003525E0Pair
{
public:
	ScriptList(const ScriptList &other);
protected:
	virtual ~ScriptList();
public:

private:
	Rva0035E030 m_at0C;
	NestedAt2C m_at2C;
public:
	BFME_TABLE_SLOT( tableSlot01, Snapshot, "?loadPostProcess@ScriptList@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Snapshot, "?name@Rva0035BC10Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Snapshot, "?xfer@ScriptList@@MAEXPAVXfer@@@Z" )
};

static Rva0035E030 &hostAt0C(const void *other)
{
	return *(Rva0035E030 *)((const char *)other + 0xC);
}

static NestedAt2C &hostAt2C(const void *other)
{
	return *(NestedAt2C *)((const char *)other + 0x2C);
}

ScriptList::ScriptList(const ScriptList &other)
	: Rva003525E0Pair(rva0035E3B0Link(&other)),
	  m_at0C(hostAt0C(&other)),
	  m_at2C(hostAt2C(&other))
{
}
