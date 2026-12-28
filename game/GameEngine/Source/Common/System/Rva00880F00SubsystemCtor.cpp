// Fuzzy twin (tools/fuzzy_twin_scan.py) of CollisionManagerConstructor.cpp: retail
// 0x00880F00 is the same SubsystemInterface+Snapshot constructor shape whose only
// work is `m_data = new Impl` -- here a 0x30-byte object whose constructor is the
// matched ??0Gen_008812D0@@QAE@XZ (Bfme5SeventySix.cpp). The subsystem's own
// identity is not recovered, so it keeps an address-derived name.
// cl: /DNDEBUG /MD /EHsc

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?invoke@Rva00880E00@@QAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva00880DF0@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	virtual ~Snapshot();
	virtual void crc(void *xfer) = 0;
	virtual void xfer(void *xfer) = 0;
	virtual void loadPostProcess() = 0;
};

class Gen_008812D0
{
public:
	Gen_008812D0();

private:
	unsigned char m_data[0x30];
};

extern "C" void __identifier("?Rva00880FA0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeResetGrid@BfmeTaintManager@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeDescribe@Gen_00881040@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00880FB0Named@@QBEPBDXZ")() throw(...);
class Rva00880F00Subsystem : public SubsystemInterface, public Snapshot
{
public:
	Rva00880F00Subsystem();
	virtual ~Rva00880F00Subsystem();
	virtual void init()
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier("?bfmeResetGrid@BfmeTaintManager@@QAEXXZ");
		(reinterpret_cast<Body &>(static_cast<SubsystemInterface &>(*this)).*call.member)();
	}
	virtual void reset()
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ");
		(reinterpret_cast<Body &>(static_cast<SubsystemInterface &>(*this)).*call.member)();
	}
	virtual void update()
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ");
		(reinterpret_cast<Body &>(static_cast<SubsystemInterface &>(*this)).*call.member)();
	}
	virtual void crc(void *xfer)
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(void *); } call;
		call.symbol = &__identifier("?Rva00880FA0Noop@@YAXXZ");
		(reinterpret_cast<Body &>(static_cast<Snapshot &>(*this)).*call.member)(xfer);
	}
	virtual void xfer(void *xfer)
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(void *); } call;
		call.symbol = &__identifier("?name@Rva00880FB0Named@@QBEPBDXZ");
		(reinterpret_cast<Body &>(static_cast<Snapshot &>(*this)).*call.member)(xfer);
	}
	virtual void loadPostProcess()
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier("?bfmeDescribe@Gen_00881040@@QAEXPAVBfmeFlagTarget@@@Z");
		(reinterpret_cast<Body &>(static_cast<Snapshot &>(*this)).*call.member)();
	}

private:
	Gen_008812D0 *m_data;
public:
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?method@Rva00880DF0@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?invoke@Rva00880E00@@QAEXXZ" )
};

Rva00880F00Subsystem::Rva00880F00Subsystem()
{
	m_data = new Gen_008812D0;
}
