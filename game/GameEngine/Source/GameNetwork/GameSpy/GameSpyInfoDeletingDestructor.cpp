// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: GameSpyInfo scalar-deleting destructor at retail RVA 0x00637C90
// (30 bytes).  GameSpyInfo's constructor at 0x00636D90 installs the BFME
// vtable 0x011188D0, and its complete virtual destructor is the matched body
// at 0x00637590 in PeerDefs.cpp.  That TU also carries the BFME 0x700-byte
// layout and the named virtual methods reached through the same vtable.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?reset@GameSpyInfo@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoEBD@BfmeThingEBD@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva00637090Body@@QBEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?addGroupRoom@GameSpyInfo@@UAEXVGameSpyGroupRoom@@@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva006370A0Body@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?joinGroupRoom@GameSpyInfo@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?leaveGroupRoom@GameSpyInfo@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?startGameList@GameSpyInfo@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?joinBestGroupRoom@GameSpyInfo@@UAEXW4GameSpyRoomType@@@Z" )() throw( ... );
extern "C" void __identifier( "?setCurrentGroupRoom@GameSpyInfo@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?getLosses@GameSpyGameSlot@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?setFavoriteSide@GameSpyGameSlot@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?getFavoriteSide@GameSpyGameSlot@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_006370e0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_006370f0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?updatePlayerInfo@GameSpyInfo@@UAEXVPlayerInfo@@VAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?playerLeftGroupRoom@GameSpyInfo@@UAEXVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?getPlayerInfoMap@GameSpyInfo@@UAEPAV?$map@VAsciiString@@VPlayerInfo@@UAsciiComparator@@V?$allocator@U?$pair@$$CBVAsciiString@@VPlayerInfo@@@_STL@@@_STL@@@_STL@@XZ" )() throw( ... );
extern "C" void __identifier( "?Rva00632850Lookup@Rva00632850Owner@@QAEPAURva00632850Record@@PBD@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeFindFZ_00631F50@BfmeMapFZ@@QAEPAHH@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva00637130Body@@QBEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva00637140Body@@QBEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva00637150Body@@QBEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?isBuddy@GameSpyInfo@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?setLocalName@GameSpyInfo@@UAEXVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?copyStringAt6C@Rva006372A0Host@@QAE?AV?$BFMERetailStringBase@D@@XZ" )() throw( ... );
extern "C" void __identifier( "?setLocalProfileID@GameSpyInfo@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00637120@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGet@Gen006372D0@@QBE?AVAsciiString@@XZ" )() throw( ... );
extern "C" void __identifier( "?setLocalEmail@GameSpyInfo@@UAEXVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?copyStringAt74@Rva00637360Host@@QAE?AV?$BFMERetailStringBase@D@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSet@Gen00637390@@QAEXVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?setLocalBaseName@GameSpyInfo@@UAEXVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?copyStringAt7C@Rva00637450Host@@QAE?AV?$BFMERetailStringBase@D@@XZ" )() throw( ... );
extern "C" void __identifier( "?setCachedLocalPlayerStats@GameSpyInfo@@UAEXVPSPlayerStats@@@Z" )() throw( ... );
extern "C" void __identifier( "?getCachedLocalPlayerStats@GameSpyInfo@@UAE?AVPSPlayerStats@@XZ" )() throw( ... );
extern "C" void __identifier( "?clearStagingRoomList@GameSpyInfo@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva00637160Body@@QBEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?findStagingRoomByID@GameSpyInfo@@UAEPAVGameSpyStagingRoom@@H@Z" )() throw( ... );
extern "C" void __identifier( "?addStagingRoom@GameSpyInfo@@UAEXVGameSpyStagingRoom@@@Z" )() throw( ... );
extern "C" void __identifier( "?updateStagingRoom@GameSpyInfo@@UAEXVGameSpyStagingRoom@@@Z" )() throw( ... );
extern "C" void __identifier( "?removeStagingRoom@GameSpyInfo@@UAEXVGameSpyStagingRoom@@@Z" )() throw( ... );
extern "C" void __identifier( "?hasStagingRoomListChanged@GameSpyInfo@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeResetEAY@BfmeHostEAY@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?markAsStagingRoomHost@GameSpyInfo@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?markAsStagingRoomJoiner@GameSpyInfo@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?sawFullGameList@GameSpyInfo@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?amIHost@GameSpyInfo@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?getCurrentStagingRoom@GameSpyInfo@@UAEPAVGameSpyStagingRoom@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1109A@BfmeW1109@@QAEDPAX@Z" )() throw( ... );
extern "C" void __identifier( "?setGameOptions@GameSpyInfo@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00637170@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setDisallowAsianText@GameSpyInfo@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?setDisallowNonAsianText@GameSpyInfo@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?getDisallowAsianText@GameSpyInfo@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?getDisallowNonAsianText@GameSpyInfo@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?registerTextWindow@GameSpyInfo@@UAEXPAVGameWindow@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo935F@BfmeThing935F@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?addText@GameSpyInfo@@UAEHVUnicodeString@@HPAVGameWindow@@@Z" )() throw( ... );
extern "C" void __identifier( "?addChat@GameSpyInfo@@UAEXVAsciiString@@HVUnicodeString@@_N2PAVGameWindow@@@Z" )() throw( ... );
extern "C" void __identifier( "?addChat@GameSpyInfo@@UAEXVPlayerInfo@@VUnicodeString@@_N2PAVGameWindow@@@Z" )() throw( ... );
extern "C" void __identifier( "?sendChat@GameSpyInfo@@UAE_NVUnicodeString@@_NPAVGameWindow@@@Z" )() throw( ... );
extern "C" void __identifier( "?handleText@GameSpyInfo@@UAE_NVUnicodeString@@@Z" )() throw( ... );
extern "C" void __identifier( "?setMOTD@GameSpyInfo@@UAEXABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?getMOTD@GameSpyInfo@@UAEABVAsciiString@@XZ" )() throw( ... );
extern "C" void __identifier( "?setConfig@GameSpyInfo@@UAEXABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?getConfig@GameSpyInfo@@UAEABVAsciiString@@XZ" )() throw( ... );
extern "C" void __identifier( "?setPingString@GameSpyInfo@@UAEXABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?getPingString@GameSpyInfo@@UAEABVAsciiString@@XZ" )() throw( ... );
extern "C" void __identifier( "?getPingValue@GameSpyInfo@@UAEHABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva006315E0RequestBuddyAdd@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?removeBuddy@GameSpyInfo@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?addToSavedIgnoreList@GameSpyInfo@@UAEXHVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?removeFromSavedIgnoreList@GameSpyInfo@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?isSavedIgnored@GameSpyInfo@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva00630700FieldAddress@@QAEPADXZ" )() throw( ... );
extern "C" void __identifier( "?loadSavedIgnoreList@GameSpyInfo@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?returnIgnoreList@GameSpyInfo@@UAE?AV?$set@VAsciiString@@U?$less@VAsciiString@@@_STL@@V?$allocator@VAsciiString@@@3@@_STL@@XZ" )() throw( ... );
extern "C" void __identifier( "?addToIgnoreList@GameSpyInfo@@UAEXVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?removeFromIgnoreList@GameSpyInfo@@UAEXVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?isIgnored@GameSpyInfo@@UAE_NVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?setLocalIPs@GameSpyInfo@@UAEXII@Z" )() throw( ... );
extern "C" void __identifier( "?getInternalIP@GameSpyInfo@@UAEIXZ" )() throw( ... );
extern "C" void __identifier( "?rva_006371c0_word_const@@YAGXZ" )() throw( ... );
extern "C" void __identifier( "?getDropDelay@DeliverPayloadAIUpdate@@QBEIXZ" )() throw( ... );
extern "C" void __identifier( "?isDisconnectedAfterGameStart@GameSpyInfo@@UBE_NPAH@Z" )() throw( ... );
extern "C" void __identifier( "?markAsDisconnectedAfterGameStart@GameSpyInfo@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?didPlayerPreorder@GameSpyInfo@@UBE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?markPlayerAsPreorder@GameSpyInfo@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?setMaxMessagesPerUpdate@GameSpyInfo@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?getMaxMessagesPerUpdate@GameSpyInfo@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00630670Body@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?clearAdditionalDisconnects@GameSpyInfo@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?readAdditionalDisconnects@GameSpyInfo@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00637210ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?set@Rva00637220ByteSlot@@QAEXE@Z" )() throw( ... );

