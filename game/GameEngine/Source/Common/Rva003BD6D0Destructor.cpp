// RVA 0x003BBC20, 145-byte destructor.
// Owner: constructor 0x003BD6D0 installs the same 0x010ED8F8 vtable.
// Evidence: targets/game/reverse/identity_evidence/rva003bbc20.md
// cl: /DNDEBUG /MD /EHsc /O2

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *);

class RefThing003BBC20
{
public:
	virtual ~RefThing003BBC20();
	void release003BBC20() { if (InterlockedDecrement(&m_field4) <= 0) delete this; }

	long m_field4;
};

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva003BBC00Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva003BBC10Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@Rva003BB8F0@@QAEXPAVGenXferInterface@@@Z")() throw(...);
extern "C" void __identifier("?bfmeRunCZ@BfmeHostCZ@@QAEDXZ")() throw(...);
extern "C" void __identifier("?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?parseNoLogOrCrash@@YAHQAPADH@Z")() throw(...);

class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ(void) { }
	BFME_TABLE_BASE
	virtual void LoadPostProcess() = 0;
	virtual void GetSnapshotName() = 0;
	virtual void DoXfer() = 0;
};

struct Rva003BBC20Ref
{
    RefThing003BBC20 *m_ptr;
    ~Rva003BBC20Ref()
    {
        if (m_ptr) m_ptr->release003BBC20();
    }
    void clear()
    {
        if (m_ptr)
        {
            m_ptr->release003BBC20();
            m_ptr = 0;
        }
    }
};

class Rva003BD6D0 : public BfmeBaseVUQ
{
public:
    virtual ~Rva003BD6D0();
    BFME_TABLE_SLOT( LoadPostProcess, BfmeBaseVUQ, "?Rva003BBC00Noop@@YAXXZ" )
    BFME_TABLE_SLOT( GetSnapshotName, BfmeBaseVUQ, "?name@Rva003BBC10Named@@QBEPBDXZ" )
    BFME_TABLE_SLOT( DoXfer, BfmeBaseVUQ, "?xfer@Rva003BB8F0@@QAEXPAVGenXferInterface@@@Z" )
    BFME_TABLE_SLOT( handle4, BfmeBaseVUQ, "?bfmeRunCZ@BfmeHostCZ@@QAEDXZ" )
    BFME_TABLE_SLOT( handle5, BfmeBaseVUQ, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
    BFME_TABLE_SLOT( handle6, BfmeBaseVUQ, "?parseNoLogOrCrash@@YAHQAPADH@Z" )
private:
    unsigned char m_pad004[8];
    Rva003BBC20Ref m_ref;
};
Rva003BD6D0::~Rva003BD6D0()
{
    m_ref.clear();
}
