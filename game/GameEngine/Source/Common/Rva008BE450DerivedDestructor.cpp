// ??1Rva008BE450SizedDeleting@@UAE@XZ
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?scalarDelete@Gen_008AB930@@QAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?go@Rva008A2C60@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GRva008BE450SizedDeleting@@UAEPAXI@Z" )() throw( ... );

struct BfmeStringData1286
{
	unsigned short m_refCount;
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct BfmeStringPool1286
{
	void *m_unused;
	void (__cdecl *free)(void *storage);
};

struct BfmeStringPool3AF0;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

extern char g_bfmeSpecialBlock1286;
// VA 0x01337874 is the handler slot g_bfmeSlot15VB that bfmeInstallHandlersVB
// fills (data_rows.csv); retail calls it here as free(storage, count).
extern void (*g_bfmeSlot15VB)(void);
extern void (__cdecl *g_bfmeFreeDWF)(void *storage);
extern void (__cdecl *TheBfmeFree)(void *storage, unsigned int size);

class BfmeString1286
{
public:
	~BfmeString1286()
	{
		BfmeStringData1286 *data = m_data;
		if (--data->m_refCount == 0)
			(*(BfmeStringPool1286 **)&g_rva01337A30AllocPair)->free(data);
	}

private:
	BfmeStringData1286 *m_data;
};

extern "C" void __identifier( "?release@Rva008AD330@@QAEXXZ" )() throw( ... );
class Gen_uwm_008ad330
{
public:
	__forceinline ~Gen_uwm_008ad330()
	{
		union { void (*symbol)(); void (Gen_uwm_008ad330::*member)(  ); } call;
		call.symbol = &__identifier( "?release@Rva008AD330@@QAEXXZ" );
		(this->*call.member)(  );
	}

private:
	BfmeStringData1286 *m_data;
};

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

	void operator delete(void *storage, unsigned int size)
	{
		TheBfmeFree(storage, size);
	}

private:
	char m_padding00[0x10];
};

struct BfmeNestedBlock1286
{
	char m_padding00[0x34];
	void *m_owned34;
	void *m_owned38;
};

class BfmeBase1286
{
public:
	virtual ~BfmeBase1286()
	{
		delete m_child;
	}

protected:
	char m_padding04[0x0c - 0x04];
	BfmeNestedBlock1286 *m_nested;
	BfmeChildB *m_child;
	char m_padding14[0x18 - 0x14];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeBase1286Slot01, BfmeBase1286, "?scalarDelete@Gen_008AB930@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeBase1286Slot02, BfmeBase1286, "?go@Rva008A2C60@@QAEXXZ" )
};

class Rva008BE450SizedDeleting : public BfmeBase1286
{
public:
	virtual ~Rva008BE450SizedDeleting();

private:
	BfmeString1286 m_string18;
	BfmeString1286 m_string1c;
	void *m_special20;
	int m_value24;
	char m_padding28[0x60 - 0x28];
	int m_value60;
	int m_value64;
	Gen_uwm_008ad330 *volatile m_heapString68;
	char m_padding6c[0x74 - 0x6c];
	unsigned char m_flags74;
public:
	BFME_TABLE_SLOT( bfmeBase1286Slot01, BfmeBase1286, "??_GRva008BE450SizedDeleting@@UAEPAXI@Z" )
};

Rva008BE450SizedDeleting::~Rva008BE450SizedDeleting()
{
	Gen_uwm_008ad330 *heapString = m_heapString68;
	m_value24 = 0;
	m_value64 = 0;
	m_value60 = 0;
	if (heapString != 0) {
		delete heapString;
		m_heapString68 = 0;
	}
	if (m_special20 != 0 && m_special20 != &g_bfmeSpecialBlock1286) {
		((void (__cdecl *)(void *, int))g_bfmeSlot15VB)(m_special20, 2);
		m_special20 = 0;
	}
	if ((m_flags74 & 1) != 0) {
		if (m_nested->m_owned34 != 0)
			g_bfmeFreeDWF(m_nested->m_owned34);
		if (m_nested->m_owned38 != 0)
			g_bfmeFreeDWF(m_nested->m_owned38);
		if (m_nested != 0)
			g_bfmeFreeDWF(m_nested);
	}
}
