// cl: /DNDEBUG /MD /EHsc
// Open-BFME7: the destructor at 0x00641C60 (237 B) of the BFME game-results
// queue (the SubsystemInterface-derived object GameResultsThread.cpp's
// GameResultsQueue stands for; retail keeps a lock pointer holder at +0x7C a
// network backend pointer at +0x70 a GameResultsCounter at +0x74 the response
// and request deques at +0x40 / +0x18 and two counters at +0x10 / +8).  The
// body releases the lock through the holder (delete then null) and closes
// and deletes the backend (virtual deleting destructor nulling the pointer
// inside the branch); the members then unwind in reverse (the lock holder's inline
// destructor first) then the inline empty GameResultsInterface destructor
// stores its vtable before the out-of-line SubsystemInterface destructor.
// Member types are opaque address-derived shells with out-of-line
// destructors.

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
	virtual ~SubsystemInterface();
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

class GameResultsInterface : public SubsystemInterface
{
public:
	virtual ~GameResultsInterface() {}
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
};

class GameResultsCounter
{
public:
	~GameResultsCounter();

private:
	char m_body[ 8 ];
};

class MutexClass
{
public:
	class LockClass
	{
	public:
		~LockClass();

	private:
		char m_body[ 4 ];
	};
};

struct Rva006418E0RequestDeque
{
	~Rva006418E0RequestDeque();
	char m_body[ 0x28 ];
};

struct Rva00641A30ResponseDeque
{
	~Rva00641A30ResponseDeque();
	char m_body[ 0x28 ];
};

class ThreadClass
{
public:
    virtual ~ThreadClass();
    void Stop();
private:
    unsigned char m_storage04[0x4c];
};

struct Rva00641C60LockHolder
{
	~Rva00641C60LockHolder()
	{
		if( m_lock )
			delete m_lock;
	}
	void release( void )
	{
		if( m_lock )
			delete m_lock;
		m_lock = 0;
	}

	MutexClass::LockClass *m_lock;
};

class Rva00641C60Queue : public GameResultsInterface
{
public:
	virtual ~Rva00641C60Queue();

private:
	char m_unreconstructed04[ 4 ];
	GameResultsCounter m_counter08;
	GameResultsCounter m_counter10;
	Rva006418E0RequestDeque m_requests;
	Rva00641A30ResponseDeque m_responses;
	char m_unreconstructed68[ 8 ];
	ThreadClass *m_backend;
	GameResultsCounter m_counter74;
	Rva00641C60LockHolder m_lockHolder;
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

// ??1Rva00641C60Queue@@UAE@XZ
Rva00641C60Queue::~Rva00641C60Queue()
{
	m_lockHolder.release();
	if( m_backend )
	{
		m_backend->Stop();
		delete m_backend;
		m_backend = 0;
	}
}
