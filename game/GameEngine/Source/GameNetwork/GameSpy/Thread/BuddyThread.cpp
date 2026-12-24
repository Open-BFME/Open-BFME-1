// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/buddythread /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// FILE: BuddyThread.cpp //////////////////////////////////////////////////////
// GameSpy Presence & Messaging (Buddy) thread
// This thread communicates with GameSpy's buddy server
// and talks through a message queue with the rest of
// the game.
// Author: Matthew D. Campbell, June 2002

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "GameNetwork/GameSpy/BuddyThread.h"
#include "GameNetwork/GameSpy/PeerThread.h"
#include "GameNetwork/GameSpy/PersistentStorageThread.h"
#include "GameNetwork/GameSpy/ThreadUtils.h"

#include "Common/StackDump.h"

#include "mutex.h"
#include "thread.h"

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

//-------------------------------------------------------------------------

// The independently matched deque-pop TUs own these specializations at
// 0063C270 and0063C2D0.  Keep queue users from emitting competing copies.
namespace std {
template <> void deque<BuddyRequest>::pop_front();
template <> void deque<BuddyResponse>::pop_front();
}

typedef std::queue<BuddyRequest> RequestQueue;
typedef std::queue<BuddyResponse> ResponseQueue;
class BuddyThreadClass;

class GameSpyBuddyMessageQueue : public GameSpyBuddyMessageQueueInterface
{
public:
	virtual ~GameSpyBuddyMessageQueue();
	GameSpyBuddyMessageQueue();
	virtual void startThread( void );
	virtual void endThread( void );
	virtual Bool isThreadRunning( void );
	virtual Bool isConnected( void );
	virtual Bool isConnecting( void );

	virtual void addRequest( const BuddyRequest& req );
	virtual Bool getRequest( BuddyRequest& req );

	virtual void addResponse( const BuddyResponse& resp );
	virtual Bool getResponse( BuddyResponse& resp );

	virtual GPProfile getLocalProfileID( void );

	BuddyThreadClass* getThread( void );

private:
	MutexClass m_requestMutex;
	MutexClass m_responseMutex;
	RequestQueue m_requests;
	ResponseQueue m_responses;
	BuddyThreadClass *m_thread;
	MutexClass m_bfme_rva0063e080_mutex68;
	Int m_bfme_rva0063e080_word70;
};

// byte-exact reconstruction: game/GameEngine/Source/GameNetwork/GameSpy/Thread/GameResultsThread.cpp
// ?createNewMessageQueue@GameSpyBuddyMessageQueueInterface@@SAPAV1@XZ present-unmatched
GameSpyBuddyMessageQueueInterface* GameSpyBuddyMessageQueueInterface::createNewMessageQueue( void )
{
	return NEW GameSpyBuddyMessageQueue;
}

GameSpyBuddyMessageQueueInterface *TheGameSpyBuddyMessageQueue;
#define MESSAGE_QUEUE ((GameSpyBuddyMessageQueue *)TheGameSpyBuddyMessageQueue)

//-------------------------------------------------------------------------

class BuddyThreadClass : public ThreadClass
{

public:
	BuddyThreadClass() : ThreadClass() { m_isNewAccount = m_isdeleting = m_isConnecting = m_isConnected = false; m_profileID = 0; m_lastErrorCode = 0; }

	void Thread_Function();

	void errorCallback( GPConnection *con, GPErrorArg *arg );
	void messageCallback( GPConnection *con, GPRecvBuddyMessageArg *arg );
	void connectCallback( GPConnection *con, GPConnectResponseArg *arg );
	void requestCallback( GPConnection *con, GPRecvBuddyRequestArg *arg );
	void statusCallback( GPConnection *con, GPRecvBuddyStatusArg *arg );

	Bool isConnecting( void ) { return m_isConnecting; }
	Bool isConnected( void ) { return m_isConnected; }

