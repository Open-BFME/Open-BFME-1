// cl: /DNDEBUG /DWIN32 /MD /EHsc
//
// Rva004948B0OwnedSubsystem constructor, retail 0x004945E0, 72 bytes.
// The body installs the vtable at 0x010FA1CC, which the ledger already names
// ??_7Rva004948B0OwnedSubsystem@@6B@, and its matched destructor sits at
// 0x004948B0 in Rva004948B0OwnedSubsystemDtor.cpp. The caller at 0x00596970
// allocates 0x38 bytes and passes one function pointer, which lands at +0x30.

#include "../../Include/Common/bfme_table_slot.h"
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?resetNestedState@Rva00494640@@QAEXXZ")() throw(...);
extern "C" void __identifier("?run@Rva004942C0Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@Rva00494670@@QAEXXZ")() throw(...);

extern "C" void __identifier("?Rva004942B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual void reset() = 0;
	virtual void update() = 0;

private:
	void *m_name;
public:
	BFME_TABLE_BASE
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class Rva004948B0Resource;

class Rva004948B0OwnedSubsystem : public SubsystemInterface
{
public:
	BFME_TABLE_BASE
	Rva004948B0OwnedSubsystem( void *factory );
	virtual ~Rva004948B0OwnedSubsystem();
	BFME_TABLE_SLOT( init, Rva004948B0OwnedSubsystem, "?Rva004942B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( reset, Rva004948B0OwnedSubsystem, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( update, Rva004948B0OwnedSubsystem, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )

private:
	Rva004948B0Resource *m_resource;
	void *m_field0C;
	void *m_field10;
	void *m_field14;
	void *m_field18;
	void *m_field1C;
	unsigned char m_bits : 3;
	int m_field24;
	void *m_field28;
	void *m_field2C;
	void *m_factory;
	void *m_field34;
public:
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?resetNestedState@Rva00494640@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@Rva00494670@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?run@Rva004942C0Owner@@QAEXXZ" )
};

Rva004948B0OwnedSubsystem::Rva004948B0OwnedSubsystem( void *factory )
	: m_resource( 0 ), m_field1C( 0 ), m_bits( 0 ), m_field24( -1 ),
	m_field28( 0 ), m_field2C( 0 ), m_factory( factory ), m_field34( 0 )
{
	m_field0C = 0;
	m_field10 = 0;
	m_field14 = 0;
	m_field18 = 0;
}
