// cl: /O2 /Ob0

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen_dtor_006e1740@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?init@Rva0040B200Subsystem@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@Rva0040B200Subsystem@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeTickAZ@BfmeTimerAZ@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?run@Rva0040B200Subsystem@@UAEXXZ" )() throw( ... );

class Rva0040B200Subsystem
{
public:
	Rva0040B200Subsystem();
	virtual void handle() = 0;

private:
	char m_pad[0x08];
public:
	BFME_TABLE_BASE
	virtual void rva0040B200SubsystemSlot01() = 0;
	virtual void rva0040B200SubsystemSlot02() = 0;
	virtual void rva0040B200SubsystemSlot03() = 0;
	virtual void rva0040B200SubsystemSlot04() = 0;
	virtual void rva0040B200SubsystemSlot05() = 0;
	virtual void rva0040B200SubsystemSlot06() = 0;
	virtual void rva0040B200SubsystemSlot07() = 0;
	virtual void rva0040B200SubsystemSlot08() = 0;
	virtual void rva0040B200SubsystemSlot09() = 0;
};

class Rva006E1700 : public Rva0040B200Subsystem
{
	int m_0C;
	int m_10;
	int m_14;

public:
	Rva006E1700();
public:
	BFME_TABLE_SLOT( handle, Rva0040B200Subsystem, "??_GGen_dtor_006e1740@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva0040B200SubsystemSlot01, Rva0040B200Subsystem, "?init@Rva0040B200Subsystem@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0040B200SubsystemSlot02, Rva0040B200Subsystem, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( rva0040B200SubsystemSlot03, Rva0040B200Subsystem, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0040B200SubsystemSlot04, Rva0040B200Subsystem, "?reset@Rva0040B200Subsystem@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0040B200SubsystemSlot05, Rva0040B200Subsystem, "?bfmeTickAZ@BfmeTimerAZ@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0040B200SubsystemSlot06, Rva0040B200Subsystem, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( rva0040B200SubsystemSlot07, Rva0040B200Subsystem, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0040B200SubsystemSlot08, Rva0040B200Subsystem, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( rva0040B200SubsystemSlot09, Rva0040B200Subsystem, "?run@Rva0040B200Subsystem@@UAEXXZ" )
};

Rva006E1700::Rva006E1700()
{
	m_0C = 0;
	m_10 = 0;
	m_14 = 0xFF;
}
