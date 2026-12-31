// cl: /DNDEBUG /DWIN32 /MD /EHsc

// The base destructor this body chains to at the end is the one at 0x009A1A40,
// which is ??1SubsystemInterface@@UAE@XZ; SubsystemInterface is vptr + m_name,
// eight bytes, so the owned resource pointer stays at +0x08.
// Retail ??_7Rva004948B0OwnedSubsystem@@6B@ (VA 0x010FA1CC, 9 slots):
//   0: 0x004949F0 (??_GGen_dtor_004949f0@@UAEPAXI@Z)
//   1: 0x004942B0 (?Rva004942B0Noop@@YAXXZ)
//   2: 0x009A1A50 (?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ)
//   3: 0x00067930 (?postProcessLoad@SubsystemInterface@@UAEXXZ)
//   4: 0x00494640 (?resetNestedState@Rva00494640@@QAEXXZ)
//   5: 0x00494670 (?update@Rva00494670@@QAEXXZ)
//   6: 0x00067940 (?rva00067940@SubsystemInterface@@UAE_NH@Z)
//   7: 0x004942C0 (?run@Rva004942C0Owner@@QAEXXZ)
//   8: 0x009A16D0 (?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z)
#include "../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?Rva004942B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?resetNestedState@Rva00494640@@QAEXXZ")() throw(...);
extern "C" void __identifier("?update@Rva00494670@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?run@Rva004942C0Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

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

class Rva004948B0Resource
{
public:
	virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
	virtual void f4(); virtual void f5(); virtual void f6();
	virtual void release(void);
};

class Rva004948B0OwnedSubsystem : public SubsystemInterface
{
public:
	BFME_TABLE_BASE
	virtual ~Rva004948B0OwnedSubsystem();
	BFME_TABLE_SLOT( init, Rva004948B0OwnedSubsystem, "?Rva004942B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( reset, Rva004948B0OwnedSubsystem, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( update, Rva004948B0OwnedSubsystem, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
private:
	Rva004948B0Resource *m_resource;
	unsigned char m_padding[0x14];
	unsigned char m_flags;
public:
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?resetNestedState@Rva00494640@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@Rva00494670@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?run@Rva004942C0Owner@@QAEXXZ" )
};

Rva004948B0OwnedSubsystem::~Rva004948B0OwnedSubsystem()
{
	if (m_resource)
		m_resource->release();
	m_resource = 0;
	m_flags &= 0xfc;
}
