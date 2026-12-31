// cl: /D_STLP_USE_STATIC_LIB /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/lanplayer_struct /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/stringbaseunicode /Iinputs/reference/shims/stringbaseascii /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
#define __PLACEMENT_VEC_NEW_INLINE  // always.h/GameMemory.h define array placement-new themselves
// stlport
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

///////////////////////////////////////////////////////////////////////////////////////
// FILE: LanGameOptionsMenu.cpp
// Author: Chris Huybregts, October 2001
// Description: Lan Game Options Menu
///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include <functional>

namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}


#include "Common/PlayerTemplate.h"
#include "Common/GameEngine.h"
#include "Common/UserPreferences.h"
#include "Common/QuotedPrintable.h"
#include "GameClient/AnimateWindowManager.h"
#include "GameClient/WindowLayout.h"
#include "GameClient/Gadget.h"
#include "GameClient/Shell.h"
#include "GameClient/KeyDefs.h"
#include "GameClient/GameWindowManager.h"
#include "GameClient/GadgetListBox.h"
#include "GameClient/GadgetComboBox.h"
#include "GameClient/GadgetTextEntry.h"
#include "GameClient/GadgetStaticText.h"
#include "GameClient/GadgetPushButton.h"
#include "GameClient/GadgetCheckbox.h"
#include "GameClient/MapUtil.h"
#include "GameClient/Mouse.h"
#include "GameClient/GameWindowTransitions.h"
#include "GameClient/ChallengeGenerals.h"
#include "GameNetwork/GameSpy/LobbyUtils.h"

#include "GameNetwork/FirewallHelper.h"
#include "GameNetwork/LANAPI.h"
#include "GameNetwork/IPEnumeration.h"
#include "GameNetwork/LANAPICallbacks.h"
#include "Common/MultiplayerSettings.h"
#include "GameClient/GameText.h"
#include "GameNetwork/GUIUtil.h"

// Retail inlines ~UnicodeString at every scope exit and calls
// StringBase<unsigned short>::releaseBuffer (0x008881D0) directly, never
// the 0x0005EEA0 jmp body the out-of-line declaration would bind to.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

// Retail inlines ~AsciiString at every scope exit and calls
// StringBase<char>::releaseBuffer (0x00887940) directly, never the
// 0x0005EE90 jmp body the out-of-line declaration would bind to.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

//-------------------------------------------------------------------------------------------------
// WindowLayout::hide is virtual in BFME (vtable slot 0x10) and non-virtual in
// the vendored ZH header. Editing the header would touch every TU that includes
// it, so the drift is spelled TU-locally: a shim whose fifth virtual lands on
// that slot, and a cast at each call site.
//-------------------------------------------------------------------------------------------------
// Mouse::setCursor is vtable slot 0x38 in BFME and 0x28 in the vendored ZH
// header - BFME carries four more virtuals ahead of it.
class BfmeVirtualCursorMouse
{
public:
	virtual void slot00() = 0; virtual void slot04() = 0; virtual void slot08() = 0;
	virtual void slot0C() = 0; virtual void slot10() = 0; virtual void slot14() = 0;
	virtual void slot18() = 0; virtual void slot1C() = 0; virtual void slot20() = 0;
	virtual void slot24() = 0; virtual void slot28() = 0; virtual void slot2C() = 0;
	virtual void slot30() = 0; virtual void slot34() = 0;
	virtual void setCursor( Int cursor ) = 0;
};

// LANAPIInterface::ResetGameStartTimer is vtable slot 0x68 in BFME and 0x54 in
// the vendored header.
class BfmeVirtualStartTimerLAN
{
public:
	virtual void slot00() = 0; virtual void slot04() = 0; virtual void slot08() = 0;
	virtual void slot0C() = 0; virtual void slot10() = 0; virtual void slot14() = 0;
	virtual void slot18() = 0; virtual void slot1C() = 0; virtual void slot20() = 0;
	virtual void slot24() = 0; virtual void slot28() = 0; virtual void slot2C() = 0;
	virtual void slot30() = 0; virtual void slot34() = 0; virtual void slot38() = 0;
	virtual void slot3C() = 0; virtual void slot40() = 0; virtual void slot44() = 0;
	virtual void slot48() = 0; virtual void slot4C() = 0; virtual void slot50() = 0;
	virtual void slot54() = 0; virtual void slot58() = 0; virtual void slot5C() = 0;
	virtual void slot60() = 0; virtual void slot64() = 0;
	virtual void ResetGameStartTimer() = 0;
};

class BfmeVirtualHideLayout
{
public:
	virtual void slot0() = 0;
	virtual void slot4() = 0;
	virtual void slot8() = 0;
	virtual void slotC() = 0;
	virtual void hide( Bool immediate ) = 0;
};

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString() : m_data( 0 ) {}
	BFMERetailAsciiString( const char *text );
	BFMERetailAsciiString( const BFMERetailAsciiString &other );
	~BFMERetailAsciiString() { releaseBuffer(); }
	void releaseBuffer();

private:
	void *m_data;
};

class BfmePlayerTemplateAddress
{
public:
	BfmePlayerTemplateAddress() : m_ip( 0 ), m_port( 0 ) {}

	UnsignedInt m_ip;
	UnsignedShort m_port;
};

class BfmePlayerTemplateLANAPI
{
public:
	virtual void slot00() = 0; virtual void slot04() = 0; virtual void slot08() = 0;
	virtual void slot0C() = 0; virtual void slot10() = 0; virtual void slot14() = 0;
	virtual void slot18() = 0; virtual void slot1C() = 0; virtual void slot20() = 0;
	virtual void slot24() = 0; virtual void slot28() = 0; virtual void slot2C() = 0;
	virtual void slot30() = 0; virtual void slot34() = 0; virtual void slot38() = 0;
	virtual void slot3C() = 0; virtual void slot40() = 0; virtual void slot44() = 0;
	virtual void slot48() = 0; virtual void slot4C() = 0;
	virtual void RequestGameOptions( BFMERetailAsciiString options, Bool isPublic,
		const BfmePlayerTemplateAddress &address = BfmePlayerTemplateAddress() ) = 0;
	virtual void requestSerializedGameInfo( Bool unused,
		BfmePlayerTemplateAddress *destination ) = 0;
	virtual void slot58() = 0; virtual void slot5C() = 0; virtual void slot60() = 0;
	virtual void slot64() = 0; virtual void slot68() = 0; virtual void slot6C() = 0;
	virtual void slot70() = 0; virtual void slot74() = 0; virtual void slot78() = 0;
	virtual void slot7C() = 0; virtual void slot80() = 0; virtual void slot84() = 0;
	virtual void slot88() = 0; virtual void slot8C() = 0; virtual void slot90() = 0;
	virtual void slot94() = 0; virtual void slot98() = 0; virtual void slot9C() = 0;
	virtual void slotA0() = 0; virtual void slotA4() = 0; virtual void slotA8() = 0;
	virtual void slotAC() = 0; virtual void slotB0() = 0; virtual void slotB4() = 0;
	virtual void slotB8() = 0; virtual void slotBC() = 0;
	virtual LANGameInfo *GetMyGame() = 0;
};

class BfmePlayerTemplateGameInfo
{
public:
	virtual void slot00() = 0; virtual void slot04() = 0; virtual void slot08() = 0;
	virtual void slot0C() = 0; virtual void slot10() = 0; virtual void slot14() = 0;
	virtual void resetAccepted() = 0;
};

struct Rva0068D3E0Slot
{
	char m_unmodelled[ 0x10 ];
	Int m_startPos;
	Int m_playerTemplate;
	Int m_team;

	Int getPlayerTemplate() const { return m_playerTemplate; }
	void setPlayerTemplate( Int playerTemplate )
	{
		m_playerTemplate = playerTemplate;
		if (playerTemplate <= PLAYERTEMPLATE_MIN)
			m_startPos = -1;
	}
	void setStartPos( Int startPos ) { m_startPos = startPos; }
	Int getTeam() const { return m_team; }
	void setTeam( Int team ) { m_team = team; }
	Int getStartPos() const { return m_startPos; }
};

class Rva0068D3E0Arr
{
public:
	Rva0068D3E0Slot *at( Int index );
};

// BFME's LAN game slot and slot accessor under the names the ZH source uses.
typedef Rva0068D3E0Slot BfmeLANGameSlot;
class BfmeLANGameSlots : public Rva0068D3E0Arr
{
public:
	__forceinline BfmeLANGameSlot *getLANSlot( Int index ) { return at( index ); }
};

class BfmeThing935B
{
public:
	char bfmeGo935B();
};

static void rva004CB810StartPosition( Int player, Int startPos );
static void rva004CB5E0Update( Int player );


#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

extern char *LANnextScreen;
extern Bool LANisShuttingDown;
extern Bool LANbuttonPushed;
extern void MapSelectorTooltip(GameWindow *window, WinInstanceData *instData,	UnsignedInt mouse);
extern void gameAcceptTooltip(GameWindow *window, WinInstanceData *instData, UnsignedInt mouse);

Bool winInitialized = FALSE;

__declspec(noinline) void EnableSlotListUpdates(Bool val)
{
	winInitialized = val;
}

__declspec(noinline) Bool AreSlotListUpdatesEnabled()
{
	return winInitialized;
}

Color white = GameMakeColor( 255, 255, 255, 255 );
static bool s_isIniting = FALSE;
// window ids ------------------------------------------------------------------------------
static NameKeyType parentLanGameOptionsID = NAMEKEY_INVALID;

static NameKeyType comboBoxPlayerID[MAX_SLOTS] = { NAMEKEY_INVALID,NAMEKEY_INVALID,
																											NAMEKEY_INVALID,NAMEKEY_INVALID,
																											NAMEKEY_INVALID,NAMEKEY_INVALID,
																											NAMEKEY_INVALID,NAMEKEY_INVALID };

static NameKeyType buttonAcceptID[MAX_SLOTS] = { NAMEKEY_INVALID,NAMEKEY_INVALID,
																									NAMEKEY_INVALID,NAMEKEY_INVALID,
																									NAMEKEY_INVALID,NAMEKEY_INVALID,
																									NAMEKEY_INVALID,NAMEKEY_INVALID };

static NameKeyType comboBoxColorID[MAX_SLOTS] = { NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID };

static NameKeyType comboBoxPlayerTemplateID[MAX_SLOTS] = { NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID };

static NameKeyType comboBoxTeamID[MAX_SLOTS] = { NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID };

//static NameKeyType buttonStartPositionID[MAX_SLOTS] = { NAMEKEY_INVALID,NAMEKEY_INVALID,
//																										NAMEKEY_INVALID,NAMEKEY_INVALID,
//																										NAMEKEY_INVALID,NAMEKEY_INVALID,
//																										NAMEKEY_INVALID,NAMEKEY_INVALID };

static NameKeyType buttonMapStartPositionID[MAX_SLOTS] = { NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID,
																										NAMEKEY_INVALID,NAMEKEY_INVALID };

static NameKeyType textEntryChatID = NAMEKEY_INVALID;
static NameKeyType textEntryMapDisplayID = NAMEKEY_INVALID;
static NameKeyType buttonBackID = NAMEKEY_INVALID;
static NameKeyType buttonStartID = NAMEKEY_INVALID;
static NameKeyType buttonEmoteID = NAMEKEY_INVALID;
static NameKeyType buttonSelectMapID = NAMEKEY_INVALID;
static NameKeyType checkboxLimitSuperweaponsID = NAMEKEY_INVALID;
static NameKeyType comboBoxStartingCashID = NAMEKEY_INVALID;
static NameKeyType windowMapID = NAMEKEY_INVALID;
// Window Pointers ------------------------------------------------------------------------
static GameWindow *parentLanGameOptions = NULL;
static GameWindow *buttonBack = NULL;
GameWindow *buttonStart = NULL;
GameWindow *buttonSelectMap = NULL;
static GameWindow *buttonEmote = NULL;
static GameWindow *textEntryChat = NULL;
static GameWindow *textEntryMapDisplay = NULL;
static GameWindow *checkboxLimitSuperweapons = NULL;
static GameWindow *comboBoxStartingCash = NULL;
GameWindow *windowMap = NULL;

