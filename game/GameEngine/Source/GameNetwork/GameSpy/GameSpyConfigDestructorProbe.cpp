// cl: /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// BFME GameSpyConfig layout probe for the 0x00629F90 destructor body.

#include <list>
#include <set>
#include <vector>

#include "ascii_string.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getPingServers@GameSpyConfig@@UAE?AV?$list@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00629DF0Body@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00629E00Body@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00629E10Body@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00629E20Body@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?getQMMaps@GameSpyConfig@@UAE?AV?$list@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00629E30Body@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00629E40Body@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?setObjectTimestamp@BuildListInfo@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?getPointsForRank@GameSpyConfig@@UAEHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1108A@BfmeW1108@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?getManglerLocation@GameSpyConfig@@UAE_NHAAVAsciiString@@AAG@Z" )() throw( ... );
extern "C" void __identifier( "?copyStringAt8C@Rva00629ED0Host@@QAE?AV?$BFMERetailStringBase@D@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00629EC0Body@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?dlink_next_TeamInstanceList@Team@@QBEPAV1@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00629E70DwordGetter@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00629e80@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00629E90Body@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00629ea0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getAt2C@Rva00629EB0@@QBEHXZ" )() throw( ... );

class GameSpyConfigInterfaceDtorBase
{
public:
	virtual ~GameSpyConfigInterfaceDtorBase() {}
public:
	BFME_TABLE_BASE
	virtual void gameSpyConfigInterfaceDtorBaseSlot01() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot02() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot03() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot04() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot05() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot06() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot07() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot08() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot09() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot10() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot11() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot12() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot13() = 0;
	virtual void gameSpyConfigInterfaceDtorBaseSlot14() = 0;
};

class BfmeGameSpyConfigDestructor : public GameSpyConfigInterfaceDtorBase
{
public:
	virtual ~BfmeGameSpyConfigDestructor();

private:
	std::list<AsciiString> m_pingServers;
	int m_pingReps;
	int m_pingTimeout;
	int m_pingCutoffGood;
	int m_pingCutoffBad;

	int m_natRetryInterval;
	int m_natMaxManglerRetries;
	int m_natManglerRetryInterval;
	int m_natKeepaliveInterval;
	int m_natPortTimeout;
	int m_natRoundTimeout;

	std::vector<AsciiString> m_manglerHosts;
	std::vector<unsigned short> m_manglerPorts;

	std::list<AsciiString> m_qmMaps;
	int m_qmBotID;
	int m_qmChannel;
	unsigned char m_restrictGamesToLobby;

	std::set<int> m_vip;
	int m_rankPoints[10];
	AsciiString m_leftoverConfig;
public:
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot01, GameSpyConfigInterfaceDtorBase, "?getPingServers@GameSpyConfig@@UAE?AV?$list@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@XZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot02, GameSpyConfigInterfaceDtorBase, "?get@Rva00629DF0Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot03, GameSpyConfigInterfaceDtorBase, "?get@Rva00629E00Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot04, GameSpyConfigInterfaceDtorBase, "?get@Rva00629E10Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot05, GameSpyConfigInterfaceDtorBase, "?get@Rva00629E20Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot06, GameSpyConfigInterfaceDtorBase, "?getQMMaps@GameSpyConfig@@UAE?AV?$list@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@XZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot07, GameSpyConfigInterfaceDtorBase, "?get@Rva00629E30Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot08, GameSpyConfigInterfaceDtorBase, "?get@Rva00629E40Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot09, GameSpyConfigInterfaceDtorBase, "?setObjectTimestamp@BuildListInfo@@QAEXI@Z" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot10, GameSpyConfigInterfaceDtorBase, "?getPointsForRank@GameSpyConfig@@UAEHH@Z" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot11, GameSpyConfigInterfaceDtorBase, "?bfmeGo1108A@BfmeW1108@@QAE_NH@Z" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot12, GameSpyConfigInterfaceDtorBase, "?getManglerLocation@GameSpyConfig@@UAE_NHAAVAsciiString@@AAG@Z" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot13, GameSpyConfigInterfaceDtorBase, "?copyStringAt8C@Rva00629ED0Host@@QAE?AV?$BFMERetailStringBase@D@@XZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot14, GameSpyConfigInterfaceDtorBase, "?get@Rva00629EC0Body@@QBEEXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot15, GameSpyConfigInterfaceDtorBase, "?dlink_next_TeamInstanceList@Team@@QBEPAV1@XZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot16, GameSpyConfigInterfaceDtorBase, "?get@Rva00629E70DwordGetter@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot17, GameSpyConfigInterfaceDtorBase, "?m@Gen_00629e80@@QAEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot18, GameSpyConfigInterfaceDtorBase, "?get@Rva00629E90Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot19, GameSpyConfigInterfaceDtorBase, "?m@Gen_00629ea0@@QAEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigInterfaceDtorBaseSlot20, GameSpyConfigInterfaceDtorBase, "?getAt2C@Rva00629EB0@@QBEHXZ" )
};

BfmeGameSpyConfigDestructor::~BfmeGameSpyConfigDestructor()
{
}

