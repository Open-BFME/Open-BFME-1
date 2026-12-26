// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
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

// FILE: Chat.cpp //////////////////////////////////////////////////////
// Generals GameSpy chat-related code
// Author: Matthew D. Campbell, July 2002

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "../../../../../inputs/reference/shims/peerdefs/GameNetwork/GameSpy/PeerDefs.h"
#include "../../../../../inputs/reference/shims/nat/GameNetwork/GameSpy/PeerThread.h"
#include "../../../../../inputs/reference/shims/peerdefs/GameNetwork/GameSpy/PeerDefsImplementation.h"

#include "Common/AudioEventRTS.h"
#include "Common/INI.h"
#include "GameClient/GameText.h"
#include "GameClient/GadgetListBox.h"
#include "GameClient/LanguageFilter.h"
#include "GameClient/GameWindowManager.h"
#include "GameNetwork/GameSpy/PeerDefsImplementation.h"
#include "GameNetwork/GameSpy/PeerThread.h"
#include "GameClient/InGameUI.h"
#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

#define OFFSET(x) (sizeof(Int) * (x))
// Retail .rdata 0x01117700: BFME's color array carries two offline-player
// slots the reference enum lacks, one after PlayerBuddy and one after
// PlayerIgnored, so every later slot sits one or two Ints further on.
#define RETAIL_SLOT(x) ((x) + ((x) > GSCOLOR_PLAYER_BUDDY) + ((x) > GSCOLOR_PLAYER_IGNORED))
static const FieldParse GameSpyColorFieldParse[] = 
{

	{ "Default",						INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_DEFAULT)) },
	{ "CurrentRoom",				INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CURRENTROOM)) },
	{ "ChatRoom",						INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_ROOM)) },
	{ "Game",								INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_GAME)) },
	{ "GameFull",						INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_GAME_FULL)) },
	{ "GameCRCMismatch",		INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_GAME_CRCMISMATCH)) },
	{ "PlayerNormal",				INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_PLAYER_NORMAL)) },
	{ "PlayerOwner",				INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_PLAYER_OWNER)) },
	{ "PlayerBuddy",				INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_PLAYER_BUDDY)) },
	{ "OfflinePlayerBuddy",	INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_PLAYER_BUDDY) + 1) },
	{ "PlayerSelf",					INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_PLAYER_SELF)) },
	{ "PlayerIgnored",			INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_PLAYER_IGNORED)) },
	{ "OfflinePlayerIgnored",	INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_PLAYER_IGNORED) + 1) },
	{ "ChatNormal",					INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CHAT_NORMAL)) },
	{ "ChatEmote",					INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CHAT_EMOTE)) },
	{ "ChatOwner",					INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CHAT_OWNER)) },
	{ "ChatOwnerEmote",			INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CHAT_OWNER_EMOTE)) },
	{ "ChatPriv",						INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CHAT_PRIVATE)) },
	{ "ChatPrivEmote",			INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CHAT_PRIVATE_EMOTE)) },
	{ "ChatPrivOwner",			INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CHAT_PRIVATE_OWNER)) },
	{ "ChatPrivOwnerEmote",	INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CHAT_PRIVATE_OWNER_EMOTE)) },
	{ "ChatBuddy",					INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CHAT_BUDDY)) },
	{ "ChatSelf",						INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_CHAT_SELF)) },
	{ "AcceptTrue",					INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_ACCEPT_TRUE)) },
	{ "AcceptFalse",				INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_ACCEPT_FALSE)) },
	{ "MapSelected",				INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_MAP_SELECTED)) },
	{ "MapUnselected",			INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_MAP_UNSELECTED)) },
	{ "MOTD",								INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_MOTD)) },
	{ "MOTDHeading",				INI::parseColorInt,	NULL,	OFFSET(RETAIL_SLOT(GSCOLOR_MOTD_HEADING)) },

	{ NULL,					NULL,						NULL,						0 }  // keep this last

};

void INI::parseOnlineChatColorDefinition( INI* ini )
{
	// parse the ini definition
	ini->initFromINI( GameSpyColor, GameSpyColorFieldParse );
}