GameWindow *comboBoxPlayer[MAX_SLOTS] = {NULL,NULL,NULL,NULL,
																									 NULL,NULL,NULL,NULL };
static GameWindow *buttonAccept[MAX_SLOTS] = {NULL,NULL,NULL,NULL,
																								NULL,NULL,NULL,NULL };

static GameWindow *comboBoxColor[MAX_SLOTS] = {NULL,NULL,NULL,NULL,
																								NULL,NULL,NULL,NULL };

static GameWindow *comboBoxPlayerTemplate[MAX_SLOTS] = {NULL,NULL,NULL,NULL,
																								NULL,NULL,NULL,NULL };

static GameWindow *comboBoxTeam[MAX_SLOTS] = {NULL,NULL,NULL,NULL,
																								NULL,NULL,NULL,NULL };

//static GameWindow *buttonStartPosition[MAX_SLOTS] = {NULL,NULL,NULL,NULL,
//																								NULL,NULL,NULL,NULL };
//
static GameWindow *buttonMapStartPosition[MAX_SLOTS] = {NULL,NULL,NULL,NULL,
																								NULL,NULL,NULL,NULL };

//external declarations of the Gadgets the callbacks can use
GameWindow *listboxChatWindowLanGame = NULL;
NameKeyType listboxChatWindowLanGameID = NAMEKEY_INVALID;
WindowLayout *mapSelectLayout = NULL;

//-------------------------------------------------------------------------------------------------
// Open-BFME5: three vtable slots this file reaches that BFME moved, spelled
// as TU-local facades because LANAPI.h and GameInfo.h are shared and none of
// the intervening slots is identified by the body that measured them.
//
//   LANAPIInterface::GetMyGame        [eax+0xc4], reference [eax+0xa8]
//   GameInfo::amIHost                 [eax+0x10]; the reference declares it
//                                     non-virtual and we emit a direct call
//   GameInfo::getLocalSlotNum         [eax+0x14], reference [eax+0x0c]
//-------------------------------------------------------------------------------------------------
class BfmeVirtualLanApi
{
public:
	virtual void slot000() = 0;
	virtual void slot004() = 0;
	virtual void slot008() = 0;
	virtual void slot00C() = 0;
	virtual void slot010() = 0;
	virtual void slot014() = 0;
	virtual void slot018() = 0;
	virtual void slot01C() = 0;
	virtual void slot020() = 0;
	virtual void slot024() = 0;
	virtual void slot028() = 0;
	virtual void slot02C() = 0;
	virtual void slot030() = 0;
	virtual void slot034() = 0;
	virtual void slot038() = 0;
	virtual void slot03C() = 0;
	virtual void slot040() = 0;
	virtual void slot044() = 0;
	virtual void slot048() = 0;
	virtual void slot04C() = 0;
	virtual void slot050() = 0;
	virtual void slot054() = 0;
	virtual void slot058() = 0;
	virtual void slot05C() = 0;
	virtual void slot060() = 0;
	virtual void slot064() = 0;
	virtual void slot068() = 0;
	virtual void slot06C() = 0;
	virtual void slot070() = 0;
	virtual void slot074() = 0;
	virtual void slot078() = 0;
	virtual void slot07C() = 0;
	virtual void slot080() = 0;
	virtual void slot084() = 0;
	virtual void slot088() = 0;
	virtual void slot08C() = 0;
	virtual void slot090() = 0;
	virtual void slot094() = 0;
	virtual void slot098() = 0;
	virtual void slot09C() = 0;
	virtual void slot0A0() = 0;
	virtual void slot0A4() = 0;
	virtual void slot0A8() = 0;
	virtual void slot0AC() = 0;
	virtual void slot0B0() = 0;
	virtual void slot0B4() = 0;
	virtual void slot0B8() = 0;
	virtual void slot0BC() = 0;
	virtual void slot0C0() = 0;
	virtual LANGameInfo *GetMyGame( void ) = 0;
};

class BfmeVirtualLanGameInfo
{
public:
	virtual void slot0() = 0;
	virtual void slot4() = 0;
	virtual void slot8() = 0;
	virtual void slotC() = 0;
	virtual Bool amIHost( void ) = 0;
	virtual Int getLocalSlotNum( void ) = 0;
};

class BfmeTargetLanApi
{
public:
	virtual void slot000() = 0;
	virtual void slot004() = 0;
	virtual void slot008() = 0;
	virtual void slot00C() = 0;
	virtual void slot010() = 0;
	virtual void slot014() = 0;
	virtual void slot018() = 0;
	virtual void slot01C() = 0;
	virtual void slot020() = 0;
	virtual void slot024() = 0;
	virtual void slot028() = 0;
	virtual void slot02C() = 0;
	virtual void slot030() = 0;
	virtual void slot034() = 0;
	virtual void slot038() = 0;
	virtual void slot03C() = 0;
	virtual void slot040() = 0;
	virtual void slot044() = 0;
	virtual void slot048() = 0;
	virtual void slot04C() = 0;
	virtual void slot050() = 0;
	virtual void slot054() = 0;
	virtual void slot058() = 0;
	virtual void slot05C() = 0;
	virtual void slot060() = 0;
	virtual void slot064() = 0;
	virtual void slot068() = 0;
	virtual void slot06C() = 0;
	virtual void slot070() = 0;
	virtual void slot074() = 0;
	virtual void slot078() = 0;
	virtual void slot07C() = 0;
	virtual void slot080() = 0;
	virtual void slot084() = 0;
	virtual void slot088() = 0;
	virtual void slot08C() = 0;
	virtual void slot090() = 0;
	virtual void slot094() = 0;
	virtual void slot098() = 0;
	virtual void slot09C() = 0;
	virtual void slot0A0() = 0;
	virtual void slot0A4() = 0;
	virtual void slot0A8() = 0;
	virtual void slot0AC() = 0;
	virtual void slot0B0() = 0;
	virtual void slot0B4() = 0;
	virtual void slot0B8() = 0;
	virtual void slot0BC() = 0;
	virtual LANGameInfo *GetMyGame( void ) = 0;
};

struct BfmeTargetMapMetaData
{
	void *m_displayName;
};

extern const unsigned short BFMEEmptyUnicodeString;

static __forceinline const unsigned short *BfmeTargetUnicodeString(
	const UnicodeString &string)
{
	void *data = *(void *const *)&string;
	return data ? (const unsigned short *)((const char *)data + 8)
				: &BFMEEmptyUnicodeString;
}

static __forceinline const char *BfmeTargetAsciiString(
	const AsciiString &string)
{
	void *data = *(void *const *)&string;
	return data ? (const char *)data + 8 : "";
}

// The generic GameInfo path uses the same BFME virtual slots as LANGameInfo,
// but the const view is a distinct type in this translation unit.  BFME moved
// amIHost and getLocalSlotNum to slots 4 and 5; the vendored header's direct
// declarations would otherwise emit the reference offsets 0x08 and 0x0c.
class BfmeVirtualGameInfo
{
public:
	virtual void slot0() = 0;
	virtual void slot4() = 0;
	virtual void slot8() = 0;
	virtual void slotC() = 0;
	virtual Bool amIHost( void ) const = 0;
	virtual Int getLocalSlotNum( void ) const = 0;
};

// GameSlot::getPlayerTemplate is an inline BFME field read at +0x14.  Keep the
// existing GameSlot type for direct calls such as isAI(); only this shifted
// layout needs the facade.
class BfmeGameSlotLayout
{
	unsigned char m_unmodelled[0x14];
	Int m_playerTemplate;

public:
	Int getPlayerTemplate( void ) const { return m_playerTemplate; }
};

// BFME's MapMetaData keeps the map's eight start-position records at +0x54
// (proven by the matched MapMetaData_assign.cpp); each says whether a human
// and a computer player may start there and, when its set is not empty, which
// factions may.
struct BfmeStartPositionRecord
{
	Bool m_human;
	Bool m_computer;
	Bool m_loadAIScripts;
	Int m_forcePlayerTeam;
	std::set<AsciiString> m_factionSet;
};

// Retail 0x004CD5F0: may the game's slot take the map start position?  A
// file static, so MSVC passes the game in ECX and the position in EAX.  Retail
// has no unwind frame for the template name temporary, which the empty
// exception specification reproduces.
static __declspec(noinline) Bool rva004CD5F0SlotFitsStartPosition(
	const GameInfo *game, Int startPos, Int slotIndex ) throw()
{
	const MapMetaData *md = TheMapCache->findMap( game->getMap() );
	if (!md)
		return TRUE;

	const BfmeStartPositionRecord *pos =
		(const BfmeStartPositionRecord *)((const char *)md + 0x54) + startPos;
	const GameSlot *slot = game->getConstSlot(slotIndex);
	if (slot->isAI())
	{
		if (!pos->m_computer)
			return FALSE;
	}
	else
	{
		if (!pos->m_human)
			return FALSE;
	}

	const std::set<AsciiString> &factions = pos->m_factionSet;
	if (!factions.empty())
	{
		Int playerTemplate = ((const BfmeGameSlotLayout *)slot)->getPlayerTemplate();
		if (playerTemplate >= 0)
		{
			const PlayerTemplate *pt = ThePlayerTemplateStore->getNthPlayerTemplate(playerTemplate);
			if (factions.count(pt->getName()) == 0)
				return FALSE;
		}
	}
	return TRUE;
}

// Retail 0x004CD6C0 and 0x004CD780: the Zero Hour helpers, which BFME gives
// the clicked start position so only players allowed there are picked; the
// first one also returns -1 instead of the local slot when nobody fits.
static __declspec(noinline) Int getNextSelectablePlayer(Int start, Int startPos)
{
	LANGameInfo *game = ((BfmeTargetLanApi *)TheLAN)->GetMyGame();
	if (!((BfmeThing935B *)game)->bfmeGo935B())
		return -1;
	for (Int j=start; j<MAX_SLOTS; ++j)
	{
		LANGameSlot *slot = (LANGameSlot *)((Rva0068D3E0Arr *)game)->at(j);
		if (slot && slot->getStartPos() == -1 &&
			( (j==((BfmeVirtualLanGameInfo *)game)->getLocalSlotNum() && ((const BfmeGameSlotLayout *)game->getConstSlot(j))->getPlayerTemplate()!=PLAYERTEMPLATE_OBSERVER)
			|| slot->isAI()) &&
			rva004CD5F0SlotFitsStartPosition(game, startPos, j))
		{
			return j;
		}
	}
	return -1;
}

static __declspec(noinline) Int getFirstSelectablePlayer(const GameInfo *game, Int startPos)
{
	const BfmeVirtualGameInfo *bfmeGame = (const BfmeVirtualGameInfo *)game;
	Int localSlot = bfmeGame->getLocalSlotNum();
	const GameSlot *slot = game->getConstSlot(localSlot);
	if ((!bfmeGame->amIHost() || slot && ((const BfmeGameSlotLayout *)slot)->getPlayerTemplate() != PLAYERTEMPLATE_OBSERVER) &&
		rva004CD5F0SlotFitsStartPosition(game, startPos, localSlot))
		return localSlot;

	for (Int i=0; i<MAX_SLOTS; ++i)
	{
		slot = game->getConstSlot(i);
		if (slot && slot->isAI() && rva004CD5F0SlotFitsStartPosition(game, startPos, i))
			return i;
	}

	return -1;
}

