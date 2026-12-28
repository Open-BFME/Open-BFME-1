// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Sibling constructor is game/Libraries/Source/WWVegas/WWLib/Rva8CB6D0CallbackCtor.cpp
// (0x008CB6D0): Rva899F00Base(0x2A, 8), then callback->vtbl[0](), store at +0x20.
// This destructor reverses that extra member and inlines the 94-byte Q4 teardown
// already landed in game/GameEngine/Source/Common/Q4VptrPairDtors.cpp:
//   derived vptr 0x01137180
//   if ([this+0x20]) [this+0x20]->vtbl[1](); [this+0x20] = 0
//   middle vptr 0x01136058; notify(0,0); [this+0x18] = 0
//   subobject dtor at +8 (thunk 0x0089CC70); base vptr 0x01135D68
//
// Shape copied from the already-matched 134-byte
// Rva008B01E0HeaderedDeleting destructor: empty most-derived body, member
// destructor inlined at +0x20, __forceinline middle destructor that calls
// Q4Base00D35D68::notify. EH try-levels 0 then 2 then 1.

// Retail calls this member's destructor through the jmp thunk 0x0089CC70, whose
// pinned name is ??1Q4Sub00C9CC70@@QAE@XZ (as in Rva008B2DF0Destructor.cpp).
#define Q3EhMember0089C900 Q4Sub00C9CC70
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva00899500HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008CB760HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1015M@BfmeM1015@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?contains@Rva008994D0@@QAE_NPAI@Z")() throw(...);
extern "C" void __identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z")() throw(...);
extern "C" void __identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?getBit8@Rva008993E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?notify@Q4Base00D35D68@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?process@Rva00899460Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008994A0True@@QBE_NXZ")() throw(...);

#pragma comment(linker, "/alternatename:??1Q4Sub00C9CC70@@QAE@XZ=??1Q3EhMember0089C900@@QAE@XZ")
class Q3EhMember0089C900
{
public:
	~Q3EhMember0089C900();
};

class Q4Base00D35D68
{
public:
	void notify(int a, int b);
};

class Rva8CB6D0Root
{
public:
	virtual ~Rva8CB6D0Root() {}
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Rva8CB6D0Root, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva8CB6D0Root, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, Rva8CB6D0Root, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva8CB6D0Root, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, Rva8CB6D0Root, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva8CB6D0Root, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva8CB6D0Root, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva8CB6D0Root, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva8CB6D0Root, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva8CB6D0Root, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva8CB6D0Root, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva8CB6D0Root, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva8CB6D0Root, "?Rva008918C0Noop@@YAXXZ" )
};

class Rva8CB6D0Callback
{
public:
	virtual void invoke();
	virtual void release();
};

class Rva8CB6D0CallbackHolder
{
public:
	~Rva8CB6D0CallbackHolder()
	{
		if (m_callback)
			m_callback->release();
		m_callback = 0;
	}

private:
	Rva8CB6D0Callback *m_callback;
};

class Rva8CB6D0Middle : public Rva8CB6D0Root
{
public:
	__forceinline virtual ~Rva8CB6D0Middle()
	{
		((Q4Base00D35D68 *)this)->notify(0, 0);
		m_flag = 0;
	}

private:
	char m_gap0[8 - 4];
	Q3EhMember0089C900 m_sub;
	char m_gap1[0x18 - 9];
	int m_flag;
	char m_gap2[0x20 - 0x1C];
public:
	BFME_TABLE_SLOT( tableSlot03, Rva8CB6D0Root, "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva8CB6D0Root, "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva8CB6D0Root, "?value@Rva00899480True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva8CB6D0Root, "?field@Rva00899490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( tableSlot07, Rva8CB6D0Root, "?getBit8@Rva008993E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva8CB6D0Root, "?setBit8@Rva008993E0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva8CB6D0Root, "?value@Rva008994A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva8CB6D0Root, "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" )
	BFME_TABLE_SLOT( tableSlot13, Rva8CB6D0Root, "??_GRva00899500HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot15, Rva8CB6D0Root, "?process@Rva00899460Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot16, Rva8CB6D0Root, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot17, Rva8CB6D0Root, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( tableSlot18, Rva8CB6D0Root, "?contains@Rva008994D0@@QAE_NPAI@Z" )
};

class Rva8CB6D0Derived : public Rva8CB6D0Middle
{
public:
	virtual ~Rva8CB6D0Derived();

private:
	Rva8CB6D0CallbackHolder m_callback;
public:
	BFME_TABLE_SLOT( tableSlot10, Rva8CB6D0Root, "?bfmeGo1015M@BfmeM1015@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot13, Rva8CB6D0Root, "??_GRva008CB760HeaderedDeleting@@UAEPAXI@Z" )
};

Rva8CB6D0Derived::~Rva8CB6D0Derived()
{
}
