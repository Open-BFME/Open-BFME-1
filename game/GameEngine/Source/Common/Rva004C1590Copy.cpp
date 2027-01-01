// cl: /O2 /Ob0

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GPartitionFilterPossibleToAttack@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?slot04@Rva004C1B60Adapter@@UAE?AVRva004C1510Handle@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva004C1160@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?rva004C1C30@Rva004C1B60Adapter@@UAEXAAVUnicodeString@@000@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEquals@Gen_004c1180@@QBEHPBV1@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCWD@@YAHXZ" )() throw( ... );

class Rva004C1310SingleStore
{
public:
	Rva004C1310SingleStore(void *other);
	virtual void handle() = 0;
public:
	BFME_TABLE_BASE
	virtual void rva004C1590BaseSlot01() = 0;
	virtual void rva004C1590BaseSlot02() = 0;
	virtual void rva004C1590BaseSlot03() = 0;
	virtual void rva004C1590BaseSlot04() = 0;
	virtual void rva004C1590BaseSlot05() = 0;
};

class Rva004C1590 : public Rva004C1310SingleStore
{
	int m_04;
	int m_08;
	int m_0C;

public:
	Rva004C1590(const Rva004C1590 &other);
public:
	BFME_TABLE_SLOT( handle, Rva004C1310SingleStore, "??_GPartitionFilterPossibleToAttack@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( rva004C1590BaseSlot01, Rva004C1310SingleStore, "?slot04@Rva004C1B60Adapter@@UAE?AVRva004C1510Handle@@XZ" )
	BFME_TABLE_SLOT( rva004C1590BaseSlot02, Rva004C1310SingleStore, "?get@Rva004C1160@@QAEHXZ" )
	BFME_TABLE_SLOT( rva004C1590BaseSlot03, Rva004C1310SingleStore, "?rva004C1C30@Rva004C1B60Adapter@@UAEXAAVUnicodeString@@000@Z" )
	BFME_TABLE_SLOT( rva004C1590BaseSlot04, Rva004C1310SingleStore, "?bfmeEquals@Gen_004c1180@@QBEHPBV1@@Z" )
	BFME_TABLE_SLOT( rva004C1590BaseSlot05, Rva004C1310SingleStore, "?bfmeGoCWD@@YAHXZ" )
};

Rva004C1590::Rva004C1590(const Rva004C1590 &other)
	: Rva004C1310SingleStore((void *)&other)
	, m_04(other.m_04)
	, m_08(other.m_08)
	, m_0C(other.m_0C)
{
}
