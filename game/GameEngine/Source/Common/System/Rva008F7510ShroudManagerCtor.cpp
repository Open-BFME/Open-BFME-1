// Fuzzy twin (tools/fuzzy_twin_scan.py) of CollisionManagerConstructor.cpp: retail
// 0x008F7510 is the same SubsystemInterface+Snapshot constructor shape whose only
// work is `m_data = new Impl` -- here the 0x70-byte object whose constructor is
// the matched ??0ShroudManagerImpl@@QAE@XZ, so this is the shroud
// manager subsystem; its class name is not otherwise recovered.
// cl: /DNDEBUG /MD /EHsc

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?invoke@Rva008F7360@@QAEXXZ")() throw(...);
extern "C" void __identifier("?reset@FunctionLexicon@@UAEXXZ")() throw(...);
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

class ShroudManagerImpl
{
public:
	ShroudManagerImpl();

private:
	unsigned char m_data[0x70];
};

extern "C" void __identifier("?Rva008F75B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?forward@Rva008F7340Forward@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeDescribe@Gen_008F7650@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva008F75C0Named@@QBEPBDXZ")() throw(...);
class Rva008F7510ShroudManager : public SubsystemInterface, public Snapshot
{
public:
	Rva008F7510ShroudManager();
	virtual ~Rva008F7510ShroudManager();
	virtual void init()
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier("?forward@Rva008F7340Forward@@QAEXXZ");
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
		call.symbol = &__identifier("?Rva008F75B0Noop@@YAXXZ");
		(reinterpret_cast<Body &>(static_cast<Snapshot &>(*this)).*call.member)(xfer);
	}
	virtual void xfer(void *xfer)
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(void *); } call;
		call.symbol = &__identifier("?name@Rva008F75C0Named@@QBEPBDXZ");
		(reinterpret_cast<Body &>(static_cast<Snapshot &>(*this)).*call.member)(xfer);
	}
	virtual void loadPostProcess()
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier("?bfmeDescribe@Gen_008F7650@@QAEXPAVBfmeFlagTarget@@@Z");
		(reinterpret_cast<Body &>(static_cast<Snapshot &>(*this)).*call.member)();
	}

private:
	ShroudManagerImpl *m_data;
public:
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@FunctionLexicon@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?invoke@Rva008F7360@@QAEXXZ" )
};

Rva008F7510ShroudManager::Rva008F7510ShroudManager()
{
	m_data = new ShroudManagerImpl;
}
