// cl: /EHsc

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva00899500HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?contains@Rva008994D0@@QAE_NPAI@Z")() throw(...);
extern "C" void __identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z")() throw(...);
extern "C" void __identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?getBit8@Rva008993E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?notify@Q4Base00D35D68@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?process@Rva00899460Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008994A0True@@QBE_NXZ")() throw(...);

class Q4Sub00C9CC70
{
public:
	~Q4Sub00C9CC70();
};

extern "C" void __identifier("?bfmeBump@Gen_008991B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
class Q4Base00D35D68
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( v0, Q4Base00D35D68, "?bfmeBump@Gen_008991B0@@QAEXXZ" )
	BFME_TABLE_SLOT( v1, Q4Base00D35D68, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( v2, Q4Base00D35D68, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void v3() = 0;
	virtual void v4() = 0;
	BFME_TABLE_SLOT( v5, Q4Base00D35D68, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( v6, Q4Base00D35D68, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( v7, Q4Base00D35D68, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( v8, Q4Base00D35D68, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( v9, Q4Base00D35D68, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( v10, Q4Base00D35D68, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( v11, Q4Base00D35D68, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( v12, Q4Base00D35D68, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( v13, Q4Base00D35D68, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( v14, Q4Base00D35D68, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( v15, Q4Base00D35D68, "?Rva008918C0Noop@@YAXXZ" )
	void notify(int a, int b);
	~Q4Base00D35D68() { }
};

extern "C" void __identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ")() throw(...);
extern "C" void __identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
class Gen_uwm_00899380 : public Q4Base00D35D68
{
public:
	virtual void v3()
	{
		union { void (*symbol)(); void (Gen_uwm_00899380::*member)(); } call;
		call.symbol = &__identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ");
		(this->*call.member)();
	}
	virtual void v4()
	{
		union { void (*symbol)(); void (Gen_uwm_00899380::*member)(); } call;
		call.symbol = &__identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z");
		(this->*call.member)();
	}
	virtual void v5()
	{
		union { void (*symbol)(); void (Gen_uwm_00899380::*member)(); } call;
		call.symbol = &__identifier("?value@Rva00899480True@@QBE_NXZ");
		(this->*call.member)();
	}
	~Gen_uwm_00899380();

	char m_gap0[8 - 4];
	Q4Sub00C9CC70 m_sub;
	char m_gap1[0x18 - 9];
	int m_flag;
	BFME_TABLE_SLOT( v6, Q4Base00D35D68, "?field@Rva00899490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( v7, Q4Base00D35D68, "?getBit8@Rva008993E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( v8, Q4Base00D35D68, "?setBit8@Rva008993E0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( v9, Q4Base00D35D68, "?value@Rva008994A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( v10, Q4Base00D35D68, "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" )
	BFME_TABLE_SLOT( v13, Q4Base00D35D68, "??_GRva00899500HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( v15, Q4Base00D35D68, "?process@Rva00899460Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot16, Q4Base00D35D68, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot17, Q4Base00D35D68, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( tableSlot18, Q4Base00D35D68, "?contains@Rva008994D0@@QAE_NPAI@Z" )
};

Gen_uwm_00899380::~Gen_uwm_00899380()
{
	notify(0, 0);
	m_flag = 0;
}
