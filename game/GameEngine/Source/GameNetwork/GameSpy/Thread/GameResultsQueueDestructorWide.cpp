// cl: /DNDEBUG /MD /EHsc
// Near-twin of GameResultsQueue::~GameResultsQueue (0x0063D0F0, 225B,
// game/GameEngine/Source/Common/GameResultsQueueDestructorThunk.cpp) at
// 0x0064C710 (225B). Byte-identical except: the request/response queue
// members' destructors resolve to a different pair of retail ILT thunks
// (0x00014DD0 / 0x00049684), and m_worker carries four extra bytes of
// unmodelled trailing storage before m_counters/m_aux, which shifts those
// two members' offsets from 0x68/0x70 to 0x6c/0x74. Fresh tags per
// NEAR-TWIN policy; identity of the owning class is NOT recovered.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?startThread@GameSpyPeerMessageQueue@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?shutdown@Rva00644950@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?isThreadRunning@GameSpyPeerMessageQueue@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00642C80@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00642CA0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?addRequest@GameSpyPeerMessageQueue@@UAEXABVPeerRequest@@@Z" )() throw( ... );
extern "C" void __identifier( "?getRequest@GameSpyPeerMessageQueue@@UAE_NAAVPeerRequest@@@Z" )() throw( ... );
extern "C" void __identifier( "?addResponse@GameSpyPeerMessageQueue@@UAEXABVPeerResponse@@@Z" )() throw( ... );
extern "C" void __identifier( "?getResponse@GameSpyPeerMessageQueue@@UAE_NAAVPeerResponse@@@Z" )() throw( ... );
extern "C" void __identifier( "?getSerialAuthResult@GameSpyPeerMessageQueue@@UAE?AW4SerialAuthResult@@XZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameSpy/GameResultsThread.h
class GameResultsInterfaceWide
{
public:
	virtual ~GameResultsInterfaceWide() {}
public:
	BFME_TABLE_BASE
	virtual void gameResultsInterfaceWideSlot01() = 0;
	virtual void gameResultsInterfaceWideSlot02() = 0;
	virtual void gameResultsInterfaceWideSlot03() = 0;
	virtual void gameResultsInterfaceWideSlot04() = 0;
	virtual void gameResultsInterfaceWideSlot05() = 0;
	virtual void gameResultsInterfaceWideSlot06() = 0;
	virtual void gameResultsInterfaceWideSlot07() = 0;
	virtual void gameResultsInterfaceWideSlot08() = 0;
	virtual void gameResultsInterfaceWideSlot09() = 0;
	virtual void gameResultsInterfaceWideSlot10() = 0;
};

class GameResultsMutexWide { public: ~GameResultsMutexWide(); private: void *m_data[2]; };
class GameResultsCounterWide { public: ~GameResultsCounterWide(); private: void *m_data[2]; };

// Out-of-line dtors pinned directly to the retail ILT thunk stubs
// (0x00014DD0 / 0x00049684), matching how the twin pins its own
// GameResultsRequestQueue/GameResultsResponseQueue destructors to their ILTs
// rather than to the underlying deque bodies.
class GameResultsRequestQueueWide { public: ~GameResultsRequestQueueWide(); private: unsigned char m_data[0x28]; };
class GameResultsResponseQueueWide { public: ~GameResultsResponseQueueWide(); private: unsigned char m_data[0x28]; };

class GameResultsThreadAuxWide
{
public:
	~GameResultsThreadAuxWide();
};

class GameResultsThreadAuxHolderWide
{
public:
	~GameResultsThreadAuxHolderWide() { delete m_ptr; }
	GameResultsThreadAuxWide *get() const { return m_ptr; }
	void clear() { m_ptr = 0; }

private:
	GameResultsThreadAuxWide *m_ptr;
};

class GameResultsThreadWide
{
public:
	virtual ~GameResultsThreadWide();
	void shutdown();
};

class GameResultsQueueWide : public GameResultsInterfaceWide
{
public:
	virtual ~GameResultsQueueWide();

private:
	GameResultsMutexWide m_requestMutex;
	GameResultsMutexWide m_responseMutex;
	GameResultsResponseQueueWide m_requests;
	GameResultsRequestQueueWide m_responses;
	GameResultsThreadWide *m_worker;
	unsigned int m_unmodelled;
	GameResultsCounterWide m_counters;
	GameResultsThreadAuxHolderWide m_aux;
public:
	BFME_TABLE_SLOT( gameResultsInterfaceWideSlot01, GameResultsInterfaceWide, "?startThread@GameSpyPeerMessageQueue@@UAEXXZ" )
	BFME_TABLE_SLOT( gameResultsInterfaceWideSlot02, GameResultsInterfaceWide, "?shutdown@Rva00644950@@QAEXXZ" )
	BFME_TABLE_SLOT( gameResultsInterfaceWideSlot03, GameResultsInterfaceWide, "?isThreadRunning@GameSpyPeerMessageQueue@@UAE_NXZ" )
	BFME_TABLE_SLOT( gameResultsInterfaceWideSlot04, GameResultsInterfaceWide, "?get@Rva00642C80@@QAE_NXZ" )
	BFME_TABLE_SLOT( gameResultsInterfaceWideSlot05, GameResultsInterfaceWide, "?get@Rva00642CA0@@QAE_NXZ" )
	BFME_TABLE_SLOT( gameResultsInterfaceWideSlot06, GameResultsInterfaceWide, "?addRequest@GameSpyPeerMessageQueue@@UAEXABVPeerRequest@@@Z" )
	BFME_TABLE_SLOT( gameResultsInterfaceWideSlot07, GameResultsInterfaceWide, "?getRequest@GameSpyPeerMessageQueue@@UAE_NAAVPeerRequest@@@Z" )
	BFME_TABLE_SLOT( gameResultsInterfaceWideSlot08, GameResultsInterfaceWide, "?addResponse@GameSpyPeerMessageQueue@@UAEXABVPeerResponse@@@Z" )
	BFME_TABLE_SLOT( gameResultsInterfaceWideSlot09, GameResultsInterfaceWide, "?getResponse@GameSpyPeerMessageQueue@@UAE_NAAVPeerResponse@@@Z" )
	BFME_TABLE_SLOT( gameResultsInterfaceWideSlot10, GameResultsInterfaceWide, "?getSerialAuthResult@GameSpyPeerMessageQueue@@UAE?AW4SerialAuthResult@@XZ" )
};

GameResultsQueueWide::~GameResultsQueueWide()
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
#pragma comment(linker, "/alternatename:??1GameResultsThreadAuxWide@@QAE@XZ=??1LockClass@MutexClass@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1GameResultsMutexWide@@QAE@XZ=??1GameResultsCounter@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1GameResultsResponseQueueWide@@QAE@XZ=??1?$deque@UGen_t_0064bfc0_p12cd@@V?$allocator@UGen_t_0064bfc0_p12cd@@@_STL@@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1GameResultsRequestQueueWide@@QAE@XZ=??1?$deque@UGen_t_0064c110_p12cd@@V?$allocator@UGen_t_0064c110_p12cd@@@_STL@@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1GameResultsCounterWide@@QAE@XZ=??1GameResultsCounter@@QAE@XZ")
#pragma comment(linker, "/alternatename:?shutdown@GameResultsThreadWide@@QAEXXZ=?Stop@ThreadClass@@QAEXXZ")