	GPProfile getLocalProfileID( void ) { return m_profileID; }

private:
	Bool m_isNewAccount;
	Bool m_isConnecting;
	Bool m_isConnected;
	GPProfile m_profileID;
	Int m_lastErrorCode;
	Bool m_isdeleting;
	std::string m_nick, m_email, m_pass;
};

static enum CallbackType
{
	CALLBACK_CONNECT,
	CALLBACK_ERROR,
	CALLBACK_RECVMESSAGE,
	CALLBACK_RECVREQUEST,
	CALLBACK_RECVSTATUS,
	CALLBACK_MAX
};

void callbackWrapper( GPConnection *con, void *arg, void *param )
{
	CallbackType info = (CallbackType)(Int)param;
	BuddyThreadClass *thread = MESSAGE_QUEUE->getThread() ? MESSAGE_QUEUE->getThread() : NULL /*(TheGameSpyBuddyMessageQueue)?TheGameSpyBuddyMessageQueue->getThread():NULL*/;
	if (!thread)
		return;

	switch (info)
	{
		case CALLBACK_CONNECT:
			thread->connectCallback( con, (GPConnectResponseArg *)arg );
			break;
		case CALLBACK_ERROR:
			thread->errorCallback( con, (GPErrorArg *)arg );
			break;
		case CALLBACK_RECVMESSAGE:
			thread->messageCallback( con, (GPRecvBuddyMessageArg *)arg );
			break;
		case CALLBACK_RECVREQUEST:
			thread->requestCallback( con, (GPRecvBuddyRequestArg *)arg );
			break;
		case CALLBACK_RECVSTATUS:
			thread->statusCallback( con, (GPRecvBuddyStatusArg *)arg );
			break;
	}
}

//-------------------------------------------------------------------------

// byte-exact reconstruction: game/GameEngine/Source/GameNetwork/GameSpy/Thread/GameSpyBuddyMessageQueueCtorThunk.cpp
GameSpyBuddyMessageQueue::GameSpyBuddyMessageQueue()
{
	m_bfme_rva0063e080_word70 = 0;
	m_thread = NULL;
}

// The matched destructor is defined in GameResultsQueueDestructorThunk.cpp.

// GameSpyBuddyMessageQueue::startThread is defined once, byte-verified, in
// GameSpyBuddyMessageQueueStartThread.cpp (retail 0x0063C650).

// ?endThread@GameSpyBuddyMessageQueue@@UAEXXZ present-unmatched
void GameSpyBuddyMessageQueue::endThread( void )
{
	if (m_thread)
		delete m_thread;
	m_thread = NULL;
}

Bool GameSpyBuddyMessageQueue::isThreadRunning( void )
{
	return (m_thread) ? m_thread->Is_Running() : false;
}

// ?isConnected@GameSpyBuddyMessageQueue@@UAE_NXZ present-unmatched
Bool GameSpyBuddyMessageQueue::isConnected( void )
{
	return (m_thread) ? m_thread->isConnected() : false;
}

// ?isConnecting@GameSpyBuddyMessageQueue@@UAE_NXZ present-unmatched
Bool GameSpyBuddyMessageQueue::isConnecting( void )
{
	return (m_thread) ? m_thread->isConnecting() : false;
}

void GameSpyBuddyMessageQueue::addRequest( const BuddyRequest& req )
{
	MutexClass::LockClass m(m_requestMutex);
	if (m.Failed())
		return;

	m_requests.push(req);
}

Bool GameSpyBuddyMessageQueue::getRequest( BuddyRequest& req )
{
	MutexClass::LockClass m(m_requestMutex, 0);
	if (m.Failed())
		return false;

	if (m_requests.empty())
		return false;
	req = m_requests.front();
	m_requests.pop();
	return true;
}

void GameSpyBuddyMessageQueue::addResponse( const BuddyResponse& resp )
{
	MutexClass::LockClass m(m_responseMutex);
	if (m.Failed())
		return;

	m_responses.push(resp);
}

