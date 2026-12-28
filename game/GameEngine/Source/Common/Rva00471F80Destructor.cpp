// cl: /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "ascii_string.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?m@Rva00472000@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?draw@TextEffect004721F0@@QAEXPAVText004721F0@@PBUPoint004721F0@@I@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva00471F60Owner@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?getAt2C@Rva00471F70@@QBEHXZ" )() throw( ... );

class Rva00471F80Owned
{
public:
	virtual ~Rva00471F80Owned();
};

class Rva00471F80Base
{
public:
	virtual ~Rva00471F80Base() {}
public:
	BFME_TABLE_BASE
	virtual void rva00471F80BaseSlot01() = 0;
	virtual void rva00471F80BaseSlot02() = 0;
	virtual void rva00471F80BaseSlot03() = 0;
	virtual void rva00471F80BaseSlot04() = 0;
};

class Rva00471F80 : public Rva00471F80Base
{
public:
	virtual ~Rva00471F80();

private:
	char m_pad[0x18];
	Rva00471F80Owned *m_owned;
	int m_unused;
	AsciiString m_name;
public:
	BFME_TABLE_SLOT( rva00471F80BaseSlot01, Rva00471F80Base, "?m@Rva00472000@@QAEXXZ" )
	BFME_TABLE_SLOT( rva00471F80BaseSlot02, Rva00471F80Base, "?draw@TextEffect004721F0@@QAEXPAVText004721F0@@PBUPoint004721F0@@I@Z" )
	BFME_TABLE_SLOT( rva00471F80BaseSlot03, Rva00471F80Base, "?get@Rva00471F60Owner@@QBEHXZ" )
	BFME_TABLE_SLOT( rva00471F80BaseSlot04, Rva00471F80Base, "?getAt2C@Rva00471F70@@QBEHXZ" )
};

// ??1Rva00471F80@@UAE@XZ
Rva00471F80::~Rva00471F80()
{
	delete m_owned;
	m_owned = 0;
}
