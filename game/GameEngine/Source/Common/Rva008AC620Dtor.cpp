// cl: /EHsc

extern void (*TheBfmeFree)(void *p, unsigned int bytes);
extern void (__cdecl *g_bfmeFreeDWF)(void *p);

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?rva008ab8d0@Rva008AB8B0Base@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?scalarDelete@Gen_008AB930@@QAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?go@Rva008A2C60@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva008AC6B0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GGen_008AC620@@QAEPAXI@Z" )() throw( ... );

extern "C" void __identifier( "??1Q3EhMember0089C900@@QAE@XZ" )() throw( ... );
class BfmeChildB
{
public:
	__forceinline ~BfmeChildB()
	{
		union { void (*symbol)(); void (BfmeChildB::*member)(  ); } call;
		call.symbol = &__identifier( "??1Q3EhMember0089C900@@QAE@XZ" );
		(this->*call.member)(  );
	}

	void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }

private:
	char m_bfmePad[0x10];
};

class Gen_uwm_008be6d0
{
public:
	~Gen_uwm_008be6d0(void);

private:
	char m_pad[8];
};

class Gen_008AC620Base
{
public:
	~Gen_008AC620Base(void) { delete m_child; }

	

protected:
	char m_pad4[0x0C - 4];
	void *m_ptr;
	BfmeChildB *m_child;
	char m_pad14[0x24 - 0x14];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeSlot0, Gen_008AC620Base, "?rva008ab8d0@Rva008AB8B0Base@@QAEXXZ" )
	BFME_TABLE_SLOT( gen_008AC620BaseSlot01, Gen_008AC620Base, "?scalarDelete@Gen_008AB930@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( gen_008AC620BaseSlot02, Gen_008AC620Base, "?go@Rva008A2C60@@QAEXXZ" )
};

class Gen_008AC620 : public Gen_008AC620Base
{
public:
	~Gen_008AC620(void);

private:
	Gen_uwm_008be6d0 m_d;
	int m_flag;
public:
	BFME_TABLE_SLOT( bfmeSlot0, Gen_008AC620Base, "?invoke@Rva008AC6B0@@QAEXXZ" )
	BFME_TABLE_SLOT( gen_008AC620BaseSlot01, Gen_008AC620Base, "??_GGen_008AC620@@QAEPAXI@Z" )
};

Gen_008AC620::~Gen_008AC620(void)
{
	if (m_flag == 1)
		g_bfmeFreeDWF(m_ptr);
}

void DeleteGen008AC620(Gen_008AC620 *value)
{
	delete value;
}
