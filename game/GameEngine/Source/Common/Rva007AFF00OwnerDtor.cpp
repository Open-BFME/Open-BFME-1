// cl: /DNDEBUG /MD
// Retail 0x007AFF00: release two retained resources before base destruction.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?dup_007af1f0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva007B13D0@@QAEXXZ" )() throw( ... );

class Rva007AFF00Ref
{
public:
	virtual void deleteThis();
	int m_refCount;
};

class Rva007AFF00Base
{
public:
	virtual ~Rva007AFF00Base();
private:
	char m_padding[0x64];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva007AFF00BaseSlot01, Rva007AFF00Base, "?dup_007af1f0@@YAXXZ" )
	virtual void rva007AFF00BaseSlot02() = 0;
};

Rva007AFF00Base::~Rva007AFF00Base()
{
}

class Rva007AFF00Owner : public Rva007AFF00Base
{
public:
	virtual ~Rva007AFF00Owner();
private:
	Rva007AFF00Ref *m_first;
	int m_padding;
	Rva007AFF00Ref *m_second;
public:
	BFME_TABLE_SLOT( rva007AFF00BaseSlot02, Rva007AFF00Base, "?run@Rva007B13D0@@QAEXXZ" )
};

Rva007AFF00Owner::~Rva007AFF00Owner()
{
	Rva007AFF00Ref *reference = m_first;
	if ( reference != 0 )
	{
		if ( --reference->m_refCount == 0 )
			reference->deleteThis();
		m_first = 0;
	}

	reference = m_second;
	if ( reference != 0 )
	{
		if ( --reference->m_refCount == 0 )
			reference->deleteThis();
		m_second = 0;
	}
}
