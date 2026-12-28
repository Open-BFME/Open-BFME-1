// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
#include <list>

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeGoDSV@BfmeThingDSV@@QAEXXZ")() throw(...);
extern "C" void __identifier("?reset@AI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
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
	unsigned char padding[4];
public:
	BFME_TABLE_BASE
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

extern "C" const void *bfmeVftSnapshot[];
#pragma comment(linker, "/alternatename:_bfmeVftSnapshot=??_7Snapshot@@6B@")

class Snapshot
{
public:
	Snapshot()
	{
		*(volatile unsigned int *)this = (unsigned int)bfmeVftSnapshot;
	}
	virtual ~Snapshot() {}
	virtual void crcStandIn() {}
	virtual void xferStandIn() {}
	virtual void loadPostProcessStandIn() {}
};

class TAiData
{
public:
	TAiData();
	char padding[0xfc];
};

class Pathfinder
{
public:
	Pathfinder();
	char padding[0x24f20];
};

#pragma comment(linker, "/alternatename:??0Pathfinder@@QAE@XZ=?j_0000df12@@YAXXZ")

class AI : public SubsystemInterface, public Snapshot
{
public:
	AI();
	virtual void initStandIn() {}
	virtual void resetStandIn() {}
	virtual void updateStandIn() {}

private:
	Pathfinder *m_pathfinder;
	_STL::list<void *> m_groupList;
	TAiData *m_aiData;
	int m_nextGroupID;
	int m_nextFormationID;
public:
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@AI@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?bfmeGoDSV@BfmeThingDSV@@QAEXXZ" )
};

AI::AI() :
	m_nextGroupID(0),
	m_nextFormationID(0)
{
	m_aiData = new TAiData;
	m_pathfinder = new Pathfinder;
}
