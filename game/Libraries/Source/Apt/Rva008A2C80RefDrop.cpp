// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: near-twin of ??1Rva00171DB0 (0x00171DB0, Q4OwnedPtrDtors.cpp); same
// single-vtable shape, chaining to the base destructor already landed as
// ??1Gen_008AC620@@QAE@XZ, but the owned member here is a plain refcounted
// pointer decremented via Rva00894D90Accessor::decrement and dropped via
// bfmeDropA when the count reaches zero (instead of a two-vcall release).

#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GGen_008AC620@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A3030SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?go@Rva008A2C60@@QAEXXZ")() throw(...);

class Rva00894D90Accessor
{
public:
	static unsigned int decrement(unsigned int *p);
};

void bfmeDropA(void *p);

class Gen_008AC620
{
public:
	virtual ~Gen_008AC620();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Gen_008AC620, "??_GGen_008AC620@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot02, Gen_008AC620, "?go@Rva008A2C60@@QAEXXZ" )
};

class Rva008A2C80 : public Gen_008AC620
{
public:
	virtual ~Rva008A2C80();

private:
	unsigned char m_pad[0x34 - 4];
	int *m_ptr;
public:
	BFME_TABLE_SLOT( tableSlot01, Gen_008AC620, "??_GRva008A3030SizedDeleting@@UAEPAXI@Z" )
};

// ??1Rva008A2C80@@UAE@XZ
Rva008A2C80::~Rva008A2C80()
{
	if (m_ptr)
	{
		if (Rva00894D90Accessor::decrement((unsigned int *)m_ptr) == 0)
			bfmeDropA(m_ptr);
	}
}
