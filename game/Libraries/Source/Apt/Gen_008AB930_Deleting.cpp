// cl: /EHs-c-

extern void (*TheBfmeFree)(void *p, unsigned int bytes);

#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?rva008ab8d0@Rva008AB8B0Base@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?scalarDelete@Gen_008AB930@@QAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?go@Rva008A2C60@@QAEXXZ" )() throw( ... );

class BfmeChildA
{
public:
	~BfmeChildA(void);

	void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }

private:
	char m_bfmePad[0x10];
};

class Gen_008AB930
{
public:
	~Gen_008AB930(void) { delete m_bfmeChild; }

	void *scalarDelete(unsigned int flags);

	

private:
	char m_bfmeHead[0x10 - 4];
	BfmeChildA *m_bfmeChild;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeSlot0, Gen_008AB930, "?rva008ab8d0@Rva008AB8B0Base@@QAEXXZ" )
	BFME_TABLE_SLOT( gen_008AB930Slot01, Gen_008AB930, "?scalarDelete@Gen_008AB930@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( gen_008AB930Slot02, Gen_008AB930, "?go@Rva008A2C60@@QAEXXZ" )
};

void *Gen_008AB930::scalarDelete(unsigned int flags)
{
	this->~Gen_008AB930();
	if (flags & 1)
		operator delete(this);
	return this;
}