void updateMapStartSpots( GameInfo *myGame, GameWindow *buttonMapStartPositions[], Bool onLoadScreen = FALSE );
void positionStartSpots( GameInfo *myGame, GameWindow *buttonMapStartPositions[], GameWindow *mapWindow);
void positionStartSpots( GameInfo *myGame, GameWindow *buttonMapStartPositions[], GameWindow *mapWindow, Bool onLoadScreen );

extern "C" char __identifier("?g_rva004CAF70_f@@3PADA")[];
#define g_bfmeBuf1023 __identifier("?g_rva004CAF70_f@@3PADA")
extern void lanUpdateSlotList004CAF70( void );
struct BfmeObj935C;
class BfmeAptScreenLanLobby;
extern BfmeAptScreenLanLobby *g_rva012F4998LanLobby;
class Rva00516B50
{
public:
	void apply( void );
};
extern void bfmeGo1023F( void );
void d_004cc660( void );
void LanPositionStartSpots( void )
{
	
	positionStartSpots( TheLAN->GetMyGame(), buttonMapStartPosition, windowMap);
}
static void playerTooltip(GameWindow *window,
													WinInstanceData *instData,
													UnsignedInt mouse)
{
	Int idx = -1;
	for (Int i=0; i<MAX_SLOTS; ++i)
	{
		if (window && window == GadgetComboBoxGetEditBox(comboBoxPlayer[i]))
		{
			idx = i;
			break;
		}
	}
	if (idx == -1)
		return;

	LANGameSlot *slot = TheLAN->GetMyGame()->getLANSlot(i);
	if (!slot)
		return;

	LANPlayer *player = slot->getUser();
	if (!player)
	{
		DEBUG_ASSERTCRASH(TheLAN->GetMyGame()->getIP(i) == 0, ("No player info in listbox!"));
		TheMouse->setCursorTooltip( UnicodeString::TheEmptyString );
		return;
	}
	UnicodeString tooltip;
	tooltip.format(TheGameText->fetch("TOOLTIP:LANPlayer"), player->getName().str(), player->getLogin().str(), player->getHost().str());
	TheMouse->setCursorTooltip( tooltip );
}

void StartPressed(void)
{
	LANGameInfo *myGame = TheLAN->GetMyGame();

	Bool isReady = true;
	Bool allHaveMap = true;
	Int playerCount = 0;
	if (!myGame)
	{
		return;
	}
	myGame->getLANSlot(0)->setAccept(); // cause we are, of course!

	int i;

	int numUsers = 0;
	int numHumans = 0;
	for (i=0; i<MAX_SLOTS; ++i)
	{
		GameSlot *slot = myGame->getSlot(i);
		if (slot && slot->isOccupied() && slot->getPlayerTemplate() != PLAYERTEMPLATE_OBSERVER)
		{
			if (slot && slot->isHuman())
				numHumans++;
			numUsers++;
		}
	}

	// Check for too many players
	const MapMetaData *md = TheMapCache->findMap( myGame->getMap() );
	if (!md || md->m_numPlayers < numUsers)
	{
		if (TheLAN->AmIHost())
		{
			UnicodeString text;
			text.format(TheGameText->fetch("LAN:TooManyPlayers"), (md)?md->m_numPlayers:0);
			TheLAN->OnChat(UnicodeString(L"SYSTEM"), TheLAN->GetLocalIP(), text, LANAPI::LANCHAT_SYSTEM);
		}
		return;
	}

	// Check for observer + AI players
	if (TheGlobalData->m_netMinPlayers && !numHumans)
	{
		if (TheLAN->AmIHost())
		{
			UnicodeString text = TheGameText->fetch("GUI:NeedHumanPlayers");
			TheLAN->OnChat(UnicodeString(L"SYSTEM"), TheLAN->GetLocalIP(), text, LANAPI::LANCHAT_SYSTEM);
		}
		return;
	}

	// Check for too few players
	if (numUsers < TheGlobalData->m_netMinPlayers)
	{
		if (TheLAN->AmIHost())
		{
			UnicodeString text;
			text.format(TheGameText->fetch("LAN:NeedMorePlayers"),numUsers);
			TheLAN->OnChat(UnicodeString(L"SYSTEM"), TheLAN->GetLocalIP(), text, LANAPI::LANCHAT_SYSTEM);
		}
		return;
	}

	// Check for too few teams
	int numRandom = 0;
	std::set<Int> teams; 
	for (i=0; i<MAX_SLOTS; ++i)
	{
		GameSlot *slot = myGame->getSlot(i);
		if (slot && slot->isOccupied() && slot->getPlayerTemplate() != PLAYERTEMPLATE_OBSERVER)
		{
			if (slot->getTeamNumber() >= 0)
			{
				teams.insert(slot->getTeamNumber());
			}
			else
			{
				++numRandom;
			}
		}
	}
	if (numRandom + teams.size() < TheGlobalData->m_netMinPlayers)
	{
		if (TheLAN->AmIHost())
		{
			UnicodeString text;
			text.format(TheGameText->fetch("LAN:NeedMoreTeams"));
			TheLAN->OnChat(UnicodeString(L"SYSTEM"), TheLAN->GetLocalIP(), text, LANAPI::LANCHAT_SYSTEM);
		}
		return;
	}

	if (numRandom + teams.size() < 2)
	{
		UnicodeString text;
		text.format(TheGameText->fetch("GUI:SandboxMode"));
			TheLAN->OnChat(UnicodeString(L"SYSTEM"), TheLAN->GetLocalIP(), text, LANAPI::LANCHAT_SYSTEM);
	}

	// see if everyone's accepted and count the number of players in the game
	UnicodeString mapDisplayName;
	const MapMetaData *mapData = TheMapCache->findMap( myGame->getMap() );
	Bool willTransfer = TRUE;
	if (mapData)
	{
		mapDisplayName.format(L"%ls", mapData->m_displayName.str());
		willTransfer = !mapData->m_isOfficial;
	}
	else
	{
		mapDisplayName.format(L"%hs", myGame->getMap().str());
		willTransfer = WouldMapTransfer(myGame->getMap());
	}
	for( i = 0; i < MAX_SLOTS; i++ )
	{
		LANGameSlot *slot = myGame->getLANSlot(i);
		if( slot->isHuman() && !slot->isAccepted())
		{
			isReady = false;
			if (!willTransfer)
			{
				if (!slot->hasMap())
				{
					UnicodeString msg;
					msg.format(TheGameText->fetch("GUI:PlayerNoMap"), slot->getName().str(), mapDisplayName.str());
					GadgetListBoxAddEntryText(listboxChatWindowLanGame, msg , chatSystemColor, -1, 0);
					allHaveMap = false;
				}
			}
		}
		if( slot->isHuman() && slot->getPlayerTemplate() != PLAYERTEMPLATE_OBSERVER )
			playerCount++;
	}

	if(isReady)
	{
		for( i = 0; i < MAX_SLOTS; i++ )
		{
			LANGameSlot *slot = myGame->getLANSlot(i);
			if (slot && slot->isOpen())
			{
				slot->setState( SLOT_CLOSED );
				GadgetComboBoxSetSelectedPos(comboBoxPlayer[i], SLOT_CLOSED);
			}
		}
		Int seconds = TheMultiplayerSettings->getStartCountdownTimerSeconds();
		if (seconds)
			TheLAN->RequestGameStartTimer(seconds);
		else
			TheLAN->RequestGameStart();
		LANEnableStartButton(false);
	}
	else
	{
		// Does everyone have the map?
		if (allHaveMap)
		{
			GadgetListBoxAddEntryText(listboxChatWindowLanGame, TheGameText->fetch("GUI:NotifiedStartIntent") , chatSystemColor, -1, 0);
			TheLAN->RequestAccept();
		}
	}

}//void StartPressed(void)

void LANEnableStartButton(Bool enabled)
{
	buttonStart->winEnable(enabled);
	buttonSelectMap->winEnable(enabled);
}

// Retail 0x004CB3F0 (392 bytes), Zero Hour's handleColorSelection; the
// address suffix keeps it apart from WOLGameSetupMenu.cpp's static of the
// same name (0x004F3F20). BFME keeps Zero Hour's colour checks but,
// like handlePlayerTemplateSelection004CD820 below, the host path sends the
// serialized game info instead of an options string, and the client path also
// requires the slot to be the local player's.
class BfmeColorSettings
{
public:
	Int getNumColors()
	{
		if (m_numColors == 0)
			m_numColors = m_colorCount;
		return m_numColors;
	}

private:
	char m_unmodelled[ 0x34 ];
	Int m_colorCount;			// +0x34: node count of the colour map at +0x30
	char m_unmodelled38[ 4 ];
	Int m_numColors;			// +0x3C
};

struct BfmeColorSlot
{
	char m_unmodelled[ 0x0C ];
	Int m_color;				// +0x0C
	Int getColor() const { return m_color; }
	void setColor( Int color ) { m_color = color; }
};

// BfmePlayerTemplateLANAPI with RequestGameOptions taking the engine
// AsciiString: retail's colour request copies the options string through that
// type's constructor, exactly as rva004CB5E0Update's team request does.
class BfmeColorLANAPI
{
public:
	virtual void slot00() = 0; virtual void slot04() = 0; virtual void slot08() = 0;
	virtual void slot0C() = 0; virtual void slot10() = 0; virtual void slot14() = 0;
	virtual void slot18() = 0; virtual void slot1C() = 0; virtual void slot20() = 0;
	virtual void slot24() = 0; virtual void slot28() = 0; virtual void slot2C() = 0;
	virtual void slot30() = 0; virtual void slot34() = 0; virtual void slot38() = 0;
	virtual void slot3C() = 0; virtual void slot40() = 0; virtual void slot44() = 0;
	virtual void slot48() = 0; virtual void slot4C() = 0;
	virtual void RequestGameOptions( AsciiString options, Bool isPublic,
		const BfmePlayerTemplateAddress &address = BfmePlayerTemplateAddress() ) = 0;
};

static void handleColorSelection004CB3F0(int index)
{
	GameWindow *combo = comboBoxColor[index];
	Int color, selIndex;
	GadgetComboBoxGetSelectedPos(combo, &selIndex);
	color = (Int)GadgetComboBoxGetItemData(combo, selIndex);

	LANGameInfo *myGame = ((BfmePlayerTemplateLANAPI *)TheLAN)->GetMyGame();

	if (myGame)
	{
		BfmeColorSlot *slot = (BfmeColorSlot *)((BfmeLANGameSlots *)myGame)->getLANSlot(index);
		if (color == slot->getColor())
			return;

		if (color >= -1 && color < ((BfmeColorSettings *)TheMultiplayerSettings)->getNumColors())
		{
			if (color != -1)
			{
				for (Int i = 0; i < MAX_SLOTS; i++)
				{
					BfmeColorSlot *checkSlot = (BfmeColorSlot *)((BfmeLANGameSlots *)myGame)->getLANSlot(i);
					if (color == checkSlot->getColor() && slot != checkSlot)
						return;
				}
			}
		}

		slot->setColor(color);

		if (((BfmeThing935B *)myGame)->bfmeGo935B())
		{
			if (!s_isIniting)
			{
				BfmePlayerTemplateAddress address;
				((BfmePlayerTemplateLANAPI *)TheLAN)->requestSerializedGameInfo(
					TRUE, &address);
				lanUpdateSlotList004CAF70();
			}
		}
		else
		{
			if (((LANGameSlot *)slot)->isLocalPlayer() && AreSlotListUpdatesEnabled())
			{
				AsciiString options;
				options.format("Color=%d", color);
				((BfmeColorLANAPI *)TheLAN)->RequestGameOptions(options, TRUE);
			}
		}
	}
}

