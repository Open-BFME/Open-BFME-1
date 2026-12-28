// cl: /DNDEBUG /MD /EHsc
// GameSpyBuddyMessageQueue's destructor (0x0063D0F0) and the two deleting
// destructors: its own (0x0063E170, slot 0 of its table 0x01118E70) and its
// interface's (0x0063A700, slot 0 of the base table 0x01118E04).

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?startThread@GameSpyBuddyMessageQueue@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?shutdown@Rva0063B750@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?isThreadRunning@GameSpyBuddyMessageQueue@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0063A850@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0063A870@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?addRequest@GameSpyBuddyMessageQueue@@UAEXABVBuddyRequest@@@Z" )() throw( ... );
extern "C" void __identifier( "?getRequest@GameSpyBuddyMessageQueue@@UAE_NAAVBuddyRequest@@@Z" )() throw( ... );
extern "C" void __identifier( "?addResponse@GameSpyBuddyMessageQueue@@UAEXABVBuddyResponse@@@Z" )() throw( ... );
extern "C" void __identifier( "?getResponse@GameSpyBuddyMessageQueue@@UAE_NAAVBuddyResponse@@@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0063A8A0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0063B040@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0063B060@@QBEPBDXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameSpy/BuddyThread.h
class GameSpyBuddyMessageQueueInterface
{
public:
	virtual ~GameSpyBuddyMessageQueueInterface() {}
public:
	BFME_TABLE_BASE
	virtual void gameSpyBuddyMessageQueueInterfaceSlot01() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot02() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot03() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot04() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot05() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot06() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot07() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot08() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot09() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot10() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot11() = 0;
	virtual void gameSpyBuddyMessageQueueInterfaceSlot12() = 0;
};

class GameResultsMutex { public: ~GameResultsMutex(); private: void *m_data[2]; };
class GameResultsRequestQueue { public: ~GameResultsRequestQueue(); private: unsigned char m_data[0x28]; };
class GameResultsResponseQueue { public: ~GameResultsResponseQueue(); private: unsigned char m_data[0x28]; };
class GameResultsCounter { public: ~GameResultsCounter(); private: void *m_data[2]; };

class GameResultsThreadAux
{
public:
	~GameResultsThreadAux();
};

class GameResultsThreadAuxHolder
{
public:
	~GameResultsThreadAuxHolder() { delete m_ptr; }
	GameResultsThreadAux *get() const { return m_ptr; }
	void clear() { m_ptr = 0; }

private:
	GameResultsThreadAux *m_ptr;
};

class GameResultsThread
{
public:
	virtual ~GameResultsThread();
	void shutdown();
};

class GameSpyBuddyMessageQueue : public GameSpyBuddyMessageQueueInterface
{
public:
	virtual ~GameSpyBuddyMessageQueue();

private:
	GameResultsMutex m_requestMutex;
	GameResultsMutex m_responseMutex;
	GameResultsRequestQueue m_requests;
	GameResultsResponseQueue m_responses;
	GameResultsThread *m_worker;
	GameResultsCounter m_counters;
	GameResultsThreadAuxHolder m_aux;
public:
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot01, GameSpyBuddyMessageQueueInterface, "?startThread@GameSpyBuddyMessageQueue@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot02, GameSpyBuddyMessageQueueInterface, "?shutdown@Rva0063B750@@QAEXXZ" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot03, GameSpyBuddyMessageQueueInterface, "?isThreadRunning@GameSpyBuddyMessageQueue@@UAE_NXZ" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot04, GameSpyBuddyMessageQueueInterface, "?get@Rva0063A850@@QAE_NXZ" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot05, GameSpyBuddyMessageQueueInterface, "?get@Rva0063A870@@QAE_NXZ" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot06, GameSpyBuddyMessageQueueInterface, "?addRequest@GameSpyBuddyMessageQueue@@UAEXABVBuddyRequest@@@Z" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot07, GameSpyBuddyMessageQueueInterface, "?getRequest@GameSpyBuddyMessageQueue@@UAE_NAAVBuddyRequest@@@Z" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot08, GameSpyBuddyMessageQueueInterface, "?addResponse@GameSpyBuddyMessageQueue@@UAEXABVBuddyResponse@@@Z" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot09, GameSpyBuddyMessageQueueInterface, "?getResponse@GameSpyBuddyMessageQueue@@UAE_NAAVBuddyResponse@@@Z" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot10, GameSpyBuddyMessageQueueInterface, "?get@Rva0063A8A0@@QAEHXZ" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot11, GameSpyBuddyMessageQueueInterface, "?get@Rva0063B040@@QBEPBDXZ" )
	BFME_TABLE_SLOT( gameSpyBuddyMessageQueueInterfaceSlot12, GameSpyBuddyMessageQueueInterface, "?get@Rva0063B060@@QBEPBDXZ" )
};

GameSpyBuddyMessageQueue::~GameSpyBuddyMessageQueue()
{
	if (m_worker)
	{
		delete m_aux.get();
		m_aux.clear();
		// Preserve the thread-owner clear before reloading the worker.
		_ReadWriteBarrier();
		m_worker->shutdown();
		delete m_worker;
	}
	m_worker = 0;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??1GameResultsThreadAux@@QAE@XZ=??1LockClass@MutexClass@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1GameResultsMutex@@QAE@XZ=??1GameResultsCounter@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1GameResultsRequestQueue@@QAE@XZ=??1?$deque@UGen_t_0063cba0_p16pod@@V?$allocator@UGen_t_0063cba0_p16pod@@@_STL@@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1GameResultsResponseQueue@@QAE@XZ=??1?$deque@UGen_t_0063cc90_p16pod@@V?$allocator@UGen_t_0063cc90_p16pod@@@_STL@@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:?shutdown@GameResultsThread@@QAEXXZ=?Stop@ThreadClass@@QAEXXZ")
