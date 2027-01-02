// cl: /DNDEBUG /MD /EHsc
// Address-derived owner and state names do not assert the original C++ spelling.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?invoke@Rva009F2630@@QAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_009F28B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva009F2620@@UAEXXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?Rva009F27E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva009F27F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeDescribe@Gen_009F2880@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
private:
	void *m_name;
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class Xfer;

class Snapshot
{
public:
	virtual ~Snapshot() {}
	BFME_TABLE_BASE
	virtual void crc() = 0;
	virtual void xfer() = 0;
	virtual void loadPostProcess() = 0;
};

class __declspec(novtable) Gen_dtor_009f2600
{
public:
	virtual ~Gen_dtor_009f2600();
};

class Rva009F2730OwnedState
{
public:
	~Rva009F2730OwnedState()
	{
		((Gen_dtor_009f2600 *)this)->Gen_dtor_009f2600::~Gen_dtor_009f2600();
	}
private:
	unsigned char m_storage[0xF4];
};

class Rva009F2730Owner : public SubsystemInterface, public Snapshot
{
public:
	virtual ~Rva009F2730Owner();
private:
	Rva009F2730OwnedState *m_ownedState;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?m@Gen_009F28B0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?method@Rva009F2620@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?invoke@Rva009F2630@@QAEXXZ" )
	BFME_TABLE_SLOT( crc, Snapshot, "?Rva009F27E0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( xfer, Snapshot, "?name@Rva009F27F0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( loadPostProcess, Snapshot, "?bfmeDescribe@Gen_009F2880@@QAEXPAVBfmeFlagTarget@@@Z" )
};

Rva009F2730Owner::~Rva009F2730Owner()
{
	delete m_ownedState;
}
