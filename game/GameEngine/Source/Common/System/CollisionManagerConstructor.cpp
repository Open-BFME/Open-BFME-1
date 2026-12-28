// cl: /DNDEBUG /MD /EHsc

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva009A2550Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@CollisionManager@@UAEXXZ")() throw(...);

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

class Rva009A45A0CollisionData
{
public:
	Rva009A45A0CollisionData();

private:
	unsigned char m_data[0xc070];
};

extern "C" void __identifier("?Rva009A2660Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva009A2540Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeDescribe@Gen_009A2700@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?name@Rva009A2670Named@@QBEPBDXZ")() throw(...);
class CollisionManager : public SubsystemInterface, public Snapshot
{
public:
	CollisionManager();
	virtual ~CollisionManager();
	virtual void init()
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier("?Rva009A2540Noop@@YAXXZ");
		(reinterpret_cast<Body &>(static_cast<SubsystemInterface &>(*this)).*call.member)();
	}
	virtual void reset()
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ");
		(reinterpret_cast<Body &>(static_cast<SubsystemInterface &>(*this)).*call.member)();
	}
	virtual void update();
	virtual void crc(void *xfer)
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(void *); } call;
		call.symbol = &__identifier("?Rva009A2660Noop@@YAXXZ");
		(reinterpret_cast<Body &>(static_cast<Snapshot &>(*this)).*call.member)(xfer);
	}
	virtual void xfer(void *xfer)
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(void *); } call;
		call.symbol = &__identifier("?name@Rva009A2670Named@@QBEPBDXZ");
		(reinterpret_cast<Body &>(static_cast<Snapshot &>(*this)).*call.member)(xfer);
	}
	virtual void loadPostProcess()
	{
		struct Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier("?bfmeDescribe@Gen_009A2700@@QAEXPAVBfmeFlagTarget@@@Z");
		(reinterpret_cast<Body &>(static_cast<Snapshot &>(*this)).*call.member)();
	}

private:
	Rva009A45A0CollisionData *m_data;
public:
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?Rva009A2550Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@CollisionManager@@UAEXXZ" )
};

CollisionManager::CollisionManager()
{
	m_data = new Rva009A45A0CollisionData;
}
