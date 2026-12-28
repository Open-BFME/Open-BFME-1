// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?release@Rva00899560Value@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00891810Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891830False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891840Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891850Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00891860Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891870False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Init@CComModule@@QAEJPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva008918A0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GMemoryPoolObject@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008918B0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva008918C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAttach@Bfme5AttachNodeB@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva008A9890Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008AB0E0StringProperties@@YGPAXPAVRva8CD130Value@@PAUString008AB0E0@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAttach@Bfme5AttachNodeA@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GRva008A9B60SizedDeleting@@UAEPAXI@Z" )() throw( ... );

struct BfmeStringPool3AF0
{
	void *m_alloc;
	void (__cdecl *m_free)(void *);
};

extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

struct Rva00891B80Block
{
	unsigned short m_ref;
};

class Rva008A9830String
{
public:
	~Rva008A9830String()
	{
		Rva00891B80Block *block = m_block;
		if (--block->m_ref == 0)
			g_rva01337A30AllocPair->m_free(block);
	}

private:
	Rva00891B80Block *m_block;
};

class Rva008A9830Base
{
public:
	virtual ~Rva008A9830Base() {}

private:
	unsigned int m_flags;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva008A9830BaseSlot01, Rva008A9830Base, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot02, Rva008A9830Base, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void rva008A9830BaseSlot03() = 0;
	virtual void rva008A9830BaseSlot04() = 0;
	BFME_TABLE_SLOT( rva008A9830BaseSlot05, Rva008A9830Base, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot06, Rva008A9830Base, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot07, Rva008A9830Base, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot08, Rva008A9830Base, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot09, Rva008A9830Base, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot10, Rva008A9830Base, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot11, Rva008A9830Base, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot12, Rva008A9830Base, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot13, Rva008A9830Base, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot14, Rva008A9830Base, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot15, Rva008A9830Base, "?Rva008918C0Noop@@YAXXZ" )
};

class Rva008A9830 : public Rva008A9830Base
{
public:
	virtual ~Rva008A9830();

private:
	Rva008A9830String m_string;
	int m_extra;
public:
	BFME_TABLE_SLOT( rva008A9830BaseSlot02, Rva008A9830Base, "?bfmeAttach@Bfme5AttachNodeB@@QAEXXZ" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot03, Rva008A9830Base, "?value@Rva008A9890Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot04, Rva008A9830Base, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot10, Rva008A9830Base, "?Rva008AB0E0StringProperties@@YGPAXPAVRva8CD130Value@@PAUString008AB0E0@@@Z" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot12, Rva008A9830Base, "?bfmeAttach@Bfme5AttachNodeA@@QAEXXZ" )
	BFME_TABLE_SLOT( rva008A9830BaseSlot13, Rva008A9830Base, "??_GRva008A9B60SizedDeleting@@UAEPAXI@Z" )
};

Rva008A9830::~Rva008A9830()
{
}