class GameSpyInfo
{
public:
	virtual ~GameSpyInfo();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( gameSpyInfoSlot01, GameSpyInfo, "?reset@GameSpyInfo@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot02, GameSpyInfo, "?bfmeGoEBD@BfmeThingEBD@@QAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot03, GameSpyInfo, "?method@Rva00637090Body@@QBEPAXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot04, GameSpyInfo, "?addGroupRoom@GameSpyInfo@@UAEXVGameSpyGroupRoom@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot05, GameSpyInfo, "?method@Rva006370A0Body@@QBEEXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot06, GameSpyInfo, "?joinGroupRoom@GameSpyInfo@@UAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot07, GameSpyInfo, "?leaveGroupRoom@GameSpyInfo@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot08, GameSpyInfo, "?startGameList@GameSpyInfo@@QAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot09, GameSpyInfo, "?joinBestGroupRoom@GameSpyInfo@@UAEXW4GameSpyRoomType@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot10, GameSpyInfo, "?setCurrentGroupRoom@GameSpyInfo@@UAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot11, GameSpyInfo, "?getLosses@GameSpyGameSlot@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot12, GameSpyInfo, "?setFavoriteSide@GameSpyGameSlot@@QAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot13, GameSpyInfo, "?getFavoriteSide@GameSpyGameSlot@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot14, GameSpyInfo, "?m@Gen_006370e0@@QAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot15, GameSpyInfo, "?m@Gen_006370f0@@QAEHXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot16, GameSpyInfo, "?updatePlayerInfo@GameSpyInfo@@UAEXVPlayerInfo@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot17, GameSpyInfo, "?playerLeftGroupRoom@GameSpyInfo@@UAEXVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot18, GameSpyInfo, "?getPlayerInfoMap@GameSpyInfo@@UAEPAV?$map@VAsciiString@@VPlayerInfo@@UAsciiComparator@@V?$allocator@U?$pair@$$CBVAsciiString@@VPlayerInfo@@@_STL@@@_STL@@@_STL@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot19, GameSpyInfo, "?Rva00632850Lookup@Rva00632850Owner@@QAEPAURva00632850Record@@PBD@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot20, GameSpyInfo, "?bfmeFindFZ_00631F50@BfmeMapFZ@@QAEPAHH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot21, GameSpyInfo, "?method@Rva00637130Body@@QBEPAXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot22, GameSpyInfo, "?method@Rva00637140Body@@QBEPAXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot23, GameSpyInfo, "?method@Rva00637150Body@@QBEPAXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot24, GameSpyInfo, "?isBuddy@GameSpyInfo@@UAE_NH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot25, GameSpyInfo, "?setLocalName@GameSpyInfo@@UAEXVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot26, GameSpyInfo, "?copyStringAt6C@Rva006372A0Host@@QAE?AV?$BFMERetailStringBase@D@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot27, GameSpyInfo, "?setLocalProfileID@GameSpyInfo@@UAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot28, GameSpyInfo, "?m@Gen_00637120@@QAEHXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot29, GameSpyInfo, "?bfmeGet@Gen006372D0@@QBE?AVAsciiString@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot30, GameSpyInfo, "?setLocalEmail@GameSpyInfo@@UAEXVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot31, GameSpyInfo, "?copyStringAt74@Rva00637360Host@@QAE?AV?$BFMERetailStringBase@D@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot32, GameSpyInfo, "?bfmeSet@Gen00637390@@QAEXVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot33, GameSpyInfo, "?setLocalBaseName@GameSpyInfo@@UAEXVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot34, GameSpyInfo, "?copyStringAt7C@Rva00637450Host@@QAE?AV?$BFMERetailStringBase@D@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot35, GameSpyInfo, "?setCachedLocalPlayerStats@GameSpyInfo@@UAEXVPSPlayerStats@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot36, GameSpyInfo, "?getCachedLocalPlayerStats@GameSpyInfo@@UAE?AVPSPlayerStats@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot37, GameSpyInfo, "?clearStagingRoomList@GameSpyInfo@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot38, GameSpyInfo, "?method@Rva00637160Body@@QBEPAXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot39, GameSpyInfo, "?findStagingRoomByID@GameSpyInfo@@UAEPAVGameSpyStagingRoom@@H@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot40, GameSpyInfo, "?addStagingRoom@GameSpyInfo@@UAEXVGameSpyStagingRoom@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot41, GameSpyInfo, "?updateStagingRoom@GameSpyInfo@@UAEXVGameSpyStagingRoom@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot42, GameSpyInfo, "?removeStagingRoom@GameSpyInfo@@UAEXVGameSpyStagingRoom@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot43, GameSpyInfo, "?hasStagingRoomListChanged@GameSpyInfo@@UAE_NXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot44, GameSpyInfo, "?bfmeResetEAY@BfmeHostEAY@@QAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot45, GameSpyInfo, "?markAsStagingRoomHost@GameSpyInfo@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot46, GameSpyInfo, "?markAsStagingRoomJoiner@GameSpyInfo@@UAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot47, GameSpyInfo, "?sawFullGameList@GameSpyInfo@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot48, GameSpyInfo, "?amIHost@GameSpyInfo@@UAE_NXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot49, GameSpyInfo, "?getCurrentStagingRoom@GameSpyInfo@@UAEPAVGameSpyStagingRoom@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot50, GameSpyInfo, "?bfmeGo1109A@BfmeW1109@@QAEDPAX@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot51, GameSpyInfo, "?setGameOptions@GameSpyInfo@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot52, GameSpyInfo, "?m@Gen_00637170@@QAEHXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot53, GameSpyInfo, "?setDisallowAsianText@GameSpyInfo@@UAEX_N@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot54, GameSpyInfo, "?setDisallowNonAsianText@GameSpyInfo@@UAEX_N@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot55, GameSpyInfo, "?getDisallowAsianText@GameSpyInfo@@UAE_NXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot56, GameSpyInfo, "?getDisallowNonAsianText@GameSpyInfo@@UAE_NXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot57, GameSpyInfo, "?registerTextWindow@GameSpyInfo@@UAEXPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot58, GameSpyInfo, "?bfmeGo935F@BfmeThing935F@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot59, GameSpyInfo, "?addText@GameSpyInfo@@UAEHVUnicodeString@@HPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot60, GameSpyInfo, "?addChat@GameSpyInfo@@UAEXVAsciiString@@HVUnicodeString@@_N2PAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot61, GameSpyInfo, "?addChat@GameSpyInfo@@UAEXVPlayerInfo@@VUnicodeString@@_N2PAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot62, GameSpyInfo, "?sendChat@GameSpyInfo@@UAE_NVUnicodeString@@_NPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot63, GameSpyInfo, "?handleText@GameSpyInfo@@UAE_NVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot64, GameSpyInfo, "?setMOTD@GameSpyInfo@@UAEXABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot65, GameSpyInfo, "?getMOTD@GameSpyInfo@@UAEABVAsciiString@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot66, GameSpyInfo, "?setConfig@GameSpyInfo@@UAEXABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot67, GameSpyInfo, "?getConfig@GameSpyInfo@@UAEABVAsciiString@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot68, GameSpyInfo, "?setPingString@GameSpyInfo@@UAEXABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot69, GameSpyInfo, "?getPingString@GameSpyInfo@@UAEABVAsciiString@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot70, GameSpyInfo, "?getPingValue@GameSpyInfo@@UAEHABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot71, GameSpyInfo, "?Rva006315E0RequestBuddyAdd@@YGXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot72, GameSpyInfo, "?removeBuddy@GameSpyInfo@@QAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot73, GameSpyInfo, "?addToSavedIgnoreList@GameSpyInfo@@UAEXHVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot74, GameSpyInfo, "?removeFromSavedIgnoreList@GameSpyInfo@@UAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot75, GameSpyInfo, "?isSavedIgnored@GameSpyInfo@@UAE_NH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot76, GameSpyInfo, "?get@Rva00630700FieldAddress@@QAEPADXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot77, GameSpyInfo, "?loadSavedIgnoreList@GameSpyInfo@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot78, GameSpyInfo, "?returnIgnoreList@GameSpyInfo@@UAE?AV?$set@VAsciiString@@U?$less@VAsciiString@@@_STL@@V?$allocator@VAsciiString@@@3@@_STL@@XZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot79, GameSpyInfo, "?addToIgnoreList@GameSpyInfo@@UAEXVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot80, GameSpyInfo, "?removeFromIgnoreList@GameSpyInfo@@UAEXVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot81, GameSpyInfo, "?isIgnored@GameSpyInfo@@UAE_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot82, GameSpyInfo, "?setLocalIPs@GameSpyInfo@@UAEXII@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot83, GameSpyInfo, "?getInternalIP@GameSpyInfo@@UAEIXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot84, GameSpyInfo, "?rva_006371c0_word_const@@YAGXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot85, GameSpyInfo, "?getDropDelay@DeliverPayloadAIUpdate@@QBEIXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot86, GameSpyInfo, "?isDisconnectedAfterGameStart@GameSpyInfo@@UBE_NPAH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot87, GameSpyInfo, "?markAsDisconnectedAfterGameStart@GameSpyInfo@@UAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot88, GameSpyInfo, "?didPlayerPreorder@GameSpyInfo@@UBE_NH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot89, GameSpyInfo, "?markPlayerAsPreorder@GameSpyInfo@@UAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot90, GameSpyInfo, "?setMaxMessagesPerUpdate@GameSpyInfo@@UAEXH@Z" )
	BFME_TABLE_SLOT( gameSpyInfoSlot91, GameSpyInfo, "?getMaxMessagesPerUpdate@GameSpyInfo@@UAEHXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot92, GameSpyInfo, "?get@Rva00630670Body@@QBEHXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot93, GameSpyInfo, "?clearAdditionalDisconnects@GameSpyInfo@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot94, GameSpyInfo, "?readAdditionalDisconnects@GameSpyInfo@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot95, GameSpyInfo, "?get@Rva00637210ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( gameSpyInfoSlot96, GameSpyInfo, "?set@Rva00637220ByteSlot@@QAEXE@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceGameSpyInfoDeletingDestructor(const GameSpyInfo &that)
{
	GameSpyInfo value(that);
}
