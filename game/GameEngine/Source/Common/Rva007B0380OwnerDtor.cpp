// cl: /DNDEBUG /MD
// Retail 0x007B0380: delete two owned polymorphic objects before base destruction.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?dup_007af1f0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva007B3E60@@QAEXXZ" )() throw( ... );

class Rva007B0380Owned
{
public:
	virtual ~Rva007B0380Owned();
};

class Rva007B0380Base
{
public:
	virtual ~Rva007B0380Base();
private:
	char m_padding[0x54];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva007B0380BaseSlot01, Rva007B0380Base, "?dup_007af1f0@@YAXXZ" )
	virtual void rva007B0380BaseSlot02() = 0;
};

Rva007B0380Base::~Rva007B0380Base()
{
}

class Rva007B0380Owner : public Rva007B0380Base
{
public:
	virtual ~Rva007B0380Owner();
private:
	Rva007B0380Owned *m_first;
	Rva007B0380Owned *m_second;
public:
	BFME_TABLE_SLOT( rva007B0380BaseSlot02, Rva007B0380Base, "?run@Rva007B3E60@@QAEXXZ" )
};

Rva007B0380Owner::~Rva007B0380Owner()
{
	delete m_first;
	delete m_second;
}
