// cl: /O2
// 0x007F9C50: destructor. Three most-derived vptrs, drop the +0x6A8 heap
// object, clear the chain at +0x6AC, then walk 32 0x1C slots backward.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen007FA290@@UAEPAXI@Z" )() throw(...);
extern "C" void __identifier( "?rva007FA3D0@Rva007FA2C0@@QAEXPAVRva007FA5E0Arg@@PAVRva007E8810Message@@I@Z" )() throw(...);
extern "C" void __identifier( "?rva007FA4D0@Rva007FA2C0@@QAEXPAVRva007FA5E0Arg@@PAX1I@Z" )() throw(...);
extern "C" void __identifier( "?send@Rva007FA2C0@@QAEHPAVRva007FA5E0Arg@@@Z" )() throw(...);
extern "C" void __identifier( "?rva007F9A40GetOrCreateSlot@BfmeMgrVPE@@QAEPAUBfmeSlotVPE@@PBURva007F9A40Key@@HH@Z" )() throw(...);
extern "C" void __identifier( "?scan@Rva007FA2C0@@QAEXPAX@Z" )() throw(...);
extern "C" void __identifier( "?onConnectionMade@FeslConnectionHandler@@QAEXXZ" )() throw(...);
extern "C" void __identifier( "?onConnectionBroken@FeslConnectionHandler@@QAEXXZ" )() throw(...);
extern "C" void __identifier( "?apply@Rva007F91A0Host@@QAEXH@Z" )() throw(...);
extern "C" void __identifier( "?rva007F9D00@FeslConnectionHandler@@QAEXPAURva00800E50Header@@@Z" )() throw(...);
extern "C" void __identifier( "?process@Rva007FA340@@QAEXPAX@Z" )() throw(...);

class GenAlloc
{
public:
	virtual void v0();
	virtual void v1();
	virtual void *acquire(int size, int flags);
	virtual void release(void *block, int flags);
};

extern void *bfmeGo929C(void);

void bfmeDeleteVMP(void *block, unsigned size);

class Rva00800550Chain
{
public:
	void rva00800660();
};

class Rva007F9C50Base0
{
public:
	BFME_TABLE_BASE
	virtual void v0() = 0;
	~Rva007F9C50Base0() throw() {}
};

class Rva007F9C50Base4
{
public:
	BFME_TABLE_BASE
	virtual void v4() = 0;
	virtual void v4Slot01() = 0;
	virtual void v4Slot02() = 0;
	virtual void v4Slot03() = 0;
};

class Rva007F9C50Base8
{
public:
	BFME_TABLE_BASE
	virtual void v8() = 0;
};

struct Rva007F9C50Node
{
	void *a;
	void *b;
	void *c;
};

class Rva007F9C50Heap
{
public:
	virtual void wipe(unsigned flag);
};

class Rva007F9C50 : public Rva007F9C50Base0, public Rva007F9C50Base4, public Rva007F9C50Base8
{
public:
	~Rva007F9C50() throw();
	// Retail tables 0x0112BAE0, 0x0112BAD0 and 0x0112BACC.
	BFME_TABLE_SLOT( v0, Rva007F9C50Base0, "??_GGen007FA290@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( v0Slot01, Rva007F9C50Base0, "?rva007FA3D0@Rva007FA2C0@@QAEXPAVRva007FA5E0Arg@@PAVRva007E8810Message@@I@Z" )
	BFME_TABLE_SLOT( v0Slot02, Rva007F9C50Base0, "?rva007FA4D0@Rva007FA2C0@@QAEXPAVRva007FA5E0Arg@@PAX1I@Z" )
	BFME_TABLE_SLOT( v0Slot03, Rva007F9C50Base0, "?send@Rva007FA2C0@@QAEHPAVRva007FA5E0Arg@@@Z" )
	BFME_TABLE_SLOT( v0Slot04, Rva007F9C50Base0, "?rva007F9A40GetOrCreateSlot@BfmeMgrVPE@@QAEPAUBfmeSlotVPE@@PBURva007F9A40Key@@HH@Z" )
	BFME_TABLE_SLOT( v0Slot05, Rva007F9C50Base0, "?scan@Rva007FA2C0@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( v4, Rva007F9C50Base4, "?onConnectionMade@FeslConnectionHandler@@QAEXXZ" )
	BFME_TABLE_SLOT( v4Slot01, Rva007F9C50Base4, "?onConnectionBroken@FeslConnectionHandler@@QAEXXZ" )
	BFME_TABLE_SLOT( v4Slot02, Rva007F9C50Base4, "?apply@Rva007F91A0Host@@QAEXH@Z" )
	BFME_TABLE_SLOT( v4Slot03, Rva007F9C50Base4, "?rva007F9D00@FeslConnectionHandler@@QAEXPAURva00800E50Header@@@Z" )
	BFME_TABLE_SLOT( v8, Rva007F9C50Base8, "?process@Rva007FA340@@QAEXPAX@Z" )

private:
	char m_pad[0x1C];
	char m_slots[0x380];
	char m_pad3A8[0x300];
	Rva007F9C50Heap *m_6A8;
	Rva00800550Chain m_chain;
};

Rva007F9C50::~Rva007F9C50() throw()
{
	Rva007F9C50Heap *p = m_6A8;
	if (p)
		p->wipe(1);
	m_6A8 = 0;
	m_chain.rva00800660();

	char *edi = (char *)this + 0x3A8;
	int n = 0x20;
	do
	{
		Rva007F9C50Node *esi = *(Rva007F9C50Node **)(edi - 4);
		edi -= 0x1C;
		if (esi)
		{
			((GenAlloc *)bfmeGo929C())->release(esi->c, 1);
			esi->b = 0;
			esi->a = 0;
			esi->c = 0;
			bfmeDeleteVMP(esi, 0xC);
		}
		*(void **)(edi + 4) = 0;
		*(void **)edi = 0;
		*(void **)(edi + 8) = 0;
		*(void **)(edi + 0xC) = 0;
		*(void **)(edi + 0x10) = 0;
		*(void **)(edi + 0x14) = 0;
		*(void **)(edi + 0x18) = 0;
	} while (--n);
}
