#ifndef RVA89ACB0_HOLDER_H
#define RVA89ACB0_HOLDER_H

// VA 011360E8 contains 16 entries. VA 01136128 is installed separately.
#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeBump@Gen_00899DA0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeRelease99DD0@Rva00899DD0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?next@Rva00899D70@@QAEHXZ")() throw(...);
extern "C" void __identifier("?bfmeGo929D@BfmeThing929D@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00899D50True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("??_GRva00899E80HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1035B@BfmeB1035@@QAEXXZ")() throw(...);
extern "C" void __identifier("??1Rva00899560Value@@QAE@XZ")() throw(...);

extern "C" void *(*__identifier("?Rva008C5D70Alloc@@3P6APAXI@ZA"))(unsigned int bytes);
class BfmeItemDX;
void __cdecl bfmePush(BfmeItemDX *item);

class Rva00897590HeaderedDelete { public: static void operator delete(void *storage, unsigned int size); };

template <class Delete>
struct Rva0089ABC0HeaderedNew : public Delete
{
	static void *operator new(unsigned int bytes)
	{
		char *raw = (char *)__identifier("?Rva008C5D70Alloc@@3P6APAXI@ZA")(bytes + 8);
		char *block = raw + 8;
		bfmePush((BfmeItemDX *)block);
		return block;
	}
};

class Rva0089C860State
{
public:
	Rva0089C860State(int value);
	Rva0089C860State *initialize(int value);
	~Rva0089C860State();

	int m_value;
	int m_first;
	unsigned int m_left;
	unsigned int m_right;
};

// The state of a value as its links: the prototype and what it inherits from.
typedef Rva0089C860State AptValueLinks;

class AptTaggedValueBodyView {};
extern "C" void __identifier( "??1Rva00899560Value@@QAE@XZ" )() throw( ... );

class __declspec(novtable) AptTaggedValue
{
public:
	__forceinline AptTaggedValue()
	{
		unsigned int flags = m_flags;
		flags &= 0xb000801c;
		flags |= 0x0000801c;
		m_flags = flags;
	}
	virtual void addRef();
	virtual void release();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	// Retail unwind actions restore the base value table at 00891800.
	__forceinline ~AptTaggedValue()
	{
		union { void ( *symbol )(); void ( AptTaggedValueBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1Rva00899560Value@@QAE@XZ" );
		( ( ( AptTaggedValueBodyView * )( void * )this )->*call.member )();
	}
	virtual bool isTagged();
	virtual AptValueLinks *links();
	__forceinline void mark() { m_flags = (m_flags & 0xffffc07f) | 0x40; }

	unsigned int m_flags;
	BFME_TABLE_BASE
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
};

class BfmeHeld99CB0
{
public:
	virtual void addref();
};

class Rva89ACB0Holder :
	public AptTaggedValue,
	public Rva0089ABC0HeaderedNew<Rva00897590HeaderedDelete>
{
public:
	Rva89ACB0Holder(BfmeHeld99CB0 *held);

	Rva0089C860State m_state;
	BfmeHeld99CB0 *m_held;
	bool rva00899D60();
	void *rva00899D40();

	BFME_TABLE_SLOT( addRef, AptTaggedValue, "?bfmeBump@Gen_00899DA0@@QAEXXZ" )
	BFME_TABLE_SLOT( release, AptTaggedValue, "?bfmeRelease99DD0@Rva00899DD0@@QAEXXZ" )
	BFME_TABLE_SLOT( slot2, AptTaggedValue, "?invoke@Rva00891810Object@@QAEXXZ" )
	BFME_TABLE_SLOT( slot3, AptTaggedValue, "?next@Rva00899D70@@QAEHXZ" )
	BFME_TABLE_SLOT( slot4, AptTaggedValue, "?bfmeGo929D@BfmeThing929D@@QAEHH@Z" )
	virtual bool isTagged() { return rva00899D60(); }
	virtual AptValueLinks *links() { return static_cast<AptValueLinks *>(rva00899D40()); }
	BFME_TABLE_SLOT( tableSlot07, AptTaggedValue, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, AptTaggedValue, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, AptTaggedValue, "?value@Rva00899D50True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, AptTaggedValue, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, AptTaggedValue, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, AptTaggedValue, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, AptTaggedValue, "??_GRva00899E80HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, AptTaggedValue, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, AptTaggedValue, "?bfmeGo1035B@BfmeB1035@@QAEXXZ" )
};

#endif