// Retail 0x004CD820. The address suffix keeps it apart from
// WOLGameSetupMenu.cpp's static of the same name (0x004F41E0).
static void handlePlayerTemplateSelection004CD820(register int index)
{
	GameWindow *combo = comboBoxPlayerTemplate[index];
	register Int playerTemplate;
	Int selIndex;
	GadgetComboBoxGetSelectedPos(combo, &selIndex);
	playerTemplate = (Int)GadgetComboBoxGetItemData(combo, selIndex);
	LANGameInfo *myGame = ((BfmePlayerTemplateLANAPI *)TheLAN)->GetMyGame();

	if (myGame)
	{
		BfmeLANGameSlot *slot = ((BfmeLANGameSlots *)myGame)->getLANSlot(index);
		if (playerTemplate == slot->getPlayerTemplate())
			return;

		Int oldTemplate = slot->getPlayerTemplate();
		slot->setPlayerTemplate(playerTemplate);

		if (oldTemplate == PLAYERTEMPLATE_OBSERVER)
		{
			// was observer, so populate color & team with all, and enable
			GadgetComboBoxSetSelectedPos(comboBoxColor[index], 0);
			GadgetComboBoxSetSelectedPos(comboBoxTeam[index], 0);
			slot->setStartPos(-1);
		}
		else if (playerTemplate == PLAYERTEMPLATE_OBSERVER)
		{
			// is becoming observer, so populate color & team with random only, and disable
			GadgetComboBoxSetSelectedPos(comboBoxColor[index], 0);
			GadgetComboBoxSetSelectedPos(comboBoxTeam[index], 0);
			slot->setStartPos(-1);
		}

		((BfmePlayerTemplateGameInfo *)myGame)->resetAccepted();

		if (((BfmeThing935B *)myGame)->bfmeGo935B())
		{
			if (!s_isIniting)
			{
				BfmePlayerTemplateAddress address;
				((BfmePlayerTemplateLANAPI *)TheLAN)->requestSerializedGameInfo(
					TRUE, &address);
				lanUpdateSlotList004CAF70();
			}
		}
		else
		{
			if (AreSlotListUpdatesEnabled())
			{
				AsciiString options;
				options.format("PlayerTemplate=%d", playerTemplate);
				((BfmeColorLANAPI *)TheLAN)->RequestGameOptions(options, TRUE);
			}
		}

		if (slot->getStartPos() >= 0 &&
			!rva004CD5F0SlotFitsStartPosition(myGame, slot->getStartPos(), index))
			rva004CB810StartPosition(index, -1);
	}
}

// Retail 0x004CB810 and 0x004CB5E0 under the names the Zero Hour source uses.
static __forceinline void handleStartPositionSelection(Int player, int startPos)
{
	rva004CB810StartPosition(player, startPos);
}

static __forceinline void handleTeamSelection(int index)
{
	rva004CB5E0Update(index);
}

static void handleStartingCashSelection()
{
  LANGameInfo *myGame = TheLAN->GetMyGame();
  
  if (myGame)
  {
    Int selIndex;
    GadgetComboBoxGetSelectedPos(comboBoxStartingCash, &selIndex);

    Money startingCash;
    startingCash.deposit( (UnsignedInt)GadgetComboBoxGetItemData( comboBoxStartingCash, selIndex ), FALSE );
    myGame->setStartingCash( startingCash );
    myGame->resetAccepted();

    if (myGame->amIHost())
    {
      if (!s_isIniting)
      {
        // send around the new data
        TheLAN->RequestGameOptions(GenerateGameOptionsString(), true);
        lanUpdateSlotList(); // Update the accepted button UI
      }
    }
  }
}

static void handleLimitSuperweaponsClick()
{
  LANGameInfo *myGame = TheLAN->GetMyGame();
  
  if (myGame)
  {
    // At the moment, 1 and 0 are the only choices supported in the GUI, though the system could
    // support more.
    if ( GadgetCheckBoxIsChecked( checkboxLimitSuperweapons ) )
    {
      myGame->setSuperweaponRestriction( 1 );
    }
    else
    {
      myGame->setSuperweaponRestriction( 0 );
    }
    myGame->resetAccepted();
    
    if (myGame->amIHost())
    {
      if (!s_isIniting)
      {
        // send around a new slotlist
        TheLAN->RequestGameOptions(GenerateGameOptionsString(), true);
        lanUpdateSlotList(); // Update the accepted button UI
      }
    }
  }
}

void lanUpdateSlotList( void )
{
	if(!AreSlotListUpdatesEnabled() || s_isIniting)
		return;
	UpdateSlotList( TheLAN->GetMyGame(), comboBoxPlayer, comboBoxColor,
		comboBoxPlayerTemplate, comboBoxTeam, buttonAccept, buttonStart, buttonMapStartPosition);
	
	updateMapStartSpots(TheLAN->GetMyGame(), buttonMapStartPosition);
}


// InitLanGameGadgets reaches BFME's shifted LAN and GameWindow slots.
class BfmeStartPositionAddress
{
public:
	BfmeStartPositionAddress() : m_ip( 0 ), m_port( 0 ) {}

	UnsignedInt m_ip;
	UnsignedShort m_port;
};

class BfmeInitVirtualLanApi
{
public:
    virtual void slot000() = 0;
    virtual void slot004() = 0;
    virtual void slot008() = 0;
    virtual void slot00C() = 0;
    virtual void slot010() = 0;
    virtual void slot014() = 0;
    virtual void slot018() = 0;
    virtual void slot01C() = 0;
    virtual void slot020() = 0;
    virtual void slot024() = 0;
    virtual void slot028() = 0;
    virtual void slot02C() = 0;
    virtual void slot030() = 0;
    virtual void slot034() = 0;
    virtual void slot038() = 0;
    virtual void RequestHasMap( void ) = 0;
    virtual void slot040() = 0;
    virtual void slot044() = 0;
    virtual void slot048() = 0;
    virtual void slot04C() = 0;
    virtual void slot050() = 0;
    virtual void _bfme_requestSerializedGameInfo(Bool unused, BfmeStartPositionAddress *destination) = 0;
    virtual void slot058() = 0;
    virtual void RequestGameAnnounce( void ) = 0;
    virtual void slot060() = 0;
    virtual void slot064() = 0;
    virtual void slot068() = 0;
    virtual void slot06C() = 0;
    virtual void slot070() = 0;
    virtual void slot074() = 0;
    virtual void slot078() = 0;
    virtual void slot07C() = 0;
    virtual void slot080() = 0;
    virtual void slot084() = 0;
    virtual void slot088() = 0;
    virtual void slot08C() = 0;
    virtual void slot090() = 0;
    virtual void slot094() = 0;
    virtual void slot098() = 0;
    virtual void slot09C() = 0;
    virtual void slot0A0() = 0;
    virtual void slot0A4() = 0;
    virtual void slot0A8() = 0;
    virtual void slot0AC() = 0;
    virtual void slot0B0() = 0;
    virtual void slot0B4() = 0;
    virtual Bool AmIHost( void ) = 0;
    virtual UnicodeString GetMyName( void ) = 0;
    virtual LANGameInfo *GetMyGame( void ) = 0;
    virtual void slot0C4() = 0;
    virtual void slot0C8() = 0;
    virtual Bool slot0CC() = 0;
};

class BfmeInitLanGameInfoMapApi
{
public:
    virtual void slot00() = 0; virtual void slot04() = 0; virtual void slot08() = 0;
    virtual void slot0C() = 0; virtual void slot10() = 0; virtual void slot14() = 0;
    virtual void slot18() = 0; virtual void slot1C() = 0;
    virtual void adjustSlotsForMap() = 0;
};

class BfmeInitVirtualLanGameInfo
{
public:
    virtual void slot00() = 0;
    virtual void slot04() = 0;
    virtual void slot08() = 0;
    virtual void slot0C() = 0;
    virtual Bool amIHost( void ) = 0;
    virtual Int getLocalSlotNum( void ) = 0;
};

struct BfmeInitComboBoxData
{
    unsigned char unused[0x28];
    GameWindow *editBox;
};

static GameWindow *BfmeInitGadgetComboBoxGetEditBox( GameWindow *g )
{
    BfmeInitComboBoxData *comboBoxData = (BfmeInitComboBoxData *)g->winGetUserData();
    if (comboBoxData && comboBoxData->editBox)
        return comboBoxData->editBox;
    return NULL;
}

