// cl: /O2
// 0x007FA990: thiscall constructor. A secondary-base vptr lands at +4,
// then the most-derived vptrs at +0 and +4, then four 16-byte cells at +8
// through a walking pointer, then the argument and trailing zeros.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeKillVF@BfmeThingVF@@QAEPAXH@Z" )() throw(...);
extern "C" void __identifier( "?bfmeAllocABD@BfmeHostABD@@QAEHPBDPAX11@Z" )() throw(...);
extern "C" void __identifier( "?build@Rva007FAB30Context@@QAEXPBD00PAX11@Z" )() throw(...);
extern "C" void __identifier( "?prepareAndCall@Rva007FAC90CallWrapper@@QAEHPAX0@Z" )() throw(...);
extern "C" void __identifier( "?forward@Rva007FACB0Owner@@QAEHPAX0@Z" )() throw(...);
extern "C" void __identifier( "?bfmeGoBZD@BfmeThingBZD@@QAEXPBDH@Z" )() throw(...);
extern "C" void __identifier( "?bfmeGoCEB@BfmeThingCEB@@QAEXPBDH@Z" )() throw(...);
extern "C" void __identifier( "?getUnitSpecificSound@UpgradeTemplate@@QBEPBVAudioEventRTS@@XZ" )() throw(...);
extern "C" void __identifier( "?getFrameObjectsChangedTriggerAreas@GameLogic@@QAEIXZ" )() throw(...);
extern "C" void __identifier( "?bfmeFlushVQB@BfmeHubVQB@@QAEXH@Z" )() throw(...);

class Rva007FA990Base0
{
public:
	BFME_TABLE_BASE
	virtual void v0() = 0;
};

class Rva007FA990Base4
{
public:
	BFME_TABLE_BASE
	Rva007FA990Base4();
	virtual void v4() = 0;
};

// Retail 0x007F8710 (unreferenced, after int3 padding): its constructor only
// stores this class's vftable 0x0112B89C, the secondary-base vftable 0x007FA990 seats at +4.
Rva007FA990Base4::Rva007FA990Base4()
{
}

struct Rva007FA990Cell
{
	void *a;
	void *b;
	void *c;
	void *d;

	Rva007FA990Cell() throw()
	{
		a = 0;
		b = 0;
		c = 0;
		d = 0;
	}
};

class Rva007FA990 : public Rva007FA990Base0, public Rva007FA990Base4
{
public:
	Rva007FA990(void *arg) throw();
	// Retail tables 0x0112BC34 and 0x0112BC30.
	BFME_TABLE_SLOT( v0, Rva007FA990Base0, "?bfmeKillVF@BfmeThingVF@@QAEPAXH@Z" )
	BFME_TABLE_SLOT( v0Slot01, Rva007FA990Base0, "?bfmeAllocABD@BfmeHostABD@@QAEHPBDPAX11@Z" )
	BFME_TABLE_SLOT( v0Slot02, Rva007FA990Base0, "?build@Rva007FAB30Context@@QAEXPBD00PAX11@Z" )
	BFME_TABLE_SLOT( v0Slot03, Rva007FA990Base0, "?prepareAndCall@Rva007FAC90CallWrapper@@QAEHPAX0@Z" )
	BFME_TABLE_SLOT( v0Slot04, Rva007FA990Base0, "?forward@Rva007FACB0Owner@@QAEHPAX0@Z" )
	BFME_TABLE_SLOT( v0Slot05, Rva007FA990Base0, "?bfmeGoBZD@BfmeThingBZD@@QAEXPBDH@Z" )
	BFME_TABLE_SLOT( v0Slot06, Rva007FA990Base0, "?bfmeGoCEB@BfmeThingCEB@@QAEXPBDH@Z" )
	BFME_TABLE_SLOT( v0Slot07, Rva007FA990Base0, "?getUnitSpecificSound@UpgradeTemplate@@QBEPBVAudioEventRTS@@XZ" )
	BFME_TABLE_SLOT( v0Slot08, Rva007FA990Base0, "?getFrameObjectsChangedTriggerAreas@GameLogic@@QAEIXZ" )
	BFME_TABLE_SLOT( v4, Rva007FA990Base4, "?bfmeFlushVQB@BfmeHubVQB@@QAEXH@Z" )

private:
	Rva007FA990Cell m_cells[4];
	void *m_48;
	void *m_4C;
	unsigned char m_50;
	char m_pad51[0x3F];
	unsigned char m_90;
	char m_pad91[0x3F];
	void *m_D0;
	void *m_D4;
};

Rva007FA990::Rva007FA990(void *arg) throw()
{
	m_4C = arg;
	m_48 = 0;
	m_50 = 0;
	m_90 = 0;
	m_D4 = 0;
	m_D0 = 0;
}
