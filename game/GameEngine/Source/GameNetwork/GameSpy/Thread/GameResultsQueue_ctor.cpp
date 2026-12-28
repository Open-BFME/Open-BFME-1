// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// The 0x01119380 vtable, the 0x00641C60 destructor, the 0x006426E0 factory,
// and the 0x00642060 and 0x006420A0 queue constructors identify this object as
// the BFME game-results queue. The class keeps this constructor beside the
// matching destructor because GameResultsThread.cpp models a different queue
// layout from the one at 0x00642300.

#include <queue>

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00641DA0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?addRequest@GameResultsQueue@@UAEXABVGameResultsRequest@@@Z")() throw(...);
extern "C" void __identifier("?addResponse@GameResultsQueue@@UAEXABVGameResultsResponse@@@Z")() throw(...);
extern "C" void __identifier("?areGameResultsBeingSent@GameResultsQueue@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?areThreadsRunning@GameResultsQueue@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?b_00641d90@@YAXXZ")() throw(...);
extern "C" void __identifier("?b_00641db0@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeStartTF@BfmeHostTF@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getRequest@GameResultsQueue@@UAE_NAAVGameResultsRequest@@@Z")() throw(...);
extern "C" void __identifier("?getResponse@GameResultsQueue@@UAE_NAAVGameResultsResponse@@@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?shutdown@Rva006407D0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

class SubsystemInterface
{
public:
	SubsystemInterface();
	// Declared, not defined: retail's ??1SubsystemInterface@@UAE@XZ is a
	// 14-byte body owned by Common/System/SubsystemInterface.cpp (row
	// 0x009A1A40).  An inline empty body here emitted a second 5-byte
	// definition under the same name (link census dup_one_wrong lists this
	// object as the WRONG definer), so this TU only names it for its vtable.
	virtual ~SubsystemInterface();

private:
	int m_name;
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

class MutexClass
{
	void *handle;
	unsigned locked;

public:
	MutexClass(const char *name = 0);
	~MutexClass();
};

struct Rva00642060Element
{
	char m_body[32];
};

struct Rva006420A0Element
{
	char m_body[16];
};

class GameResultsQueue
{
public:
	virtual void startThreads();
};

class GameResultsLock
{
public:
	virtual ~GameResultsLock() {}
};

class GameResultsTail
{
public:
	GameResultsTail() : m_lock(0) {}
	~GameResultsTail()
	{
		if (m_lock)
			delete m_lock;
	}

	GameResultsLock *m_lock;
};

class Rva00641C60Queue : public SubsystemInterface
{
public:
	Rva00641C60Queue();
	virtual ~Rva00641C60Queue() {}

private:
	MutexClass m_requestMutex;
	MutexClass m_responseMutex;
	_STL::queue<Rva00642060Element> m_requests;
	_STL::queue<Rva006420A0Element> m_responses;
	int m_requestCount;
	int m_responseCount;
	void *m_workerThread;
	MutexClass m_bfmeHoleThirdMutex;
	GameResultsTail m_bfmeHoleTailWord;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?b_00641d90@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?Rva00641DA0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?b_00641db0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot09, SubsystemInterface, "?bfmeStartTF@BfmeHostTF@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot10, SubsystemInterface, "?shutdown@Rva006407D0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot11, SubsystemInterface, "?areThreadsRunning@GameResultsQueue@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot12, SubsystemInterface, "?addRequest@GameResultsQueue@@UAEXABVGameResultsRequest@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, SubsystemInterface, "?getRequest@GameResultsQueue@@UAE_NAAVGameResultsRequest@@@Z" )
	BFME_TABLE_SLOT( tableSlot14, SubsystemInterface, "?addResponse@GameResultsQueue@@UAEXABVGameResultsResponse@@@Z" )
	BFME_TABLE_SLOT( tableSlot15, SubsystemInterface, "?getResponse@GameResultsQueue@@UAE_NAAVGameResultsResponse@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, SubsystemInterface, "?areGameResultsBeingSent@GameResultsQueue@@UAE_NXZ" )
};

// ??0Rva00641C60Queue@@QAE@XZ
Rva00641C60Queue::Rva00641C60Queue()
	: m_requestMutex(0), m_responseMutex(0), m_requestCount(0), m_responseCount(0), m_bfmeHoleThirdMutex(0)
{
	m_workerThread = 0;
	reinterpret_cast<GameResultsQueue *>(this)->GameResultsQueue::startThreads();
}
