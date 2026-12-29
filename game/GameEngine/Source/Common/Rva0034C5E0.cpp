// Retail RVA 0x0034C5E0, 84 bytes.
// Vtable 0x010E7D00 and the releaseBuffer call identify the constructor
// layout, but the owning class name remains unknown.

// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /O2 /Ob2

extern "C" void __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ")() throw(...);
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?d_0034c650@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva0034C660Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@AttackPriorityInfo@@MAEXPAVXfer@@@Z")() throw(...);
class BfmeStringYK
{
public:
	BfmeStringYK()
	{
		m_bfmeDataYK = 0;
	}

	~BfmeStringYK()
	{
		clearString();
	}

	__forceinline void clearString()
	{
		union { void (*symbol)(); void (BfmeStringYK::*member)(); } call;
		call.symbol = &__identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ");
		(this->*call.member)();
	}

	void *m_bfmeDataYK;
};

class BfmeBaseYK
{
public:
	BfmeBaseYK()
	{
	}

	virtual ~BfmeBaseYK() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class Rva0034C5E0 : public BfmeBaseYK
{
public:
	Rva0034C5E0();
	virtual ~Rva0034C5E0();
	// Same table as Rva0034E2E0Destructor.cpp, which defines the destructor.
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseYK, "?d_0034c650@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseYK, "?name@Rva0034C660Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseYK, "?xfer@AttackPriorityInfo@@MAEXPAVXfer@@@Z" )

	BfmeStringYK m_bfmeStrYK;
	int m_bfmeAYK;
	int m_bfmeBYK;
};

// ??0Rva0034C5E0@@QAE@XZ
Rva0034C5E0::Rva0034C5E0()
{
	m_bfmeAYK = 1;
	m_bfmeBYK = 0;
	m_bfmeStrYK.clearString();
}