Bool GameSpyBuddyMessageQueue::getResponse( BuddyResponse& resp )
{
	MutexClass::LockClass m(m_responseMutex, 0);
	if (m.Failed())
		return false;

	if (m_responses.empty())
		return false;
	resp = m_responses.front();
	m_responses.pop();
	return true;
}

// ?getThread@GameSpyBuddyMessageQueue@@QAEPAVBuddyThreadClass@@XZ present-unmatched
BuddyThreadClass* GameSpyBuddyMessageQueue::getThread( void )
{
	return m_thread;
}

// byte-exact reconstruction: game/GameEngine/Source/GameNetwork/GameSpy/Thread/BuddyGetLocalProfileIDThunk.cpp
// ?getLocalProfileID@GameSpyBuddyMessageQueue@@UAEHXZ present-unmatched
GPProfile GameSpyBuddyMessageQueue::getLocalProfileID( void )
{
	return (m_thread) ? m_thread->getLocalProfileID() : 0;
}

//-------------------------------------------------------------------------

// ?Thread_Function@BuddyThreadClass@@UAEXXZ: retail body 0x0063EB00 is
// BuddyThreadClassThreadFunction.cpp; the Zero Hour body here was a second,
// non-retail strong definition (link queue #83).
// Its string == const char* comparison was the only user of this STLport
// instantiation (row 0x0063B2A0), so instantiate it explicitly.
template bool _STLP_CALL _STL::operator==(const _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > &, const char *);

// byte-exact reconstruction: game/GameEngine/Source/Common/RTS/BuddyThreadClassErrorCallbackThunk.cpp
// ?errorCallback@BuddyThreadClass@@QAEXPAVGPConnection@@PAUGPErrorArg@@@Z: retail body 0x0000BEE2 lives in game/GameEngine/Source/GameNetwork/GameSpy/Thread/BuddyThreadClassErrorCallbackThunk.cpp; the Zero Hour body here was a second strong definition.

static void getNickForMessage( GPConnection *con, GPGetInfoResponseArg *arg, void *param )
{
	BuddyResponse *resp = (BuddyResponse *)param;
	strcpy(resp->arg.message.nick, arg->nick);
}

// byte-exact reconstruction: game/GameEngine/Source/GameNetwork/GameSpy/Thread/BuddyThreadCallbacks.cpp
// ?messageCallback@BuddyThreadClass@@QAEXPAVGPConnection@@PAUGPRecvBuddyMessageArg@@@Z: retail body 0x0063C910 lives in game/GameEngine/Source/GameNetwork/GameSpy/Thread/BuddyThreadCallbacks.cpp; the Zero Hour body here was a second strong definition.

// byte-exact reconstruction: game/GameEngine/Source/GameNetwork/GameSpy/Thread/BuddyThreadConnectCallback.cpp
// ?connectCallback@BuddyThreadClass@@QAEXPAVGPConnection@@PAUGPConnectResponseArg@@@Z: retail body 0x000314AD lives in game/GameEngine/Source/GameNetwork/GameSpy/Thread/BuddyThreadClassConnectCallbackThunk.cpp; the Zero Hour body here was a second strong definition.

// -----------------------

static void getInfoResponseForRequest( GPConnection *con, GPGetInfoResponseArg *arg, void *param )
{
	BuddyResponse *resp = (BuddyResponse *)param;
	resp->profile = arg->profile;
	strcpy(resp->arg.request.nick, arg->nick);
	strcpy(resp->arg.request.email, arg->email);
	strcpy(resp->arg.request.countrycode, arg->countrycode);
}

// -----------------------

static void getInfoResponseForStatus(GPConnection * connection, GPGetInfoResponseArg * arg, void * param)
{
	BuddyResponse *resp = (BuddyResponse *)param;
	resp->profile = arg->profile;
	strcpy(resp->arg.status.nick, arg->nick);
	strcpy(resp->arg.status.email, arg->email);
	strcpy(resp->arg.status.countrycode, arg->countrycode);
}

// The retail status callback is defined in BuddyThreadCallbacks.cpp.

//-------------------------------------------------------------------------

