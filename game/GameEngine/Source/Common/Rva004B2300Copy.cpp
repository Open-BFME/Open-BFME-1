// cl: /O2 /Ob0

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeEquals@Gen_004b2190@@QBEHPBV1@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoCWC@@YAHXZ")() throw(...);
extern "C" void __identifier("?clone@Rva004B2300@@UAE?AVRva004B2470Handle@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_004b2180@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva004B25D0@@QAEXAAVUnicodeString@@000@Z")() throw(...);

class Rva004B2300Base
{
public:
	Rva004B2300Base(const Rva004B2300Base &other);
	virtual void handle();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
};

class Rva004B2300 : public Rva004B2300Base
{
	int m_04;
	int m_08;

public:
	Rva004B2300(const Rva004B2300 &other);
	BFME_TABLE_SLOT( tableSlot01, Rva004B2300Base, "?clone@Rva004B2300@@UAE?AVRva004B2470Handle@@XZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva004B2300Base, "?m@Gen_004b2180@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva004B2300Base, "?method@Rva004B25D0@@QAEXAAVUnicodeString@@000@Z" )
	BFME_TABLE_SLOT( tableSlot04, Rva004B2300Base, "?bfmeEquals@Gen_004b2190@@QBEHPBV1@@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva004B2300Base, "?bfmeGoCWC@@YAHXZ" )
};

Rva004B2300::Rva004B2300(const Rva004B2300 &other)
	: Rva004B2300Base(other)
	, m_04(other.m_04)
	, m_08(other.m_08)
{
}
