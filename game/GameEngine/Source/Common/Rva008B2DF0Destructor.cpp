// RVA 0x008B2DF0, 97-byte destructor.
// Evidence: targets/game/reverse/identity_evidence/rva008b2df0.md
// cl: /EHsc

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);

class Q4Sub00C9CC70
{
public:
	~Q4Sub00C9CC70();
};

class Q4Base00D35D68
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	void notify(int a, int b);
	~Q4Base00D35D68() {}
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot06, Q4Base00D35D68, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, Q4Base00D35D68, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, Q4Base00D35D68, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Q4Base00D35D68, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, Q4Base00D35D68, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, Q4Base00D35D68, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, Q4Base00D35D68, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Q4Base00D35D68, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Q4Base00D35D68, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Q4Base00D35D68, "?Rva008918C0Noop@@YAXXZ" )
};

// 0x01136058 is the middle vftable the dir32 record owns as
// ??_7Gen_uwm_00899380@@6B@ (+14 more names); novtable suppresses this
// view's own name.  The outer destructor stores the recorded name after its
// two clears: in the middle destructor's body the store would follow the EH
// state change, while retail stores before it.
// retired debt: ??_7Rva008B2DF0Middle@@6B@ replaced with ??_7Gen_uwm_00899380@@6B@
extern "C" void *__identifier("??_7Gen_uwm_00899380@@6B@")[];

class __declspec(novtable) Rva008B2DF0Middle : public Q4Base00D35D68
{
public:
    virtual void v3();
    virtual void v4();
    virtual void v5();
    __forceinline ~Rva008B2DF0Middle()
    {
        notify(0, 0);
        m_flag = 0;
    }
    char m_gap0[8 - 4];
    Q4Sub00C9CC70 m_sub;
    char m_gap1[0x18 - 9];
    int m_flag;
};

// Retail clears its two words before entering the common vptr-setting cleanup.
// The outer novtable layer is an address-derived ABI view of that ordering.
class __declspec(novtable) Rva008B2DF0TailBase : public Rva008B2DF0Middle
{
public:
    virtual ~Rva008B2DF0TailBase();
    char m_gap2[0x20 - 0x1c];
    int m_20;
    int m_24;
};

Rva008B2DF0TailBase::~Rva008B2DF0TailBase()
{
    m_20 = 0;
    m_24 = 0;
    *(volatile void **)this = (void *)__identifier("??_7Gen_uwm_00899380@@6B@");
}