//-------------------------------------------------------------------------------------------------
/** Initialize the Gadgets Options Menu */
//-------------------------------------------------------------------------------------------------
void InitLanGameGadgets( void )
{
	//Initialize the gadget IDs
	parentLanGameOptionsID = TheNameKeyGenerator->nameToKey( AsciiString( "LanGameOptionsMenu.wnd:LanGameOptionsMenuParent" ) );
	buttonBackID = TheNameKeyGenerator->nameToKey( AsciiString( "LanGameOptionsMenu.wnd:ButtonBack" ) );
	buttonStartID = TheNameKeyGenerator->nameToKey( AsciiString( "LanGameOptionsMenu.wnd:ButtonStart" ) );
	textEntryChatID = TheNameKeyGenerator->nameToKey( AsciiString( "LanGameOptionsMenu.wnd:TextEntryChat" ) );
	textEntryMapDisplayID = TheNameKeyGenerator->nameToKey( AsciiString( "LanGameOptionsMenu.wnd:TextEntryMapDisplay" ) );
	listboxChatWindowLanGameID = TheNameKeyGenerator->nameToKey( AsciiString( "LanGameOptionsMenu.wnd:ListboxChatWindowLanGame" ) );
	buttonEmoteID = TheNameKeyGenerator->nameToKey( AsciiString( "LanGameOptionsMenu.wnd:ButtonEmote" ) );
	buttonSelectMapID = TheNameKeyGenerator->nameToKey( AsciiString( "LanGameOptionsMenu.wnd:ButtonSelectMap" ) );
	windowMapID = TheNameKeyGenerator->nameToKey( AsciiString( "LanGameOptionsMenu.wnd:MapWindow" ) );

	// Initialize the pointers to our gadgets
	parentLanGameOptions = TheWindowManager->winGetWindowFromId( NULL, parentLanGameOptionsID );
	DEBUG_ASSERTCRASH(parentLanGameOptions, ("Could not find the parentLanGameOptions"));
	buttonEmote = TheWindowManager->winGetWindowFromId( parentLanGameOptions,buttonEmoteID  );
	DEBUG_ASSERTCRASH(buttonEmote, ("Could not find the buttonEmote"));
	buttonSelectMap = TheWindowManager->winGetWindowFromId( parentLanGameOptions,buttonSelectMapID  );
	DEBUG_ASSERTCRASH(buttonSelectMap, ("Could not find the buttonSelectMap"));
	buttonStart = TheWindowManager->winGetWindowFromId( parentLanGameOptions,buttonStartID  );
	DEBUG_ASSERTCRASH(buttonStart, ("Could not find the buttonStart"));
	buttonBack = TheWindowManager->winGetWindowFromId( parentLanGameOptions,  buttonBackID);
	DEBUG_ASSERTCRASH(buttonBack, ("Could not find the buttonBack"));
	listboxChatWindowLanGame = TheWindowManager->winGetWindowFromId( parentLanGameOptions, listboxChatWindowLanGameID );
if (TheLAN != NULL)
*(void **)((char *)TheLAN + 0x5c) = listboxChatWindowLanGame;
	DEBUG_ASSERTCRASH(listboxChatWindowLanGame, ("Could not find the listboxChatWindowLanGame"));
	textEntryChat = TheWindowManager->winGetWindowFromId( parentLanGameOptions, textEntryChatID );
	DEBUG_ASSERTCRASH(textEntryChat, ("Could not find the textEntryChat"));
	textEntryMapDisplay = TheWindowManager->winGetWindowFromId( parentLanGameOptions, textEntryMapDisplayID );
	DEBUG_ASSERTCRASH(textEntryMapDisplay, ("Could not find the textEntryMapDisplay"));

	windowMap = TheWindowManager->winGetWindowFromId( parentLanGameOptions,windowMapID  );
	DEBUG_ASSERTCRASH(windowMap, ("Could not find the LanGameOptionsMenu.wnd:MapWindow" ));

	Int localSlotNum = ((BfmeInitVirtualLanGameInfo *)((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame())->getLocalSlotNum();
	DEBUG_ASSERTCRASH(localSlotNum >= 0, ("Bad slot number!"));

	//Added By Sadullah Nader
	//Tooltip function is being set for techBuildings, and supplyDocks

	windowMap->winSetTooltipFunc(MapSelectorTooltip);
	//End Add

	for (Int i = 0; i < MAX_SLOTS; i++)
	{
		AsciiString tmpString;
		tmpString.format("LanGameOptionsMenu.wnd:ComboBoxPlayer%d", i);
		comboBoxPlayerID[i] = TheNameKeyGenerator->nameToKey( tmpString );
		comboBoxPlayer[i] = TheWindowManager->winGetWindowFromId( parentLanGameOptions, comboBoxPlayerID[i] );
		GadgetComboBoxReset(comboBoxPlayer[i]);
		BfmeInitGadgetComboBoxGetEditBox(comboBoxPlayer[i])->winSetTooltipFunc(playerTooltip);

		if(localSlotNum == i)
		{
			GadgetComboBoxAddEntry(comboBoxPlayer[i],((BfmeInitVirtualLanApi *)TheLAN)->GetMyName(),white);
		}
		else
		{
			GadgetComboBoxAddEntry(comboBoxPlayer[i],TheGameText->fetch("GUI:Open"),white);
			GadgetComboBoxAddEntry(comboBoxPlayer[i],TheGameText->fetch("GUI:Closed"),white);
			GadgetComboBoxAddEntry(comboBoxPlayer[i],TheGameText->fetch("GUI:EasyAI"),white);
			GadgetComboBoxAddEntry(comboBoxPlayer[i],TheGameText->fetch("GUI:MediumAI"),white);
			GadgetComboBoxAddEntry(comboBoxPlayer[i],TheGameText->fetch("GUI:HardAI"),white);
			GadgetComboBoxSetSelectedPos(comboBoxPlayer[i],0);
		}
		/*
		if(i != 0)
		{
			((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame()->getLANSlot(i)->setState(SLOT_OPEN);
		}
		*/

		tmpString.format("LanGameOptionsMenu.wnd:ComboBoxColor%d", i);
		comboBoxColorID[i] = TheNameKeyGenerator->nameToKey( tmpString );
		comboBoxColor[i] = TheWindowManager->winGetWindowFromId( parentLanGameOptions, comboBoxColorID[i] );
		DEBUG_ASSERTCRASH(comboBoxColor[i], ("Could not find the comboBoxColor[%d]",i ));
		PopulateColorComboBox(i, comboBoxColor, ((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame());
		GadgetComboBoxSetSelectedPos(comboBoxColor[i], 0);
		
		tmpString.format("LanGameOptionsMenu.wnd:ComboBoxPlayerTemplate%d", i);
		comboBoxPlayerTemplateID[i] = TheNameKeyGenerator->nameToKey( tmpString );
		comboBoxPlayerTemplate[i] = TheWindowManager->winGetWindowFromId( parentLanGameOptions, comboBoxPlayerTemplateID[i] );
		DEBUG_ASSERTCRASH(comboBoxPlayerTemplate[i], ("Could not find the comboBoxPlayerTemplate[%d]",i ));
		PopulatePlayerTemplateComboBox(i, comboBoxPlayerTemplate, ((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame(), TRUE);

		// add tooltips to the player template combobox and listbox

		tmpString.format("LanGameOptionsMenu.wnd:ComboBoxTeam%d", i);
		comboBoxTeamID[i] = TheNameKeyGenerator->nameToKey( tmpString );
		comboBoxTeam[i] = TheWindowManager->winGetWindowFromId( parentLanGameOptions, comboBoxTeamID[i] );
		DEBUG_ASSERTCRASH(comboBoxTeam[i], ("Could not find the comboBoxTeam[%d]",i ));
		PopulateTeamComboBox(i, comboBoxTeam, ((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame());

		tmpString.clear();
		tmpString.format("LanGameOptionsMenu.wnd:ButtonAccept%d", i); 
		buttonAcceptID[i] = TheNameKeyGenerator->nameToKey( tmpString );
		buttonAccept[i] = TheWindowManager->winGetWindowFromId( parentLanGameOptions, buttonAcceptID[i] );
		DEBUG_ASSERTCRASH(buttonAccept[i], ("Could not find the buttonAccept[%d]",i ));
		//Added by Saad for the tooltips on the MultiPlayer icons
		buttonAccept[i]->winSetTooltipFunc(gameAcceptTooltip);
//		
//		tmpString.format("LanGameOptionsMenu.wnd:ButtonStartPosition%d", i);
//		buttonStartPositionID[i] = TheNameKeyGenerator->nameToKey( tmpString );
//		buttonStartPosition[i] = TheWindowManager->winGetWindowFromId( parentLanGameOptions, buttonStartPositionID[i] );
//		DEBUG_ASSERTCRASH(buttonStartPosition[i], ("Could not find the ButtonStartPosition[%d]",i ));

		tmpString.format("LanGameOptionsMenu.wnd:ButtonMapStartPosition%d", i);
		buttonMapStartPositionID[i] = TheNameKeyGenerator->nameToKey( tmpString );
		buttonMapStartPosition[i] = TheWindowManager->winGetWindowFromId( parentLanGameOptions, buttonMapStartPositionID[i] );
		DEBUG_ASSERTCRASH(buttonMapStartPosition[i], ("Could not find the ButtonMapStartPosition[%d]",i ));

		if(i !=0 && buttonAccept[i])
			buttonAccept[i]->winHide(TRUE);
	}
	if( buttonAccept[0] )
		GadgetButtonSetEnabledColor(buttonAccept[0], acceptTrueColor );
	
}

// The retail teardown is defined in LanGameOptionsMenu_Deinit.cpp.
// LANAPI's active game window at +0x5C, cleared with the gadgets.
struct LanActiveGameWindowView
{
	char m_fields[0x5c];
	void *m_activeGameWindow;
};

void DeinitLanGameGadgets( void )
{
	parentLanGameOptions = NULL;
	buttonEmote = NULL;
	buttonSelectMap = NULL;
	buttonStart = NULL;
	buttonBack = NULL;
	listboxChatWindowLanGame = NULL;
	if (TheLAN)
		((LanActiveGameWindowView *)TheLAN)->m_activeGameWindow = NULL;
	textEntryChat = NULL;
	textEntryMapDisplay = NULL;
	windowMap = NULL;
	for (Int i = 0; i < MAX_SLOTS; i++)
	{
		comboBoxPlayer[i] = NULL;
		comboBoxColor[i] = NULL;
		comboBoxPlayerTemplate[i] = NULL;
		comboBoxTeam[i] = NULL;
		buttonAccept[i] = NULL;
		buttonMapStartPosition[i] = NULL;
	}
}

//-------------------------------------------------------------------------------------------------
/** Initialize the Lan Game Options Menu */
void LanGameOptionsMenuInit( WindowLayout *layout, void *userData )
{
	if (((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame() && ((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame()->isGameInProgress())
	{
		// If we init while the game is in progress, we are really returning to the menu
		// after the game.  So, we pop the menu and go back to the lobby.  Whee!
		DEBUG_LOG(("Popping to lobby after a game!\n"));
		TheShell->popImmediate();
		return;
	}
	s_isIniting = TRUE;

	LANbuttonPushed = false;
	LANisShuttingDown = false;

	//initialize the gadgets
	EnableSlotListUpdates(FALSE);
	InitLanGameGadgets();
	EnableSlotListUpdates(TRUE);
	Int start = 0;

	// Make sure the text fields are clear
	GadgetListBoxReset( listboxChatWindowLanGame );
	GadgetTextEntrySetText(textEntryChat, UnicodeString::TheEmptyString);	

	//The dialog needs to react differently depending on whether it's the host or not.
	TheMapCache->updateCache();
	if (((BfmeInitVirtualLanApi *)TheLAN)->AmIHost())
	{
		// read in some prefs
		LANGameInfo *game = ((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame();
		LANGameSlot *slot = (LANGameSlot *)((Rva0068D3E0Arr *)game)->at(0);
		LANPreferences pref;
		slot->setColor( pref.getPreferredColor() );
		slot->setPlayerTemplate( pref.getPreferredFaction() );
		*(UnsignedInt *)((char *)slot + 0x38) = FirewallHelperClass::FIREWALL_TYPE_SIMPLE;
		game->setMap( pref.getPreferredMap() );
		AsciiString lowerMap = pref.getPreferredMap();
		lowerMap.toLower();
		MapCache *mapCache = TheMapCache;
		std::map<AsciiString, MapMetaData>::iterator it = mapCache->find(lowerMap);
		if (it != mapCache->end())
		{
			((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame()->getSlot(0)->setMapAvailability(true);
			((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame()->setMapCRC( it->second.m_CRC );
			((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame()->setMapSize( it->second.m_filesize );

			((BfmeInitLanGameInfoMapApi *)((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame())->adjustSlotsForMap(); // BGC- adjust the slots for the selected map.
		}

		//GadgetTextEntrySetText(comboBoxPlayer[0], TheLAN->GetMyName());
		lanUpdateSlotList004CAF70();
		d_004cc660();
		start = 1; // leave my combo boxes usable
		if (((BfmeInitVirtualLanApi *)TheLAN)->slot0CC())
			buttonSelectMap->winEnable(FALSE);
	}
	else
	{

		//DEBUG_LOG(("LanGameOptionsMenuInit(): map is %s\n", ((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame()->getMap().str()));
		buttonStart->GameWindow::winSetText(TheGameText->fetch("GUI:Accept"));
		buttonSelectMap->winEnable( FALSE );
		{
			UnsignedInt mapCRC = *(UnsignedInt *)((char *)((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame() + 0x40);
			((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame()->setMapCRC(mapCRC);		// force a recheck
		}
		{
			UnsignedInt mapSize = *(UnsignedInt *)((char *)((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame() + 0x44);
			((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame()->setMapSize(mapSize); // of if we have the map
		}
		((BfmeInitVirtualLanApi *)TheLAN)->RequestHasMap();
		lanUpdateSlotList004CAF70();
		d_004cc660();
	}
	for (Int i = start; i < MAX_SLOTS; ++i)
	{
		//I'm a client, disable the controls I can't touch.
		if (!((BfmeInitVirtualLanApi *)TheLAN)->AmIHost())
			comboBoxPlayer[i]->winEnable(FALSE);

		comboBoxColor[i]->winEnable(FALSE);
		comboBoxPlayerTemplate[i]->winEnable(FALSE);
		comboBoxTeam[i]->winEnable(FALSE);
//		buttonStartPosition[i]->winEnable(FALSE);
	}

//	for (i = 0; i < MAX_SLOTS; ++i)
//	{
//		if (buttonStartPosition[i])
//			buttonStartPosition[i]->winHide(TRUE); // not picking start spots this way any more
//	}
//
	// Show the Menu
	((BfmeVirtualHideLayout *)layout)->hide( FALSE );
	
	// Set Keyboard to Main Parent
	TheWindowManager->winSetFocus( parentLanGameOptions );

	s_isIniting = FALSE;

	if (((BfmeInitVirtualLanApi *)TheLAN)->AmIHost())
	{
		BfmeStartPositionAddress address;
		((BfmeInitVirtualLanApi *)TheLAN)->_bfme_requestSerializedGameInfo(TRUE, &address);
		((BfmeInitVirtualLanApi *)TheLAN)->RequestGameAnnounce();
	}
	lanUpdateSlotList004CAF70();
	if (windowMap != 0)
		positionStartSpots(((BfmeInitVirtualLanApi *)TheLAN)->GetMyGame(),
			(GameWindow **)g_bfmeBuf1023, (GameWindow *)windowMap, FALSE);
	TheTransitionHandler->setGroup("LanGameOptionsFade");

	// animate controls
	//TheShell->registerWithAnimateManager(buttonBack, WIN_ANIMATION_SLIDE_RIGHT, TRUE, 1);
	
}// void LanGameOptionsMenuInit( WindowLayout *layout, void *userData )

//-------------------------------------------------------------------------------------------------
/** Update options on screen */
//-------------------------------------------------------------------------------------------------
void updateGameOptions( void )
{
	LANGameInfo *theGame = TheLAN->GetMyGame();
	UnicodeString mapDisplayName;
	if (theGame && AreSlotListUpdatesEnabled())
	{
		const GameSlot *localSlot = theGame->getConstSlot(theGame->getLocalSlotNum());
		const MapMetaData *mapData = TheMapCache->findMap( TheLAN->GetMyGame()->getMap() );
		if (mapData && localSlot && localSlot->hasMap())
		{
			mapDisplayName.format(L"%ls", mapData->m_displayName.str());
		}
		else
		{
			AsciiString s = TheLAN->GetMyGame()->getMap();
			if (s.reverseFind('\\'))
			{
				s = s.reverseFind('\\') + 1;
			}
			mapDisplayName.format(L"%hs", s.str());
		}
		UnicodeString old = GadgetStaticTextGetText(textEntryMapDisplay);
		if(old.compare(mapDisplayName) != 0)
			LanPositionStartSpots();
		GadgetStaticTextSetText(textEntryMapDisplay, mapDisplayName);

    GadgetCheckBoxSetChecked( checkboxLimitSuperweapons, theGame->getSuperweaponRestriction() != 0 );
		Int itemCount = GadgetComboBoxGetLength(comboBoxStartingCash);
    for ( Int index = 0; index < itemCount; index++ )
    {
      Int value  = (Int)GadgetComboBoxGetItemData(comboBoxStartingCash, index);
      if ( value == theGame->getStartingCash().countMoney() )
      {
        GadgetComboBoxSetSelectedPos(comboBoxStartingCash, index, TRUE);
        break;
      }
    }

    DEBUG_ASSERTCRASH( index < itemCount, ("Could not find new starting cash amount %d in list", theGame->getStartingCash().countMoney() ) );
	}
}



//-------------------------------------------------------------------------------------------------
/** This is called when a shutdown is complete for this menu */
//-------------------------------------------------------------------------------------------------
static void shutdownCompleteLanGameOptionsMenu( WindowLayout *layout )
{
	DeinitLanGameGadgets();
	textEntryMapDisplay = NULL;
	LANisShuttingDown = false;

	// hide the layout
	((BfmeVirtualHideLayout *)layout)->hide( TRUE );

	// our shutdown is complete
	TheShell->shutdownComplete( layout, (LANnextScreen != NULL) );

	if (LANnextScreen != NULL)
	{
		TheShell->push(LANnextScreen);
	}

	LANnextScreen = NULL;

}  // end if

//-------------------------------------------------------------------------------------------------
/** Lan Game Options menu shutdown method */
//-------------------------------------------------------------------------------------------------
void LanGameOptionsMenuShutdown( WindowLayout *layout, void *userData )
{
	((BfmeVirtualCursorMouse *)TheMouse)->setCursor(Mouse::ARROW);
	TheMouse->setMouseText(UnicodeString::TheEmptyString,NULL,NULL);
	EnableSlotListUpdates(FALSE);
	LANisShuttingDown = true;

	// if we are shutting down for an immediate pop, skip the animations
	Bool popImmediate = *(Bool *)userData;
	if( popImmediate )
	{

		shutdownCompleteLanGameOptionsMenu( layout );
		return;

	}  //end if

	TheShell->reverseAnimatewindow();
	TheTransitionHandler->reverse("LanGameOptionsFade");
	if (TheLAN)
		((BfmeVirtualStartTimerLAN *)TheLAN)->ResetGameStartTimer();

	/*
	// hide menu
	((BfmeVirtualHideLayout *)layout)->hide( TRUE );

	// Reset the LAN singleton
//	TheLAN->reset();

	// our shutdown is complete
	TheShell->shutdownComplete( layout );
	*/
}  // void LanGameOptionsMenuShutdown( WindowLayout *layout, void *userData )

//-------------------------------------------------------------------------------------------------
/** Lan Game Options menu update method */
//-------------------------------------------------------------------------------------------------
// BFME un-comments ZH's TheLAN->update() and adds an auto-start pass. The
// LANAPI vtable slots it calls (0x14 update, 0x38, 0xB8, 0xC0, 0xCC) are
// spelled as a TU-local facade like BfmeVirtualLanApi above; only update()
// has a proven name. The auto-start counter at VA 0x012F3D44 has no recorded
// name, so it keeps its address. StartPressed(Bool) is the matched BFME
// variant at 0x004CC980 (LanGameOptionsMenu_StartPressed.cpp).
class Rva004CD470LanApi
{
public:
	virtual void slot000() = 0;
	virtual void slot004() = 0;
	virtual void slot008() = 0;
	virtual void slot00C() = 0;
	virtual void slot010() = 0;
	virtual void update( void ) = 0;
	virtual void slot018() = 0;
	virtual void slot01C() = 0;
	virtual void slot020() = 0;
	virtual void slot024() = 0;
	virtual void slot028() = 0;
	virtual void slot02C() = 0;
	virtual void slot030() = 0;
	virtual void slot034() = 0;
	virtual void autoStart038( void ) = 0;
	virtual void slot03C() = 0;
	virtual void slot040() = 0;
	virtual void slot044() = 0;
	virtual void slot048() = 0;
	virtual void slot04C() = 0;
	virtual void slot050() = 0;
	virtual void slot054() = 0;
	virtual void slot058() = 0;
	virtual void slot05C() = 0;
	virtual void slot060() = 0;
	virtual void slot064() = 0;
	virtual void slot068() = 0;
	virtual void slot06C() = 0;
	virtual void slot070() = 0;
	virtual void slot074() = 0;
	virtual void slot078() = 0;
	virtual void slot07C() = 0;
	virtual void slot080() = 0;
	virtual void slot084() = 0;
	virtual void slot088() = 0;
	virtual void slot08C() = 0;
	virtual void slot090() = 0;
	virtual void slot094() = 0;
	virtual void slot098() = 0;
	virtual void slot09C() = 0;
	virtual void slot0A0() = 0;
	virtual void slot0A4() = 0;
	virtual void slot0A8() = 0;
	virtual void slot0AC() = 0;
	virtual void slot0B0() = 0;
	virtual void slot0B4() = 0;
	virtual Bool query0B8( void ) = 0;
	virtual void slot0BC() = 0;
	virtual GameInfo *game0C0( void ) = 0;
	virtual void slot0C4() = 0;
	virtual void slot0C8() = 0;
	virtual Bool query0CC( void ) = 0;
};

void StartPressed( Bool );
UnsignedInt g_Va012F3D44 = 0;

void LanGameOptionsMenuUpdate( WindowLayout * layout, void *userData)
{
	if(LANisShuttingDown && TheShell->isAnimFinished() && TheTransitionHandler->isFinished())
		shutdownCompleteLanGameOptionsMenu(layout);
	((Rva004CD470LanApi *)TheLAN)->update();

	if (LANbuttonPushed)
		return;

	if (((Rva004CD470LanApi *)TheLAN)->query0CC() && ((Rva004CD470LanApi *)TheLAN)->query0B8() && buttonStart && (buttonStart->winGetStatus() & 8))
	{
		GameInfo *game = ((Rva004CD470LanApi *)TheLAN)->game0C0();
		if (game)
		{
			Int i;
			for (i = 1; i < MAX_SLOTS; ++i)
			{
				GameSlot *slot = game->getSlot(i);
				if (slot && slot->isOpen())
					break;
			}
			if (i == MAX_SLOTS)
				StartPressed(FALSE);
		}
	}

	if (!((Rva004CD470LanApi *)TheLAN)->query0B8() &&
		(getenv("_EA_RTS_HEADLESS") || reinterpret_cast<const char *>(TheGlobalData)[0xb88]))
	{
		if (++g_Va012F3D44 > 30)
		{
			((Rva004CD470LanApi *)TheLAN)->autoStart038();
			g_Va012F3D44 = 0;
		}
	}
}// void LanGameOptionsMenuUpdate( WindowLayout * layout, void *userData)

//-------------------------------------------------------------------------------------------------
/** Lan Game Options menu input callback */
//-------------------------------------------------------------------------------------------------
WindowMsgHandledType LanGameOptionsMenuInput( GameWindow *window, UnsignedInt msg,
																			 WindowMsgData mData1, WindowMsgData mData2 )
{
	switch( msg ) 
	{

		// --------------------------------------------------------------------------------------------
		case GWM_CHAR:
		{
			UnsignedByte key = mData1;
			UnsignedByte state = mData2;
			if (LANbuttonPushed)
				break;

			switch( key )
			{
				// ----------------------------------------------------------------------------------------
				case KEY_ESC:
				{
					//
					// send a simulated selected event to the parent window of the
					// back/exit button
					//
					if( BitTest( state, KEY_STATE_UP ) )
					{
						TheWindowManager->winSendSystemMsg( window, GBM_SELECTED, 
																							(WindowMsgData)buttonBack, buttonBackID );
					}  // end if
					// don't let key fall through anywhere else
					return MSG_HANDLED;
				}  // end escape
			}  // end switch( key )
		}  // end char
	}  // end switch( msg )
	return MSG_IGNORED;
}//WindowMsgHandledType LanGameOptionsMenuInput( GameWindow *window, UnsignedInt msg,


//-------------------------------------------------------------------------------------------------
/** Lan Game Options menu window system callback */
//-------------------------------------------------------------------------------------------------
// The interfaces LanGameOptionsMenuSystem reaches, at their BFME vtable slots.
class BfmeSystemLANAPI
{
public:
	virtual void slot000() = 0;
	virtual void slot004() = 0;
	virtual void slot008() = 0;
	virtual void slot00C() = 0;
	virtual void slot010() = 0;
	virtual void slot014() = 0;
	virtual void slot018() = 0;
	virtual void slot01C() = 0;
	virtual void slot020() = 0;
	virtual void slot024() = 0;
	virtual void slot028() = 0;
	virtual void slot02C() = 0;
	virtual void slot030() = 0;
	virtual void RequestGameLeave() = 0;
	virtual void RequestAccept() = 0;
	virtual void slot03C() = 0;
	virtual void RequestChat( UnicodeString message, LANAPIInterface::ChatType format ) = 0;
	virtual void slot044() = 0;
	virtual void slot048() = 0;
	virtual void slot04C() = 0;
	virtual void slot050() = 0;
	virtual void requestSerializedGameInfo( Bool unused, BfmePlayerTemplateAddress *destination ) = 0;
	virtual void slot058() = 0;
	virtual void slot05C() = 0;
	virtual void slot060() = 0;
	virtual void slot064() = 0;
	virtual void slot068() = 0;
	virtual void slot06C() = 0;
	virtual void slot070() = 0;
	virtual void slot074() = 0;
	virtual void slot078() = 0;
	virtual void slot07C() = 0;
	virtual void OnPlayerLeave( UnicodeString player ) = 0;
	virtual void slot084() = 0;
	virtual void slot088() = 0;
	virtual void slot08C() = 0;
	virtual void slot090() = 0;
	virtual void slot094() = 0;
	virtual void slot098() = 0;
	virtual void slot09C() = 0;
	virtual void slot0A0() = 0;
	virtual void slot0A4() = 0;
	virtual void slot0A8() = 0;
	virtual void slot0AC() = 0;
	virtual void slot0B0() = 0;
	virtual void slot0B4() = 0;
	virtual Bool AmIHost() = 0;
	virtual void slot0BC() = 0;
	virtual LANGameInfo *GetMyGame() = 0;
};

class BfmeSystemWindowManager
{
public:
	virtual void slot000() = 0;
	virtual void slot004() = 0;
	virtual void slot008() = 0;
	virtual void slot00C() = 0;
	virtual void slot010() = 0;
	virtual void slot014() = 0;
	virtual void slot018() = 0;
	virtual void slot01C() = 0;
	virtual void slot020() = 0;
	virtual void slot024() = 0;
	virtual void slot028() = 0;
	virtual void slot02C() = 0;
	virtual void slot030() = 0;
	virtual void slot034() = 0;
	virtual void slot038() = 0;
	virtual void slot03C() = 0;
	virtual void slot040() = 0;
	virtual void slot044() = 0;
	virtual void slot048() = 0;
	virtual void slot04C() = 0;
	virtual void slot050() = 0;
	virtual void slot054() = 0;
	virtual void slot058() = 0;
	virtual void slot05C() = 0;
	virtual void slot060() = 0;
	virtual void slot064() = 0;
	virtual void slot068() = 0;
	virtual WindowLayout *winCreateLayout( AsciiString filename ) = 0;
};

class BfmeSystemLayout
{
public:
	virtual void runInit( void *userData = NULL ) = 0;
	virtual ~BfmeSystemLayout();
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void hide( Bool hide ) = 0;
	virtual void bringForward() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void destroyWindows() = 0;
};

struct BfmeSystemConnectInfo : GameSlotConnectInfo
{
	BfmeSystemConnectInfo()
	{
		m_nat = (FirewallHelperClass::FirewallBehaviorType)0;
		m_port = 0;
	}
};

// Retail tests the string inline here and through StringBase::isEmpty below.
static __forceinline Bool bfmeIsEmptyText( const UnicodeString &text )
{
	const void *data = *(const void *const *)&text;
	return data == NULL || ((const unsigned short *)data)[ 2 ] == 0;
}

extern "C" void __identifier( "?_bfme_terminateChildProcesses@GameEngine@@AAEXXZ" )() throw( ... );
// Pinned name of GameEngine::_bfme_terminateChildProcesses, which is private.
class BfmeT1061
{
public:
	__forceinline void bfmeTail1061(  )
	{
		union { void (*symbol)(); void (BfmeT1061::*member)(  ); } call;
		call.symbol = &__identifier( "?_bfme_terminateChildProcesses@GameEngine@@AAEXXZ" );
		(this->*call.member)(  );
	}
};

// The LAN game's host test is a direct call to 0x0068D4A0 in this function.
class BfmeSystemGameInfo
{
public:
	__forceinline char amIHost() { return ((BfmeThing935B *)this)->bfmeGo935B(); }
};

// Retail 0x004CDF20, 1,718 bytes.
WindowMsgHandledType LanGameOptionsMenuSystem( GameWindow *window, UnsignedInt msg, 
														 WindowMsgData mData1, WindowMsgData mData2 )
{
	UnicodeString txtInput;
	switch( msg )
	{
		//-------------------------------------------------------------------------------------------------	
		case GWM_CREATE:
			{
				break;
			} // case GWM_DESTROY:
		//-------------------------------------------------------------------------------------------------
		case GWM_DESTROY:
			{
				break;
			} // case GWM_DESTROY:
		//-------------------------------------------------------------------------------------------------
		case GWM_INPUT_FOCUS:
			{	
				// if we're givin the opportunity to take the keyboard focus we must say we want it
				if( mData1 == TRUE )
					*(Bool *)mData2 = TRUE;

				return MSG_HANDLED;
			}//case GWM_INPUT_FOCUS:
		//-------------------------------------------------------------------------------------------------
		case GCM_SELECTED:
			{
				if (LANbuttonPushed)
					break;
				GameWindow *control = (GameWindow *)mData1;
				Int controlID = control->winGetWindowId();
				LANGameInfo *myGame = ((BfmeSystemLANAPI *)TheLAN)->GetMyGame();

				  for (Int i = 0; i < MAX_SLOTS; i++)
				  {
					  if (controlID == comboBoxColorID[i])
					  {
						  handleColorSelection004CB3F0(i);
					  }
					  else if (controlID == comboBoxPlayerTemplateID[i])
					  {
						  handlePlayerTemplateSelection004CD820(i);
					  }
					  else if (controlID == comboBoxTeamID[i])
					  {
						  handleTeamSelection(i);
					  }
					  else if( controlID == comboBoxPlayerID[i] && ((BfmeSystemGameInfo *)myGame)->amIHost() )
					  {
						  // We don't have anything that'll happen if we click on ourselves
						  if(i == ((BfmeVirtualLanGameInfo *)myGame)->getLocalSlotNum())
						   break;
						  // Get
						  Int pos = -1;
						  GadgetComboBoxGetSelectedPos(comboBoxPlayer[i], &pos);
						  if( pos != SLOT_PLAYER && pos >= 0)
						  {
							  GameSlot *slot = myGame->getSlot(i);
							  if( slot->getState() == SLOT_PLAYER )
							  {
								  UnicodeString name = myGame->getPlayerName(i);
								  slot->setState(SlotState(pos), UnicodeString::TheEmptyString, &BfmeSystemConnectInfo());
								  ((BfmePlayerTemplateGameInfo *)myGame)->resetAccepted();
								  ((BfmeSystemLANAPI *)TheLAN)->OnPlayerLeave(name);
							  }
							  else if( slot->getState() != pos )
							  {
								  Bool wasAI = slot->isAI();
								  slot->setState(SlotState(pos), UnicodeString::TheEmptyString, &BfmeSystemConnectInfo());
								  Bool isAI = slot->isAI();
								  if (wasAI || isAI)
									  ((BfmePlayerTemplateGameInfo *)myGame)->resetAccepted();
								  if (wasAI != isAI)
									  PopulatePlayerTemplateComboBox(i, comboBoxPlayerTemplate, myGame, wasAI);
								  if (!s_isIniting)
								  {
									  ((BfmeSystemLANAPI *)TheLAN)->requestSerializedGameInfo(TRUE, &BfmePlayerTemplateAddress());
									  lanUpdateSlotList004CAF70();
								  }
							  }
							  if( slot->getStartPos() >= 0 && !rva004CD5F0SlotFitsStartPosition(myGame, slot->getStartPos(), i) )
								  handleStartPositionSelection(i, -1);
						  }
              break;
            }
          }
			}// case GCM_SELECTED:
			// Retail has no break here: a selection message also runs the button
			// handling below, as in WOLGameSetupMenuSystem.
		//-------------------------------------------------------------------------------------------------
		case GBM_SELECTED:
			{
				if (LANbuttonPushed)
					break;
				GameWindow *control = (GameWindow *)mData1;
				Int controlID = control->winGetWindowId();

				if ( controlID == buttonBackID )
				{
					if( mapSelectLayout )
						{
							((BfmeSystemLayout *)mapSelectLayout)->destroyWindows();
							delete ((BfmeSystemLayout *)mapSelectLayout);
							mapSelectLayout = NULL;
						}
					((BfmeSystemLANAPI *)TheLAN)->RequestGameLeave();
					((BfmeT1061 *)TheGameEngine)->bfmeTail1061();
					//TheShell->pop();

				} //if ( controlID == buttonBack )				
				else if ( controlID == buttonEmoteID )
				{
					// read the user's input
					txtInput.set(GadgetTextEntryGetText( textEntryChat ));
					// Clear the text entry line
					GadgetTextEntrySetText(textEntryChat, UnicodeString::TheEmptyString);
					// Clean up the text (remove leading/trailing chars, etc)
					txtInput.trim();
					// Echo the user's input to the chat window
					if (!bfmeIsEmptyText(txtInput))
						((BfmeSystemLANAPI *)TheLAN)->RequestChat(txtInput, LANAPIInterface::LANCHAT_EMOTE);
				} //if ( controlID == buttonEmote )
				else if ( controlID == buttonSelectMapID )
				{
					//buttonBack->winEnable( false );
				
					mapSelectLayout = ((BfmeSystemWindowManager *)TheWindowManager)->winCreateLayout( AsciiString( "Menus/LanMapSelectMenu.wnd" ) );
					((BfmeSystemLayout *)mapSelectLayout)->runInit();
					((BfmeSystemLayout *)mapSelectLayout)->hide( FALSE );
					((BfmeSystemLayout *)mapSelectLayout)->bringForward();

				}
				else if ( controlID == buttonStartID )
				{
					if (((BfmeSystemLANAPI *)TheLAN)->AmIHost())
					{
						StartPressed(TRUE);
						//TheLAN->RequestGameStart();
					}
					else
					{
						//I'm the Client... send an accept message to the host.
						((BfmeSystemLANAPI *)TheLAN)->RequestAccept();

						// Disable the accept button
						EnableAcceptControls(TRUE, ((BfmeSystemLANAPI *)TheLAN)->GetMyGame(), comboBoxPlayer, comboBoxColor, comboBoxPlayerTemplate,
							comboBoxTeam, buttonAccept, buttonStart, buttonMapStartPosition);
						
					}
				}
				else
				{
					for (Int i = 0; i < MAX_SLOTS; i++)
					{
						if (controlID == buttonMapStartPositionID[i])
						{
							LANGameInfo *game = ((BfmeSystemLANAPI *)TheLAN)->GetMyGame();
							Int playerIdxInPos = -1;
							for (Int j=0; j<MAX_SLOTS; ++j)
							{
								LANGameSlot *slot = (LANGameSlot *)((BfmeLANGameSlots *)game)->getLANSlot(j);
								if (slot && slot->getStartPos() == i)
								{
									playerIdxInPos = j;
									break;
								}
							}
							if (playerIdxInPos >= 0)
							{
								LANGameSlot *slot = (LANGameSlot *)((BfmeLANGameSlots *)game)->getLANSlot(playerIdxInPos);
								if (playerIdxInPos == ((BfmeVirtualLanGameInfo *)game)->getLocalSlotNum() || (((BfmeSystemGameInfo *)game)->amIHost() && slot && slot->isAI()))
								{
									// it's one of my type.  Try to change it.
									Int nextPlayer = getNextSelectablePlayer(playerIdxInPos+1, i);
									handleStartPositionSelection(playerIdxInPos, -1);
									if (nextPlayer >= 0)
									{
										handleStartPositionSelection(nextPlayer, i);
									}
								}
							}
							else
							{
								// nobody in the slot - put us in
								Int nextPlayer = getNextSelectablePlayer(0, i);
								if (nextPlayer < 0)
									nextPlayer = getFirstSelectablePlayer(game, i);
								if (nextPlayer >= 0)
								handleStartPositionSelection(nextPlayer, i);
							}
						}
					}
				}

				break;
			}// case GBM_SELECTED:
		//-------------------------------------------------------------------------------------------------
		case GBM_SELECTED_RIGHT:
		{
			if (LANbuttonPushed)
				break;

			GameWindow *control = (GameWindow *)mData1;
			Int controlID = control->winGetWindowId();
			for (Int i = 0; i < MAX_SLOTS; i++)
			{
				if (controlID == buttonMapStartPositionID[i])
				{
					LANGameInfo *game = ((BfmeSystemLANAPI *)TheLAN)->GetMyGame();
					Int playerIdxInPos = -1;
					for (Int j=0; j<MAX_SLOTS; ++j)
					{
						LANGameSlot *slot = (LANGameSlot *)((BfmeLANGameSlots *)game)->getLANSlot(j);
						if (slot && slot->getStartPos() == i)
						{
							playerIdxInPos = j;
							break;
						}
					}
					if (playerIdxInPos >= 0)
					{
						LANGameSlot *slot = (LANGameSlot *)((BfmeLANGameSlots *)game)->getLANSlot(playerIdxInPos);
						if (playerIdxInPos == ((BfmeVirtualLanGameInfo *)game)->getLocalSlotNum() || (((BfmeSystemGameInfo *)game)->amIHost() && slot && slot->isAI()))
						{
							// it's one of my type.  Remove it.
							handleStartPositionSelection(playerIdxInPos, -1);
						}
					}
				}
			}					
			break;
		}
		//-------------------------------------------------------------------------------------------------
		case GEM_EDIT_DONE:
			{
				if (LANbuttonPushed)
					break;
				GameWindow *control = (GameWindow *)mData1;
				Int controlID = control->winGetWindowId();

				// Take the user's input and echo it into the chat window as well as
				// send it to the other clients on the lan
				if ( controlID == textEntryChatID )
				{
					
					// read the user's input
					txtInput.set(GadgetTextEntryGetText( textEntryChat ));
					// Clear the text entry line
					GadgetTextEntrySetText(textEntryChat, UnicodeString::TheEmptyString);
					// Clean up the text (remove leading/trailing chars, etc)
					txtInput.trim();
					// Echo the user's input to the chat window
					if (!txtInput.isEmpty())
						((BfmeSystemLANAPI *)TheLAN)->RequestChat(txtInput, LANAPIInterface::LANCHAT_NORMAL);

				}// if ( controlID == textEntryChatID )
				break;
			}
		//-------------------------------------------------------------------------------------------------
		default:
			return MSG_IGNORED;
	}//Switch
	return MSG_HANDLED;
}//WindowMsgHandledType LanGameOptionsMenuSystem( GameWindow *window, UnsignedInt msg, 

//-------------------------------------------------------------------------------------------------
/** Utility FUnction used as a bridge from other windows to this one */
//-------------------------------------------------------------------------------------------------
void PostToLanGameOptions( PostToLanGameType post )
{
	if (post >= POST_TO_LAN_GAME_TYPE_COUNT)
		return;
	LanPositionStartSpots();
	switch (post)
	{
			//-------------------------------------------------------------------------------------------------
		case SEND_GAME_OPTS:
		{
			LANGameInfo *game = TheLAN->GetMyGame();
			game->resetAccepted();			
			updateGameOptions();		
			lanUpdateSlotList();
			
			//buttonBack->winEnable( true );
			
			for(Int i = 0; i < MAX_SLOTS; ++i)
			{
				game->getSlot(i)->setStartPos(-1);
			}

			TheLAN->RequestGameOptions(GenerateGameOptionsString(), true);
			break;
		}		//-------------------------------------------------------------------------------------------------
		case MAP_BACK:
		{
				//buttonBack->winEnable( true );
		}
		default:
			return;
	}
}

class BfmeStartPositionLANAPI
{
public:
	virtual void slot00() = 0; virtual void slot04() = 0; virtual void slot08() = 0;
	virtual void slot0C() = 0; virtual void slot10() = 0; virtual void slot14() = 0;
	virtual void slot18() = 0; virtual void slot1C() = 0; virtual void slot20() = 0;
	virtual void slot24() = 0; virtual void slot28() = 0; virtual void slot2C() = 0;
	virtual void slot30() = 0; virtual void slot34() = 0; virtual void slot38() = 0;
	virtual void slot3C() = 0; virtual void slot40() = 0; virtual void slot44() = 0;
	virtual void slot48() = 0; virtual void slot4C() = 0;
	virtual void RequestGameOptions( AsciiString options, Bool isPublic,
		const BfmeStartPositionAddress &address = BfmeStartPositionAddress() ) = 0;
	virtual void requestSerializedGameInfo( Bool unused,
		BfmeStartPositionAddress *destination ) = 0;
	virtual void slot58() = 0; virtual void slot5C() = 0; virtual void slot60() = 0;
	virtual void slot64() = 0; virtual void slot68() = 0; virtual void slot6C() = 0;
	virtual void slot70() = 0; virtual void slot74() = 0; virtual void slot78() = 0;
	virtual void slot7C() = 0; virtual void slot80() = 0; virtual void slot84() = 0;
	virtual void slot88() = 0; virtual void slot8C() = 0; virtual void slot90() = 0;
	virtual void slot94() = 0; virtual void slot98() = 0; virtual void slot9C() = 0;
	virtual void slotA0() = 0; virtual void slotA4() = 0; virtual void slotA8() = 0;
	virtual void slotAC() = 0; virtual void slotB0() = 0; virtual void slotB4() = 0;
	virtual void slotB8() = 0; virtual void slotBC() = 0;
	virtual LANGameInfo *GetMyGame() = 0;
};

class BfmeStartPositionGameInfo
{
public:
	virtual void slot00() = 0; virtual void slot04() = 0; virtual void slot08() = 0;
	virtual void slot0C() = 0; virtual void slot10() = 0; virtual void slot14() = 0;
	virtual void resetAccepted() = 0;
};

class BfmeStartPositionMap
{
	char m_unmodelled[ 0x58 ];

public:
	struct StartPosition
	{
		Int m_position;
		char m_unmodelled[ 16 ];
	};

	StartPosition m_startPositions[ 1 ];
};

class BfmeStartPositionVector
{
public:
	const Int *begin() const { return (const Int *)this; }
	Int size() const { return 8; }
};

class BfmeStartPositionMapVector
{
	char m_unmodelled[ 0x58 ];

public:
	BfmeStartPositionVector m_startPositions;
	const Int *begin() const { return m_startPositions.begin(); }
	Int size() const { return m_startPositions.size(); }
};


__forceinline LANGameInfo *bfmeStartPositionGetMyGame( BfmeStartPositionLANAPI *lan )
{
	return lan->GetMyGame();
}

static void rva004CB5E0Update( Int player )
{
	GameWindow *combo = buttonMapStartPosition[ player ];
	Int selected;
	GadgetComboBoxGetSelectedPos( combo, &selected );
	Int team = (Int)GadgetComboBoxGetItemData( combo, selected );
	LANGameInfo *myGame = ( (BfmeStartPositionLANAPI *)TheLAN )->GetMyGame();
	if ( myGame )
	{
		Rva0068D3E0Slot *slot =
			((Rva0068D3E0Arr *)myGame)->at( player );
		if ( team == slot->getTeam() )
			return;
		slot->setTeam( team );
		( (BfmeStartPositionGameInfo *)myGame )->resetAccepted();
		if ( ( (BfmeThing935B *)myGame )->bfmeGo935B() )
		{
			if ( !s_isIniting )
			{
				( (BfmeStartPositionGameInfo *)myGame )->resetAccepted();
				BfmeStartPositionAddress address;
				( (BfmeStartPositionLANAPI *)TheLAN )->requestSerializedGameInfo( TRUE, &address );
				lanUpdateSlotList004CAF70();
			}
		}
		else if ( AreSlotListUpdatesEnabled() )
		{
			AsciiString options;
			options.format( "Team=%d", team );
			( (BfmeStartPositionLANAPI *)TheLAN )->RequestGameOptions( options, TRUE );
		}

		Int startPos = slot->getStartPos();
		if ( startPos < 0 )
			return;
		const MapMetaData *map = TheMapCache->findMap( myGame->getMap() );
		if ( !map )
			return;
		const BfmeStartPositionVector &positions =
			( (const BfmeStartPositionMapVector *)map )->m_startPositions;
		Int mapStartPos = positions.begin()[ startPos * ( positions.size() - 3 ) ];
		if ( mapStartPos < 0 )
			return;

		Int index = 0;
		Int count = GadgetComboBoxGetLength( combo );
		if ( count <= 0 )
			return;
		while ( index < count )
		{
			if ( (Int)GadgetComboBoxGetItemData( combo, index ) == mapStartPos )
			{
				GadgetComboBoxSetSelectedPos( combo, index, FALSE );
				return;
			}
			++index;
			count = GadgetComboBoxGetLength( combo );
		}
	}
}

void rva004CB5E0ProbeCaller( Int player )
{
	rva004CB5E0Update( player );
}

static void rva004CB810StartPosition( Int player, Int startPos )
{
	LANGameInfo *myGame =
		bfmeStartPositionGetMyGame( (BfmeStartPositionLANAPI *)TheLAN );
	if ( myGame )
	{
		Rva0068D3E0Slot *slot =
			((Rva0068D3E0Arr *)myGame)->at( player );
		if ( startPos == slot->m_startPos )
			return;

		if ( startPos >= 0 )
		{
			for ( Int i = 0; i < MAX_SLOTS; ++i )
			{
				if ( i != player && myGame->getSlot( i )->getStartPos() == startPos )
					return;
			}
		}

		slot->m_startPos = startPos;
		if ( ( (BfmeThing935B *)myGame )->bfmeGo935B() )
		{
			if ( !s_isIniting )
			{
				( (BfmeStartPositionGameInfo *)myGame )->resetAccepted();
				BfmeStartPositionAddress address;
				( (BfmeStartPositionLANAPI *)TheLAN )->requestSerializedGameInfo( TRUE, &address );
				lanUpdateSlotList004CAF70();
			}
		}
		else if ( AreSlotListUpdatesEnabled() )
		{
			AsciiString options;
			options.format( "StartPos=%d", slot->getStartPos() );
			( (BfmeStartPositionLANAPI *)TheLAN )->RequestGameOptions( options, TRUE );
		}

		GameWindow *button = buttonMapStartPosition[ player ];
		button->winEnable( TRUE );
		if ( startPos < 0 )
			return;

		const MapMetaData *map = TheMapCache->findMap( myGame->getMap() );
		if ( !map )
			return;
		const BfmeStartPositionMapVector *mapVector =
			(const BfmeStartPositionMapVector *)map;
		Int mapStartPos = mapVector->begin()[ startPos * ( mapVector->size() - 3 ) ];
		if ( mapStartPos < 0 )
			return;

		Int index = 0;
		Int count = GadgetComboBoxGetLength( button );
		if ( count <= 0 )
			return;
		while ( index < count )
		{
			if ( (Int)GadgetComboBoxGetItemData( button, index ) == mapStartPos )
			{
				GadgetComboBoxSetSelectedPos( button, index, FALSE );
				rva004CB5E0Update( player );
				button->winEnable( FALSE );
				return;
			}
			++index;
			count = GadgetComboBoxGetLength( button );
		}
	}
}

void rva004CB810ProbeCaller( Int player, Int startPos )
{
	rva004CB810StartPosition( player, startPos );
}

void d_004cc660( void )
{
	LANGameInfo *theGame = ((BfmeTargetLanApi *)TheLAN)->GetMyGame();
	UnicodeString mapDisplayName;
	if (theGame && AreSlotListUpdatesEnabled())
	{
		const GameSlot *localSlot = theGame->getConstSlot(
			((BfmeVirtualLanGameInfo *)theGame)->getLocalSlotNum());
		const MapMetaData *mapData = TheMapCache->findMap(
			((BfmeTargetLanApi *)TheLAN)->GetMyGame()->getMap());
		if (mapData && localSlot && localSlot->hasMap())
		{
			mapDisplayName.format(UnicodeString(L"%ls"),
				BfmeTargetUnicodeString(*(const UnicodeString *)&
					((const BfmeTargetMapMetaData *)mapData)->m_displayName));
		}
		else
		{
			AsciiString s = ((BfmeTargetLanApi *)TheLAN)->GetMyGame()->getMap();
			if (s.reverseFind('\\'))
				s = s.reverseFind('\\') + 1;
			mapDisplayName.format(UnicodeString(L"%hs"),
				BfmeTargetAsciiString(s));
		}
		UnicodeString old = GadgetStaticTextGetText(textEntryMapDisplay);
		if (old.compare(mapDisplayName) != 0)
		{
			if (reinterpret_cast<BfmeObj935C * &>(g_rva012F4998LanLobby))
				((Rva00516B50 *)reinterpret_cast<BfmeObj935C * &>(g_rva012F4998LanLobby))->apply();
			else
				bfmeGo1023F();
		}
		GadgetStaticTextSetText(textEntryMapDisplay, mapDisplayName);
	}
}
