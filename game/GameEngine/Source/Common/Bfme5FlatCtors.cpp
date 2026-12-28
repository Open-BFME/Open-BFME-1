// Open-BFME5 conversions: flat constructors.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?loadPostProcess@SequentialScript@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00339A70Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@SequentialScript@@UAEXPAVXfer@@@Z")() throw(...);

static void bfme5ZeroFour(int *p)
{
	p[0] = 0;
	p[1] = 0;
	p[2] = 0;
	p[3] = 0;
}

class Bfme5CtorA0
{
public:
	Bfme5CtorA0(void);
	virtual ~Bfme5CtorA0();

	int m_bfme04;
	int m_bfme08;
	int m_bfme0c;
	int m_bfme10;
	int m_bfme14;
	int m_bfme18;
	int m_bfme1c;
	int m_bfme20;
	char m_bfme24;
	char m_bfmePad[3];
	int m_bfme28;
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Bfme5CtorA0, "?loadPostProcess@SequentialScript@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Bfme5CtorA0, "?name@Rva00339A70Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Bfme5CtorA0, "?xfer@SequentialScript@@UAEXPAVXfer@@@Z" )
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in ScriptEngineDoXfer.cpp,
// ScriptEngine_appendSequentialScript.cpp.
inline __declspec(noinline) Bfme5CtorA0::Bfme5CtorA0(void)
{
	bfme5ZeroFour(&m_bfme04);
	m_bfme14 = 0;
	m_bfme18 = -1;
	m_bfme1c = 0;
	m_bfme20 = -1;
	m_bfme24 = 0;
	m_bfme28 = 0;
}

struct ForceBfme5CtorA0Bfme5CtorA0Tag {};
inline void *operator new(unsigned int, void *memory, ForceBfme5CtorA0Bfme5CtorA0Tag *)
{
	return memory;
}

// ?forceBfme5CtorA0Bfme5CtorA0@@YAXPAX@Z absent-from-retail
void forceBfme5CtorA0Bfme5CtorA0(void *memory)
{
	new (memory, (ForceBfme5CtorA0Bfme5CtorA0Tag *)0) Bfme5CtorA0();
}
