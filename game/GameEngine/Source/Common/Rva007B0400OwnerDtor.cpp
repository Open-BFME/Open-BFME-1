// cl: /DNDEBUG /MD
// Retail 0x007B0400: release the retained resource before base destruction.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?dup_007af1f0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?releaseSlot@Rva007B0470@@QAEXXZ" )() throw( ... );

class Rva007B0400Ref
{
public:
	virtual void deleteThis();
	int m_refCount;
};

class Rva007B0400Base
{
public:
	virtual ~Rva007B0400Base();
private:
	char m_padding[0x64];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva007B0400BaseSlot01, Rva007B0400Base, "?dup_007af1f0@@YAXXZ" )
	virtual void rva007B0400BaseSlot02() = 0;
};

Rva007B0400Base::~Rva007B0400Base()
{
}

class Rva007B0400Owner : public Rva007B0400Base
{
public:
	virtual ~Rva007B0400Owner();
private:
	Rva007B0400Ref *m_reference;
public:
	BFME_TABLE_SLOT( rva007B0400BaseSlot02, Rva007B0400Base, "?releaseSlot@Rva007B0470@@QAEXXZ" )
};

Rva007B0400Owner::~Rva007B0400Owner()
{
	Rva007B0400Ref *reference = m_reference;
	if ( reference != 0 )
	{
		if ( --reference->m_refCount == 0 )
			reference->deleteThis();
		m_reference = 0;
	}
}