Color GameSpyColor[GSCOLOR_MAX] =
{
	GameMakeColor(255,255,255,255),	// GSCOLOR_DEFAULT
	GameMakeColor(255,255,  0,255),	// GSCOLOR_CURRENTROOM
	GameMakeColor(255,255,255,255),	// GSCOLOR_ROOM
	GameMakeColor(128,128,0,255),		// GSCOLOR_GAME
	GameMakeColor(128,128,128,255),	// GSCOLOR_GAME_FULL
	GameMakeColor(128,128,128,255),	// GSCOLOR_GAME_CRCMISMATCH
	GameMakeColor(255,255,255,255),	// GSCOLOR_PLAYER_NORMAL
	GameMakeColor(255,  0,255,255),	// GSCOLOR_PLAYER_OWNER
	GameMakeColor(255,  0,128,255),	// GSCOLOR_PLAYER_BUDDY
	GameMakeColor(255,  0,  0,255),	// GSCOLOR_PLAYER_SELF
	GameMakeColor(128,128,128,255),	// GSCOLOR_PLAYER_IGNORED
	GameMakeColor(255,255,255,255),		// GSCOLOR_CHAT_NORMAL
	GameMakeColor(255,128,0,255),		// GSCOLOR_CHAT_EMOTE,
	GameMakeColor(255,255,0,255),		// GSCOLOR_CHAT_OWNER,
	GameMakeColor(128,255,0,255),		// GSCOLOR_CHAT_OWNER_EMOTE,
	GameMakeColor(0,0,255,255),			// GSCOLOR_CHAT_PRIVATE,
	GameMakeColor(0,255,255,255),		// GSCOLOR_CHAT_PRIVATE_EMOTE,
	GameMakeColor(255,0,255,255),		// GSCOLOR_CHAT_PRIVATE_OWNER,
	GameMakeColor(255,128,255,255),	// GSCOLOR_CHAT_PRIVATE_OWNER_EMOTE,
	GameMakeColor(255,  0,255,255),	// GSCOLOR_CHAT_BUDDY,
	GameMakeColor(255,  0,128,255),	// GSCOLOR_CHAT_SELF,
	GameMakeColor(  0,255,  0,255),	// GSCOLOR_ACCEPT_TRUE,
	GameMakeColor(255,  0,  0,255),	// GSCOLOR_ACCEPT_FALSE,
	GameMakeColor(255,255,  0,255),	// GSCOLOR_MAP_SELECTED,
	GameMakeColor(255,255,255,255),	// GSCOLOR_MAP_UNSELECTED,
	GameMakeColor(255,255,255,255),	// GSCOLOR_MOTD,
	GameMakeColor(255,255,  0,255),	// GSCOLOR_MOTD_HEADING,
};

// ?sendChat@GameSpyInfo@@UAE_NVUnicodeString@@_NPAVGameWindow@@@Z: retail body 0x00626230 lives in game/GameEngine/Source/GameNetwork/GameSpy/GameSpyInfoSendChat.cpp; the Zero Hour body here was a second strong definition.


// ?addChat@GameSpyInfo@@UAEXVPlayerInfo@@VUnicodeString@@_N2PAVGameWindow@@@Z: retail body 0x00625AF0 lives in game/GameEngine/Source/GameNetwork/GameSpy/Chat_addChat.cpp; the Zero Hour body here was a second strong definition.

// byte-exact reconstruction: game/GameEngine/Source/GameNetwork/GameSpy/PeerDefsRegisterTextWindow.cpp
// ?registerTextWindow@GameSpyInfo@@UAEXPAVGameWindow@@@Z: retail body 0x00626060 lives in game/GameEngine/Source/GameNetwork/GameSpy/PeerDefsRegisterTextWindow.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of the inline rows forced here.
// insert_unique, 0x00625940, is matched in GameWindowTreeInsertUnique.cpp and _M_erase
// is emitted by PeerDefs.cpp; the copies this file would emit differ.
namespace _STL
{
typedef _Rb_tree<GameWindow *, GameWindow *, _Identity<GameWindow *>, less<GameWindow *>,
	allocator<GameWindow *> > ChatGameWindowTree;
typedef pair<ChatGameWindowTree::iterator, bool> ChatGameWindowInsertResult;
template <> pair<ChatGameWindowTree::iterator, bool> ChatGameWindowTree::insert_unique(GameWindow *const &);
template <> void ChatGameWindowTree::_M_erase(_Rb_tree_node<GameWindow *> *);
}

// ?forceChatGameWindowSetInsert@@YAPAXXZ absent-from-retail
void *forceChatGameWindowSetInsert() { typedef std::set<GameWindow *> WindowSet; std::pair<WindowSet::iterator, bool> (WindowSet::*f)(GameWindow *const &) = &WindowSet::insert; return *(void **)&f; }
// ?forceChatGameWindowInsertResult@@YAPAV?$pair@U?$_Rb_tree_iterator@PAVGameWindow@@U?$_Nonconst_traits@PAVGameWindow@@@_STL@@@_STL@@_N@_STL@@PAV12@ABU?$_Rb_tree_iterator@PAVGameWindow@@U?$_Nonconst_traits@PAVGameWindow@@@_STL@@@2@AB_N@Z absent-from-retail
std::ChatGameWindowInsertResult *forceChatGameWindowInsertResult(const std::ChatGameWindowTree::iterator &it, const bool &added)
{
	return new std::ChatGameWindowInsertResult(it, added);
}

// ?unregisterTextWindow@GameSpyInfo@@ present-unmatched
void GameSpyInfo::unregisterTextWindow( GameWindow *win )
{
	m_textWindows.erase(win);
}

