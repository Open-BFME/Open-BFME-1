// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /Igame/Libraries/Source/WWVegas/WWLib

// Open-BFME5: BfmeOwnVVB's complete destructor at retail RVA 0x00190490.
// The owner releases its array and linked-list members, then destroys the
// inline element array and its two strings in reverse declaration order.

#include "../../Include/Common/bfme_table_slot.h"
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva001906D0Deleting, "?invoke@Rva0018F0E0@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva001906D0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?guard@Rva00190700Guard@@QAE_NPAX0@Z")() throw(...);

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

void __cdecl operator delete[](void *block);

#include "string_base.h"

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class BfmeOwnVVBNode
{
public:
	virtual void release(unsigned int flags);

	BfmeOwnVVBNode *m_next;
};

class BFMERetailAsciiString
{
public:
	~BFMERetailAsciiString();

private:
	char m_body[4];
};

typedef BFMERetailAsciiString BfmeElemBX;

class BfmeOwnVVB
{
public:
	virtual ~BfmeOwnVVB();

private:
	BfmeOwnVVBNode *m_nodes;
	AsciiString m_name;
	char m_gap0[4];
	char *m_owned;
	char m_gap1[0x20];
	AsciiString m_description;
	char m_gap2[0x10];
	BfmeElemBX m_elements[6];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeOwnVVB, "?destroy@?$Rva001906D0Deleting@$0A@@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot02, BfmeOwnVVB, "?guard@Rva00190700Guard@@QAE_NPAX0@Z" )
};

BfmeOwnVVB::~BfmeOwnVVB()
{
	if (m_owned)
	{
		::operator delete[](m_owned);
		m_owned = 0;
	}

	BfmeOwnVVBNode *node = m_nodes;
	while (node)
	{
		BfmeOwnVVBNode *next = node->m_next;
		node->m_next = 0;
		_ReadWriteBarrier();
		node->release(1);
		node = next;
	}
}
