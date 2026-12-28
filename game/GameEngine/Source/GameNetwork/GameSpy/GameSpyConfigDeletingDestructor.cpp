// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: GameSpyConfig scalar-deleting destructor at retail RVA 0x00629F60
// (30 bytes). The exact constructor at 0x00628BA0 installs vtable 0x01118050,
// whose slot zero routes through ILT 0x000362F5 to this wrapper. The recovered
// GameSpyConfig method family corroborates identity; dtor ILT 0x00008FB7.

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

class GameSpyConfig
{
public:
	virtual ~GameSpyConfig();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( gameSpyConfigSlot01, GameSpyConfig, "?getPingServers@GameSpyConfig@@UAE?AV?$list@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@XZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot02, GameSpyConfig, "?get@Rva00629DF0Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot03, GameSpyConfig, "?get@Rva00629E00Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot04, GameSpyConfig, "?get@Rva00629E10Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot05, GameSpyConfig, "?get@Rva00629E20Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot06, GameSpyConfig, "?getQMMaps@GameSpyConfig@@UAE?AV?$list@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@XZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot07, GameSpyConfig, "?get@Rva00629E30Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot08, GameSpyConfig, "?get@Rva00629E40Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot09, GameSpyConfig, "?setObjectTimestamp@BuildListInfo@@QAEXI@Z" )
	BFME_TABLE_SLOT( gameSpyConfigSlot10, GameSpyConfig, "?getPointsForRank@GameSpyConfig@@UAEHH@Z" )
	BFME_TABLE_SLOT( gameSpyConfigSlot11, GameSpyConfig, "?bfmeGo1108A@BfmeW1108@@QAE_NH@Z" )
	BFME_TABLE_SLOT( gameSpyConfigSlot12, GameSpyConfig, "?getManglerLocation@GameSpyConfig@@UAE_NHAAVAsciiString@@AAG@Z" )
	BFME_TABLE_SLOT( gameSpyConfigSlot13, GameSpyConfig, "?copyStringAt8C@Rva00629ED0Host@@QAE?AV?$BFMERetailStringBase@D@@XZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot14, GameSpyConfig, "?get@Rva00629EC0Body@@QBEEXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot15, GameSpyConfig, "?dlink_next_TeamInstanceList@Team@@QBEPAV1@XZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot16, GameSpyConfig, "?get@Rva00629E70DwordGetter@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot17, GameSpyConfig, "?m@Gen_00629e80@@QAEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot18, GameSpyConfig, "?get@Rva00629E90Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot19, GameSpyConfig, "?m@Gen_00629ea0@@QAEHXZ" )
	BFME_TABLE_SLOT( gameSpyConfigSlot20, GameSpyConfig, "?getAt2C@Rva00629EB0@@QBEHXZ" )
};

void forceGameSpyConfigDeletingDestructor()
{
	GameSpyConfig value;
}
