// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/subsystem_nine_slots /Iinputs/reference/shims/functionlexicon /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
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

// FILE: FunctionLexicon.cpp //////////////////////////////////////////////////////////////////////
// Created:    Colin Day, September 2001
// Desc:       Collection of function pointers to help us in managing
//						 and assign callbacks
///////////////////////////////////////////////////////////////////////////////////////////////////

#include "subsystem_nine_slots.h"	// Ahead of the headers that would supply the six-slot base
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/FunctionLexicon.h"
#include "GameClient/GameWindow.h"
#include "GameClient/GameWindowManager.h"
#include "GameClient/GUICallbacks.h"
#include "GameClient/Gadget.h"

// Popup Ladder Select --------------------------------------------------------------------------
extern void PopupLadderSelectInit( WindowLayout *layout, void *userData );
extern WindowMsgHandledType PopupLadderSelectSystem( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 );
extern WindowMsgHandledType PopupLadderSelectInput( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 );

extern WindowMsgHandledType PopupBuddyNotificationSystem( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 );

// WOL Buddy Overlay Right Click menu callbacks --------------------------------------------------------------
extern void RCGameDetailsMenuInit( WindowLayout *layout, void *userData );
extern WindowMsgHandledType RCGameDetailsMenuSystem( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 );

// Beacon control bar callback --------------------------------------------------------------
extern WindowMsgHandledType BeaconWindowInput( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 );

// Popup Replay Save Menu ----------------------------------------------------------------------------------
extern void PopupReplayInit( WindowLayout *layout, void *userData );
extern void PopupReplayUpdate( WindowLayout *layout, void *userData );
extern void PopupReplayShutdown( WindowLayout *layout, void *userData );
extern WindowMsgHandledType PopupReplaySystem( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 );
extern WindowMsgHandledType PopupReplayInput( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 );

// Extended MessageBox ----------------------------------------------------------------------------------
extern WindowMsgHandledType ExtendedMessageBoxSystem( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 );

// BFME dispatch table names, independently matched at 004B6190/004B5E40.
extern WindowMsgHandledType GadgetImageComboBoxSystem(GameWindow *, UnsignedInt, WindowMsgData, WindowMsgData);
extern WindowMsgHandledType GadgetImageComboBoxInput(GameWindow *, UnsignedInt, WindowMsgData, WindowMsgData);

// BFME layout callback tables that live in the retail data image.
extern FunctionLexicon::TableEntry g_Va012A9308[];
extern FunctionLexicon::TableEntry g_Va012A9960[];
extern FunctionLexicon::TableEntry g_Va012A9B10[];
extern FunctionLexicon::TableEntry g_Va012A9C40[];
extern FunctionLexicon::TableEntry g_Va012A93D4[];

// game window draw table -----------------------------------------------------------------------
static FunctionLexicon::TableEntry gameWinDrawTable[] = 
{
	{ NAMEKEY_INVALID, "IMECandidateMainDraw",						IMECandidateMainDraw },
	{ NAMEKEY_INVALID, "IMECandidateTextAreaDraw",				IMECandidateTextAreaDraw },
	{ NAMEKEY_INVALID, NULL,																NULL }
};

// game window system table -----------------------------------------------------------------------
static FunctionLexicon::TableEntry gameWinSystemTable[] = 
{


	{ NAMEKEY_INVALID, "PassSelectedButtonsToParentSystem",	PassSelectedButtonsToParentSystem },
	{ NAMEKEY_INVALID, "PassMessagesToParentSystem",				PassMessagesToParentSystem },

	{ NAMEKEY_INVALID, "GadgetPushButtonSystem",						GadgetPushButtonSystem },
	{ NAMEKEY_INVALID, "GadgetCheckBoxSystem",							GadgetCheckBoxSystem },
	{ NAMEKEY_INVALID, "GadgetRadioButtonSystem",						GadgetRadioButtonSystem },
	{ NAMEKEY_INVALID, "GadgetTabControlSystem",						GadgetTabControlSystem },
	{ NAMEKEY_INVALID, "GadgetListBoxSystem",								GadgetListBoxSystem },
	{ NAMEKEY_INVALID, "GadgetComboBoxSystem",							GadgetComboBoxSystem },
	{ NAMEKEY_INVALID, "GadgetImageComboBoxSystem", GadgetImageComboBoxSystem },
	{ NAMEKEY_INVALID, "GadgetHorizontalSliderSystem",			GadgetHorizontalSliderSystem },
	{ NAMEKEY_INVALID, "GadgetVerticalSliderSystem",				GadgetVerticalSliderSystem },
	{ NAMEKEY_INVALID, "GadgetProgressBarSystem",						GadgetProgressBarSystem },
	{ NAMEKEY_INVALID, "GadgetStaticTextSystem",						GadgetStaticTextSystem },
	{ NAMEKEY_INVALID, "GadgetTextEntrySystem",							GadgetTextEntrySystem },
	{ NAMEKEY_INVALID, "MessageBoxSystem",									MessageBoxSystem },


	{ NAMEKEY_INVALID, "MOTDSystem",										MOTDSystem },
	{ NAMEKEY_INVALID, "SinglePlayerMenuSystem",				SinglePlayerMenuSystem },
	{ NAMEKEY_INVALID, "MapSelectMenuSystem",						MapSelectMenuSystem },
	{ NAMEKEY_INVALID, "ReplayMenuSystem",							ReplayMenuSystem },
	{ NAMEKEY_INVALID, "CreditsMenuSystem",							CreditsMenuSystem },
	{ NAMEKEY_INVALID, "LanLobbyMenuSystem",						LanLobbyMenuSystem },
	{ NAMEKEY_INVALID, "LanGameOptionsMenuSystem",			LanGameOptionsMenuSystem },
	{ NAMEKEY_INVALID, "LanMapSelectMenuSystem",				LanMapSelectMenuSystem },
	{ NAMEKEY_INVALID, "SaveLoadMenuSystem",            SaveLoadMenuSystem },
	{ NAMEKEY_INVALID, "PopupCommunicatorSystem",       PopupCommunicatorSystem },
	{ NAMEKEY_INVALID, "PopupBuddyNotificationSystem",  PopupBuddyNotificationSystem },
	{ NAMEKEY_INVALID, "PopupReplaySystem",							PopupReplaySystem },
	{ NAMEKEY_INVALID, "KeyboardOptionsMenuSystem",     KeyboardOptionsMenuSystem },
	{ NAMEKEY_INVALID, "WOLLoginMenuSystem",						WOLLoginMenuSystem },
	{ NAMEKEY_INVALID, "WOLLocaleSelectSystem",					WOLLocaleSelectSystem },
	{ NAMEKEY_INVALID, "WOLLobbyMenuSystem",						WOLLobbyMenuSystem },
	{ NAMEKEY_INVALID, "WOLGameSetupMenuSystem",				WOLGameSetupMenuSystem },
	{ NAMEKEY_INVALID, "WOLMapSelectMenuSystem",				WOLMapSelectMenuSystem },
	{ NAMEKEY_INVALID, "WOLBuddyOverlaySystem",					WOLBuddyOverlaySystem },
	{ NAMEKEY_INVALID, "WOLBuddyOverlayRCMenuSystem",		WOLBuddyOverlayRCMenuSystem },
	{ NAMEKEY_INVALID, "RCGameDetailsMenuSystem",				RCGameDetailsMenuSystem },
	{ NAMEKEY_INVALID, "GameSpyPlayerInfoOverlaySystem",GameSpyPlayerInfoOverlaySystem },
	{ NAMEKEY_INVALID, "WOLMessageWindowSystem",				WOLMessageWindowSystem },
	{ NAMEKEY_INVALID, "WOLWelcomeMenuSystem",					WOLWelcomeMenuSystem },
	{ NAMEKEY_INVALID, "WOLStatusMenuSystem",						WOLStatusMenuSystem },
	{ NAMEKEY_INVALID, "WOLQMScoreScreenSystem",				WOLQMScoreScreenSystem },
	{ NAMEKEY_INVALID, "WOLCustomScoreScreenSystem",		WOLCustomScoreScreenSystem },
	{ NAMEKEY_INVALID, "NetworkDirectConnectSystem",		NetworkDirectConnectSystem },
	{ NAMEKEY_INVALID, "PopupHostGameSystem",						PopupHostGameSystem },
	{ NAMEKEY_INVALID, "PopupJoinGameSystem",						PopupJoinGameSystem },
	{ NAMEKEY_INVALID, "PopupLadderSelectSystem",				PopupLadderSelectSystem },
	{ NAMEKEY_INVALID, "InGamePopupMessageSystem",			InGamePopupMessageSystem },
	{ NAMEKEY_INVALID, "ControlBarSystem",							ControlBarSystem },
	{ NAMEKEY_INVALID, "ControlBarObserverSystem",			ControlBarObserverSystem },
	{ NAMEKEY_INVALID, "IMECandidateWindowSystem",			IMECandidateWindowSystem },
	{ NAMEKEY_INVALID, "ReplayControlSystem",						ReplayControlSystem },
	{ NAMEKEY_INVALID, "DiplomacySystem",								DiplomacySystem },
	{ NAMEKEY_INVALID, "GeneralsExpPointsSystem",				GeneralsExpPointsSystem },
	{ NAMEKEY_INVALID, "DifficultySelectSystem",				DifficultySelectSystem },
	
	{ NAMEKEY_INVALID, "IdleWorkerSystem",							IdleWorkerSystem },
	{ NAMEKEY_INVALID, "EstablishConnectionsControlSystem", EstablishConnectionsControlSystem },
	{ NAMEKEY_INVALID, "GameInfoWindowSystem",					GameInfoWindowSystem },
	{ NAMEKEY_INVALID, "ScoreScreenSystem",							ScoreScreenSystem },
	{ NAMEKEY_INVALID, "DownloadMenuSystem",            DownloadMenuSystem },

	{ NAMEKEY_INVALID, NULL,																NULL }
};

// game window input table ------------------------------------------------------------------------
static FunctionLexicon::TableEntry gameWinInputTable[] = 
{

	{ NAMEKEY_INVALID, "GameWinBlockInput",							GameWinBlockInput },
	{ NAMEKEY_INVALID, "GadgetPushButtonInput",					GadgetPushButtonInput },
	{ NAMEKEY_INVALID, "GadgetCheckBoxInput",						GadgetCheckBoxInput },
	{ NAMEKEY_INVALID, "GadgetRadioButtonInput",				GadgetRadioButtonInput },
	{ NAMEKEY_INVALID, "GadgetTabControlInput",					GadgetTabControlInput },
	{ NAMEKEY_INVALID, "GadgetListBoxInput",						GadgetListBoxInput },
	{ NAMEKEY_INVALID, "GadgetListBoxMultiInput",				GadgetListBoxMultiInput },
	{ NAMEKEY_INVALID, "GadgetComboBoxInput",						GadgetComboBoxInput },
	{ NAMEKEY_INVALID, "GadgetImageComboBoxInput", GadgetImageComboBoxInput },
	{ NAMEKEY_INVALID, "GadgetHorizontalSliderInput",		GadgetHorizontalSliderInput },
	{ NAMEKEY_INVALID, "GadgetVerticalSliderInput",			GadgetVerticalSliderInput },
	{ NAMEKEY_INVALID, "GadgetStaticTextInput",					GadgetStaticTextInput },
	{ NAMEKEY_INVALID, "GadgetTextEntryInput",					GadgetTextEntryInput },

	{ NAMEKEY_INVALID, "MapSelectMenuInput",						MapSelectMenuInput },
	{ NAMEKEY_INVALID, "SinglePlayerMenuInput",					SinglePlayerMenuInput },
	{ NAMEKEY_INVALID, "LanLobbyMenuInput",							LanLobbyMenuInput },
	{ NAMEKEY_INVALID, "ReplayMenuInput",								ReplayMenuInput },
	{ NAMEKEY_INVALID, "CreditsMenuInput",								CreditsMenuInput },
	{ NAMEKEY_INVALID, "KeyboardOptionsMenuInput",      KeyboardOptionsMenuInput },
	{ NAMEKEY_INVALID, "PopupCommunicatorInput",        PopupCommunicatorInput },
	{ NAMEKEY_INVALID, "LanGameOptionsMenuInput",				LanGameOptionsMenuInput },
	{ NAMEKEY_INVALID, "LanMapSelectMenuInput",					LanMapSelectMenuInput },
	{ NAMEKEY_INVALID, "WOLLoginMenuInput",							WOLLoginMenuInput },
	{ NAMEKEY_INVALID, "WOLLocaleSelectInput",					WOLLocaleSelectInput },
	{ NAMEKEY_INVALID, "WOLLobbyMenuInput",							WOLLobbyMenuInput },
	{ NAMEKEY_INVALID, "WOLGameSetupMenuInput",					WOLGameSetupMenuInput },
	{ NAMEKEY_INVALID, "WOLMapSelectMenuInput",					WOLMapSelectMenuInput },
	{ NAMEKEY_INVALID, "WOLBuddyOverlayInput",					WOLBuddyOverlayInput },
	{ NAMEKEY_INVALID, "GameSpyPlayerInfoOverlayInput",	GameSpyPlayerInfoOverlayInput },
	{ NAMEKEY_INVALID, "WOLMessageWindowInput",					WOLMessageWindowInput },
	{ NAMEKEY_INVALID, "WOLWelcomeMenuInput",						WOLWelcomeMenuInput },
	{ NAMEKEY_INVALID, "WOLStatusMenuInput",						WOLStatusMenuInput },
	{ NAMEKEY_INVALID, "WOLQMScoreScreenInput",					WOLQMScoreScreenInput },
	{ NAMEKEY_INVALID, "WOLCustomScoreScreenInput",			WOLCustomScoreScreenInput },
	{ NAMEKEY_INVALID, "NetworkDirectConnectInput",			NetworkDirectConnectInput },
	{ NAMEKEY_INVALID, "PopupHostGameInput",						PopupHostGameInput },
	{ NAMEKEY_INVALID, "PopupJoinGameInput",						PopupJoinGameInput },
	{ NAMEKEY_INVALID, "PopupLadderSelectInput",				PopupLadderSelectInput },
	{ NAMEKEY_INVALID, "InGamePopupMessageInput",				InGamePopupMessageInput },
	{ NAMEKEY_INVALID, "ControlBarInput",								ControlBarInput },
	{ NAMEKEY_INVALID, "ReplayControlInput",						ReplayControlInput },
	{ NAMEKEY_INVALID, "DiplomacyInput",								DiplomacyInput },
	{ NAMEKEY_INVALID, "EstablishConnectionsControlInput", EstablishConnectionsControlInput },
	{ NAMEKEY_INVALID, "LeftHUDInput",									LeftHUDInput },
	{ NAMEKEY_INVALID, "ScoreScreenInput",							ScoreScreenInput },
	{ NAMEKEY_INVALID, "SaveLoadMenuInput",							SaveLoadMenuInput },
	{ NAMEKEY_INVALID, "BeaconWindowInput",							BeaconWindowInput },
	{ NAMEKEY_INVALID, "DifficultySelectInput",					DifficultySelectInput },
	{ NAMEKEY_INVALID, "PopupReplayInput",							PopupReplayInput },
	{ NAMEKEY_INVALID, "GeneralsExpPointsInput",				GeneralsExpPointsInput},

	{ NAMEKEY_INVALID, "DownloadMenuInput",							DownloadMenuInput },

	{ NAMEKEY_INVALID, "IMECandidateWindowInput",				IMECandidateWindowInput },
	{ NAMEKEY_INVALID, NULL,														NULL }
};

// game window tooltip table ----------------------------------------------------------------------
static FunctionLexicon::TableEntry gameWinTooltipTable[] = 
{



	{ NAMEKEY_INVALID, NULL,											NULL }
};

// window layout init table -----------------------------------------------------------------------
static FunctionLexicon::TableEntry winLayoutInitTable[] = 
{

	{ NAMEKEY_INVALID, "MainMenuInit",									MainMenuInit },
	{ NAMEKEY_INVALID, "OptionsMenuInit",								OptionsMenuInit },
	{ NAMEKEY_INVALID, "SaveLoadMenuInit",              SaveLoadMenuInit },
	{ NAMEKEY_INVALID, "SaveLoadMenuFullScreenInit",    SaveLoadMenuFullScreenInit },

	{ NAMEKEY_INVALID, "PopupCommunicatorInit",         PopupCommunicatorInit },
	{ NAMEKEY_INVALID, "KeyboardOptionsMenuInit",       KeyboardOptionsMenuInit },
	{ NAMEKEY_INVALID, "SinglePlayerMenuInit",					SinglePlayerMenuInit },
	{ NAMEKEY_INVALID, "MapSelectMenuInit",							MapSelectMenuInit },
	{ NAMEKEY_INVALID, "LanLobbyMenuInit",							LanLobbyMenuInit },
	{ NAMEKEY_INVALID, "ReplayMenuInit",								ReplayMenuInit },
	{ NAMEKEY_INVALID, "CreditsMenuInit",								CreditsMenuInit },
	{ NAMEKEY_INVALID, "LanGameOptionsMenuInit",				LanGameOptionsMenuInit },
	{ NAMEKEY_INVALID, "LanMapSelectMenuInit",					LanMapSelectMenuInit },
	{ NAMEKEY_INVALID, "SkirmishGameOptionsMenuInit",   SkirmishGameOptionsMenuInit },
	{ NAMEKEY_INVALID, "SkirmishMapSelectMenuInit",     SkirmishMapSelectMenuInit },
	{ NAMEKEY_INVALID, "ChallengeMenuInit",				ChallengeMenuInit },
	{ NAMEKEY_INVALID, "WOLLadderScreenInit",						WOLLadderScreenInit },
	{ NAMEKEY_INVALID, "WOLLoginMenuInit",							WOLLoginMenuInit },
	{ NAMEKEY_INVALID, "WOLLocaleSelectInit",						WOLLocaleSelectInit },
	{ NAMEKEY_INVALID, "WOLLobbyMenuInit",							WOLLobbyMenuInit },
	{ NAMEKEY_INVALID, "WOLGameSetupMenuInit",					WOLGameSetupMenuInit },
	{ NAMEKEY_INVALID, "WOLMapSelectMenuInit",					WOLMapSelectMenuInit },
	{ NAMEKEY_INVALID, "WOLBuddyOverlayInit",						WOLBuddyOverlayInit },
	{ NAMEKEY_INVALID, "WOLBuddyOverlayRCMenuInit",			WOLBuddyOverlayRCMenuInit },
	{ NAMEKEY_INVALID, "RCGameDetailsMenuInit",					RCGameDetailsMenuInit },
	{ NAMEKEY_INVALID, "GameSpyPlayerInfoOverlayInit",	GameSpyPlayerInfoOverlayInit },
	{ NAMEKEY_INVALID, "WOLMessageWindowInit",					WOLMessageWindowInit },
	{ NAMEKEY_INVALID, "WOLQuickMatchMenuInit",					WOLQuickMatchMenuInit },
	{ NAMEKEY_INVALID, "WOLWelcomeMenuInit",						WOLWelcomeMenuInit },
	{ NAMEKEY_INVALID, "WOLStatusMenuInit",							WOLStatusMenuInit },
	{ NAMEKEY_INVALID, "WOLQMScoreScreenInit",					WOLQMScoreScreenInit },
	{ NAMEKEY_INVALID, "WOLCustomScoreScreenInit",			WOLCustomScoreScreenInit },
	{ NAMEKEY_INVALID, "NetworkDirectConnectInit",			NetworkDirectConnectInit },
	{ NAMEKEY_INVALID, "PopupHostGameInit",							PopupHostGameInit },
	{ NAMEKEY_INVALID, "PopupJoinGameInit",							PopupJoinGameInit },
	{ NAMEKEY_INVALID, "PopupLadderSelectInit",					PopupLadderSelectInit },
	{ NAMEKEY_INVALID, "InGamePopupMessageInit",				InGamePopupMessageInit },
	{ NAMEKEY_INVALID, "GameInfoWindowInit",						GameInfoWindowInit },
	{ NAMEKEY_INVALID, "ScoreScreenInit",								ScoreScreenInit },
	{ NAMEKEY_INVALID, "DownloadMenuInit",              DownloadMenuInit },
	{ NAMEKEY_INVALID, "DifficultySelectInit",          DifficultySelectInit },
	{ NAMEKEY_INVALID, "PopupReplayInit",							  PopupReplayInit },

	{ NAMEKEY_INVALID, NULL,														NULL }  // keep this last

};

// window layout update table ---------------------------------------------------------------------
static FunctionLexicon::TableEntry winLayoutUpdateTable[] = 
{

	{ NAMEKEY_INVALID, "MainMenuUpdate",								MainMenuUpdate },
	{ NAMEKEY_INVALID, "OptionsMenuUpdate",							OptionsMenuUpdate },
	{ NAMEKEY_INVALID, "SinglePlayerMenuUpdate",				SinglePlayerMenuUpdate },
	{ NAMEKEY_INVALID, "MapSelectMenuUpdate",						MapSelectMenuUpdate },
	{ NAMEKEY_INVALID, "LanLobbyMenuUpdate",						LanLobbyMenuUpdate },
	{ NAMEKEY_INVALID, "ReplayMenuUpdate",							ReplayMenuUpdate },
	{ NAMEKEY_INVALID, "SaveLoadMenuUpdate",							SaveLoadMenuUpdate },
	
	{ NAMEKEY_INVALID, "CreditsMenuUpdate",							CreditsMenuUpdate },
	{ NAMEKEY_INVALID, "LanGameOptionsMenuUpdate",			LanGameOptionsMenuUpdate },
	{ NAMEKEY_INVALID, "LanMapSelectMenuUpdate",				LanMapSelectMenuUpdate },
	{ NAMEKEY_INVALID, "SkirmishGameOptionsMenuUpdate", SkirmishGameOptionsMenuUpdate },
	{ NAMEKEY_INVALID, "SkirmishMapSelectMenuUpdate",   SkirmishMapSelectMenuUpdate },
	{ NAMEKEY_INVALID, "ChallengeMenuUpdate",			ChallengeMenuUpdate },
	{ NAMEKEY_INVALID, "WOLLadderScreenUpdate",					WOLLadderScreenUpdate },
	{ NAMEKEY_INVALID, "WOLLoginMenuUpdate",						WOLLoginMenuUpdate },
	{ NAMEKEY_INVALID, "WOLLocaleSelectUpdate",					WOLLocaleSelectUpdate },
	{ NAMEKEY_INVALID, "WOLLobbyMenuUpdate",						WOLLobbyMenuUpdate },
	{ NAMEKEY_INVALID, "WOLGameSetupMenuUpdate",				WOLGameSetupMenuUpdate },
	{ NAMEKEY_INVALID, "PopupHostGameUpdate",						PopupHostGameUpdate },
	{ NAMEKEY_INVALID, "WOLMapSelectMenuUpdate",				WOLMapSelectMenuUpdate },
	{ NAMEKEY_INVALID, "WOLBuddyOverlayUpdate",					WOLBuddyOverlayUpdate },
	{ NAMEKEY_INVALID, "GameSpyPlayerInfoOverlayUpdate",GameSpyPlayerInfoOverlayUpdate },
	{ NAMEKEY_INVALID, "WOLMessageWindowUpdate",				WOLMessageWindowUpdate },
	{ NAMEKEY_INVALID, "WOLQuickMatchMenuUpdate",				WOLQuickMatchMenuUpdate },
	{ NAMEKEY_INVALID, "WOLWelcomeMenuUpdate",					WOLWelcomeMenuUpdate },
	{ NAMEKEY_INVALID, "WOLStatusMenuUpdate",						WOLStatusMenuUpdate },
	{ NAMEKEY_INVALID, "WOLQMScoreScreenUpdate",				WOLQMScoreScreenUpdate },
	{ NAMEKEY_INVALID, "WOLCustomScoreScreenUpdate",		WOLCustomScoreScreenUpdate },
	{ NAMEKEY_INVALID, "NetworkDirectConnectUpdate",		NetworkDirectConnectUpdate },
	{ NAMEKEY_INVALID, "ScoreScreenUpdate",							ScoreScreenUpdate },
	{ NAMEKEY_INVALID, "DownloadMenuUpdate",						DownloadMenuUpdate },
	{ NAMEKEY_INVALID, "PopupReplayUpdate",							PopupReplayUpdate },
	{ NAMEKEY_INVALID, NULL,														NULL }  // keep this last

};

// window layout shutdown table -------------------------------------------------------------------
static FunctionLexicon::TableEntry winLayoutShutdownTable[] = 
{

	{ NAMEKEY_INVALID, "MainMenuShutdown",							MainMenuShutdown },
	{ NAMEKEY_INVALID, "OptionsMenuShutdown",						OptionsMenuShutdown },
	{ NAMEKEY_INVALID, "SaveLoadMenuShutdown",          SaveLoadMenuShutdown },
	{ NAMEKEY_INVALID, "PopupCommunicatorShutdown",     PopupCommunicatorShutdown },      
	{ NAMEKEY_INVALID, "KeyboardOptionsMenuShutdown",   KeyboardOptionsMenuShutdown },
	{ NAMEKEY_INVALID, "SinglePlayerMenuShutdown",			SinglePlayerMenuShutdown },
	{ NAMEKEY_INVALID, "MapSelectMenuShutdown",					MapSelectMenuShutdown },
	{ NAMEKEY_INVALID, "LanLobbyMenuShutdown",					LanLobbyMenuShutdown },
	{ NAMEKEY_INVALID, "ReplayMenuShutdown",						ReplayMenuShutdown },
	{ NAMEKEY_INVALID, "CreditsMenuShutdown",						CreditsMenuShutdown },
	{ NAMEKEY_INVALID, "LanGameOptionsMenuShutdown",		LanGameOptionsMenuShutdown },
	{ NAMEKEY_INVALID, "LanMapSelectMenuShutdown",			LanMapSelectMenuShutdown },
	{ NAMEKEY_INVALID, "SkirmishGameOptionsMenuShutdown",SkirmishGameOptionsMenuShutdown },
	{ NAMEKEY_INVALID, "SkirmishMapSelectMenuShutdown", SkirmishMapSelectMenuShutdown },
	{ NAMEKEY_INVALID, "ChallengeMenuShutdown",				ChallengeMenuShutdown },
	{ NAMEKEY_INVALID, "WOLLadderScreenShutdown",				WOLLadderScreenShutdown },
	{ NAMEKEY_INVALID, "WOLLoginMenuShutdown",					WOLLoginMenuShutdown },
	{ NAMEKEY_INVALID, "WOLLocaleSelectShutdown",				WOLLocaleSelectShutdown },
	{ NAMEKEY_INVALID, "WOLLobbyMenuShutdown",					WOLLobbyMenuShutdown },
	{ NAMEKEY_INVALID, "WOLGameSetupMenuShutdown",			WOLGameSetupMenuShutdown },
	{ NAMEKEY_INVALID, "WOLMapSelectMenuShutdown",			WOLMapSelectMenuShutdown },
	{ NAMEKEY_INVALID, "WOLBuddyOverlayShutdown",				WOLBuddyOverlayShutdown },
	{ NAMEKEY_INVALID, "GameSpyPlayerInfoOverlayShutdown",GameSpyPlayerInfoOverlayShutdown },
	{ NAMEKEY_INVALID, "WOLMessageWindowShutdown",			WOLMessageWindowShutdown },
	{ NAMEKEY_INVALID, "WOLQuickMatchMenuShutdown",			WOLQuickMatchMenuShutdown },
	{ NAMEKEY_INVALID, "WOLWelcomeMenuShutdown",				WOLWelcomeMenuShutdown },
	{ NAMEKEY_INVALID, "WOLStatusMenuShutdown",					WOLStatusMenuShutdown },
	{ NAMEKEY_INVALID, "WOLQMScoreScreenShutdown",			WOLQMScoreScreenShutdown },
	{ NAMEKEY_INVALID, "WOLCustomScoreScreenShutdown",	WOLCustomScoreScreenShutdown },
	{ NAMEKEY_INVALID, "NetworkDirectConnectShutdown",	NetworkDirectConnectShutdown },
	{ NAMEKEY_INVALID, "ScoreScreenShutdown",						ScoreScreenShutdown },
	{ NAMEKEY_INVALID, "DownloadMenuShutdown",          DownloadMenuShutdown },
	{ NAMEKEY_INVALID, "PopupReplayShutdown",	          PopupReplayShutdown },
	{ NAMEKEY_INVALID, NULL,														NULL }  // keep this last

};

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC DATA 
///////////////////////////////////////////////////////////////////////////////////////////////////
FunctionLexicon *TheFunctionLexicon = NULL;  ///< the function dictionary

// This TU-local StringBase declaration uses the existing WWLib ABI symbols;
// the facade preserves retail's one-pointer temporary and inline data view.
template <typename T>
class StringBase
{
	friend class BFMEFunctionLexiconString;

private:
	StringBase( const T *text );
	~StringBase() { releaseBuffer(); }
private:
	void releaseBuffer();

	const T *str() const
	{
		static const T nullCharacter = (T)0;
		return m_data ? (const T *)m_data + 8 : &nullCharacter;
	}

private:
	void *m_data;
};

class BFMEFunctionLexiconString : public StringBase<char>
{
public:
	BFMEFunctionLexiconString( const char *text )
		: StringBase<char>( text ) { }
	~BFMEFunctionLexiconString() { }

	operator const char *() const
	{
		return str();
	}
};

//-------------------------------------------------------------------------------------------------
/** Since we have a convenient table to organize our callbacks anyway,
	* we'll just use this same storage space to load in any run time
	* components we might want to add to the table, such as generating
	* a key based off the name supplied in the table for faster access */
//-------------------------------------------------------------------------------------------------
// Open-BFME5: convert FunctionLexicon::loadTable with the retail StringBase ABI.
void FunctionLexicon::loadTable( TableEntry *table, 
																 TableIndex tableIndex )
{

	// sanity
	if( table == NULL )
		return;

	// loop through all entries
	TableEntry *entry = table;
	if( entry->name )
	{
		do
		{
			// assign key from name key based on name provided in table
			{
				BFMEFunctionLexiconString name( entry->name );
				entry->key = TheNameKeyGenerator->nameToKey( name );
			}

			// next table entry please
			entry++;
		} while( entry->name );
	}

	// assign table to the index specified
	m_tables[ tableIndex ] = table;

}  // end loadTable

//-------------------------------------------------------------------------------------------------
/** Search the provided table for a function matching the key */
//-------------------------------------------------------------------------------------------------
void *FunctionLexicon::keyToFunc( NameKeyType key, TableEntry *table )
{

	// sanity
	if( key == NAMEKEY_INVALID )
		return NULL;

	// search table for key
	TableEntry *entry = table;
	while( entry && entry->key != NAMEKEY_INVALID )
	{

		if( entry->key == key )
			return entry->func;
		entry++;

	}  // end if

	return NULL;  // not found

}  // end keyToFunc

//-------------------------------------------------------------------------------------------------
/** Search tables for the function given this key, if the index parameter
	* is TABLE_ANY, then ALL tables will be searched.  Otherwise index refers
	* to only a single table index to be searched */
//-------------------------------------------------------------------------------------------------
void *FunctionLexicon::findFunction( NameKeyType key, TableIndex index )
{
	void *func = NULL;

	// sanity
	if( key == NAMEKEY_INVALID )
		return NULL;

	// search ALL tables for function if the index paramater allows if
	if( index == TABLE_ANY )
	{

		Int i;
		for( i = 0; i < 12; i++ )
		{

			func = keyToFunc( key, m_tables[ i ] );
			if( func )
				break;  // exit for i

		}  // end for i

	}  // end if
	else
	{

		// do NOT search all tables, just the one specified by the parameter
		func = keyToFunc( key, m_tables[ index ] );

	}  // end else

	// return function, if found
	return func;

}  // end findFunction

#ifdef NOT_IN_USE
//-------------------------------------------------------------------------------------------------
/** Search for the function in the specified table */
//-------------------------------------------------------------------------------------------------
// ?funcToName@FunctionLexicon@@ present-unmatched
const char *FunctionLexicon::funcToName( void *func, TableEntry *table )
{

	// sanity
	if( func == NULL )
		return NULL;

	// search the table
	TableEntry *entry = table;
	while( entry && entry->key != NAMEKEY_INVALID )
	{

		// is this it
		if( entry->func == func )
			return entry->name;

		// not it, check next
		entry++;

	}  // end while

	return NULL;  // not found

}  // end funcToName
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS 
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FunctionLexicon::FunctionLexicon( void )
{
	Int i;

	// empty the tables
	for( i = 0; i < MAX_FUNCTION_TABLES; i++ )
		m_tables[ i ] = NULL;

}  // end FunctionLexicon

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ??1FunctionLexicon@@UAE@XZ present-unmatched
FunctionLexicon::~FunctionLexicon( void )
{

}  // end ~FunctionLexicon

//-------------------------------------------------------------------------------------------------
/** Initialize our dictionary of funtion pointers and symbols */
//-------------------------------------------------------------------------------------------------
void FunctionLexicon::init( void )
{

	// if you change this method, check the reset() and make sure it's OK

	// initialize the name key identifiers for the lookup table
	loadTable( gameWinDrawTable,						TABLE_GAME_WIN_DRAW );
	loadTable( gameWinSystemTable,					TABLE_GAME_WIN_SYSTEM );
	loadTable( gameWinInputTable,						TABLE_GAME_WIN_INPUT );
	loadTable( gameWinTooltipTable,					TABLE_GAME_WIN_TOOLTIP );

	// BFME keeps the layout callback tables in the retail data image at these
	// addresses.  The first four tables above are the ordinary source tables;
	// these five slots include the two BFME-only layout tables and the device
	// layout table that the retail init routine registers between them.
	loadTable( g_Va012A9308, (TableIndex)6 );
	loadTable( g_Va012A9960, (TableIndex)7 );
	loadTable( g_Va012A9B10, (TableIndex)9 );
	loadTable( g_Va012A9C40, (TableIndex)10 );
	loadTable( g_Va012A93D4, (TableIndex)11 );

	validate();

}  // end init

//-------------------------------------------------------------------------------------------------
/** reset */
//-------------------------------------------------------------------------------------------------
void FunctionLexicon::reset( void )
{

	//
	// make sure the ordering of what happens here with respect to derived classes resets is
	// all OK since we're cheating and using the init() method
	//

	// nothing dynamically loaded, just reinit the tables
	init();

}  // end reset

//-------------------------------------------------------------------------------------------------
/** Update */ 
//-------------------------------------------------------------------------------------------------
// ?update@FunctionLexicon@@UAEXXZ present-unmatched
void FunctionLexicon::update( void )
{

}  // end update

/*
// !NOTE! We can not have this function, see the header for
// more information as to why
//
//-------------------------------------------------------------------------------------------------
// translate a function pointer to its symbolic name
//-------------------------------------------------------------------------------------------------
// ?functionToName@FunctionLexicon@@ present-unmatched
char *FunctionLexicon::functionToName( void *func )
{
	
	// sanity
	if( func == NULL )
		return NULL;

	// search ALL the tables
	Int i;
	char *name = NULL;
	for( i = 0; i < MAX_FUNCTION_TABLES; i++ )
	{

		name = funcToName( func, m_tables[ i ] );
		if( name )
			return name;

	}  // end for i

	return NULL;  // not found

}  // end functionToName
*/

//-------------------------------------------------------------------------------------------------
/** Scan the tables and make sure that each function address is unique.
	* We want to do this to prevent accidental entries of two identical
	* functions and because the compiler will optimize identical functions
	* to the same address (typically in empty functions with no body and the
	* same parameters) which we MUST keep separate for when we add code to
	* them */
//-------------------------------------------------------------------------------------------------
Bool FunctionLexicon::validate( void )
{
	Bool valid = TRUE;
	Int i, j;
	TableEntry *sourceEntry, *lookAtEntry;

	// scan all talbes
	for( i = 0; i < MAX_FUNCTION_TABLES; i++ )
	{

		// scan through this table
		sourceEntry = m_tables[ i ];
		while( sourceEntry && sourceEntry->key != NAMEKEY_INVALID )
		{
		
			//
			// scan all tables looking for the function in sourceEntry, do not bother
			// of source entry is NULL (a valid entry in the table, but not a function)
			//
			if( sourceEntry->func )
			{

				// scan all tables
				for( j = 0; j < MAX_FUNCTION_TABLES; j++ )
				{

					// scan all entries in this table
					lookAtEntry = m_tables[ j ];
					while( lookAtEntry && lookAtEntry->key != NAMEKEY_INVALID )
					{

						//
						// check for match, do not match the entry source with itself
						//
						if( sourceEntry != lookAtEntry )
							if( sourceEntry->func == lookAtEntry->func )
							{

								DEBUG_LOG(( "WARNING! Function lexicon entries match same address! '%s' and '%s'\n", 
														sourceEntry->name, lookAtEntry->name ));
								valid = FALSE;

							}  // end if

						// next entry in this target table
						lookAtEntry++;

					}  // end while

				}  // end for j

			}  // end if

			// next source entry
			sourceEntry++;

		}  // end while	

	}  // end for i

	// return the valid state of our tables
	return valid;

}  // end validate

//============================================================================
// FunctionLexicon::gameWinDrawFunc
//============================================================================

GameWinDrawFunc FunctionLexicon::gameWinDrawFunc( NameKeyType key, TableIndex index )
{ 
	if ( index == TABLE_ANY )
	{
		// first search the device depended table then the device independent table
		GameWinDrawFunc func;

		func = (GameWinDrawFunc)findFunction( key, TABLE_GAME_WIN_DEVICEDRAW ); 
		if ( func == NULL )
		{
			func = (GameWinDrawFunc)findFunction( key, TABLE_GAME_WIN_DRAW ); 
		}
		return func;
	}
	// search the specified table
	return (GameWinDrawFunc)findFunction( key, index ); 
}

WindowLayoutInitFunc FunctionLexicon::winLayoutInitFunc( NameKeyType key, TableIndex index )
{
	if ( index == TABLE_ANY )
	{
		// first search the device depended table then the device independent table
		WindowLayoutInitFunc func;

		// BFME places the device-init and init tables at slots 8 and 7.
		func = (WindowLayoutInitFunc)findFunction( key, (TableIndex)8 );
		if ( func == NULL )
		{
			func = (WindowLayoutInitFunc)findFunction( key, (TableIndex)7 );
		}
		return func;
	}
	// search the specified table
	return (WindowLayoutInitFunc)findFunction( key, index );
}

// retail 0x012A9308, read from the retail image.
extern "C" void __identifier("?createAptScreenDisconnectScreen@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenLanLobby@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenLoadScreen@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenMainMenu@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenOnlineShell@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenOptions@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenSaveLoad@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenSkirmish@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenQuickMatchMenu@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenQuitMenu@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenObjectives@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenScoreScreen@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenCampaignReview@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenInGameChat@@YGPAXPAX@Z")();
extern "C" void __identifier("?createAptScreenSpellStore@@YGPAXPAX@Z")();
extern FunctionLexicon::TableEntry g_Va012A9308[17];
extern "C" void * __identifier("?g_Va012A9308@@3PAUTableEntry@FunctionLexicon@@A")[51] =
{
	(void *)0x0, (void *)"DisconnectScreen.apt", (void *)&__identifier("?createAptScreenDisconnectScreen@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"LanLobby.apt", (void *)&__identifier("?createAptScreenLanLobby@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"LoadScreen.apt", (void *)&__identifier("?createAptScreenLoadScreen@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"MainMenu.apt", (void *)&__identifier("?createAptScreenMainMenu@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"OnlineShell.apt", (void *)&__identifier("?createAptScreenOnlineShell@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"Options.apt", (void *)&__identifier("?createAptScreenOptions@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"SaveLoad.apt", (void *)&__identifier("?createAptScreenSaveLoad@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"Skirmish.apt", (void *)&__identifier("?createAptScreenSkirmish@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"QuickMatchMenu", (void *)&__identifier("?createAptScreenQuickMatchMenu@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"QuitMenu.apt", (void *)&__identifier("?createAptScreenQuitMenu@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"Objectives.apt", (void *)&__identifier("?createAptScreenObjectives@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"PlayerStatus.apt", (void *)&__identifier("?createAptScreenObjectives@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"ScoreScreen.apt", (void *)&__identifier("?createAptScreenScoreScreen@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"CampaignReview.apt", (void *)&__identifier("?createAptScreenCampaignReview@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"InGameChat.apt", (void *)&__identifier("?createAptScreenInGameChat@@YGPAXPAX@Z"),
	(void *)0x0, (void *)"SpellStore.apt", (void *)&__identifier("?createAptScreenSpellStore@@YGPAXPAX@Z"),
	(void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x012A93D4, read from the retail image.
extern "C" void __identifier("?createAptScreenWOLQuickMatchMenu@@YGPAXPAX@Z")();
extern FunctionLexicon::TableEntry g_Va012A93D4[2];
extern "C" void * __identifier("?g_Va012A93D4@@3PAUTableEntry@FunctionLexicon@@A")[6] =
{
	(void *)0x0, (void *)"WOLQuickMatchMenu", (void *)&__identifier("?createAptScreenWOLQuickMatchMenu@@YGPAXPAX@Z"),
	(void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x012A9960, read from the retail image.
extern "C" void __identifier("?SaveLoadMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?SaveLoadMenuFullScreenInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?PopupCommunicatorInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?KeyboardOptionsMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?SinglePlayerMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?MapSelectMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?LanLobbyMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?ReplayMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?CreditsMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?LanGameOptionsMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?LanMapSelectMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLLoginMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLLocaleSelectInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLLobbyMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLGameSetupMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?Rva00503FA0InitializeMapSelectMenu@@YAXXZ")();
extern "C" void __identifier("?WOLBuddyOverlayInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLBuddyOverlayRCMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?RCGameDetailsMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?GameSpyPlayerInfoOverlayInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLMessageWindowInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLWelcomeMenuInit@Rva0050C160Twin@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLStatusMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLQMScoreScreenInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLCustomScoreScreenInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?NetworkDirectConnectInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?PopupHostGameInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?PopupJoinGameInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?PopupLadderSelectInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?InGamePopupMessageInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?GameInfoWindowInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?init@Rva004E8DC0ScoreScreen@@SAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?DownloadMenuInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?DifficultySelectInit@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?PopupReplayInit@@YAXPAVWindowLayout@@PAX@Z")();
extern FunctionLexicon::TableEntry g_Va012A9960[36];
extern "C" void * __identifier("?g_Va012A9960@@3PAUTableEntry@FunctionLexicon@@A")[108] =
{
	(void *)0x0, (void *)"SaveLoadMenuInit", (void *)&__identifier("?SaveLoadMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"SaveLoadMenuFullScreenInit", (void *)&__identifier("?SaveLoadMenuFullScreenInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"PopupCommunicatorInit", (void *)&__identifier("?PopupCommunicatorInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"KeyboardOptionsMenuInit", (void *)&__identifier("?KeyboardOptionsMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"SinglePlayerMenuInit", (void *)&__identifier("?SinglePlayerMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"MapSelectMenuInit", (void *)&__identifier("?MapSelectMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"LanLobbyMenuInit", (void *)&__identifier("?LanLobbyMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"ReplayMenuInit", (void *)&__identifier("?ReplayMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"CreditsMenuInit", (void *)&__identifier("?CreditsMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"LanGameOptionsMenuInit", (void *)&__identifier("?LanGameOptionsMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"LanMapSelectMenuInit", (void *)&__identifier("?LanMapSelectMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLLoginMenuInit", (void *)&__identifier("?WOLLoginMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLLocaleSelectInit", (void *)&__identifier("?WOLLocaleSelectInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLLobbyMenuInit", (void *)&__identifier("?WOLLobbyMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLGameSetupMenuInit", (void *)&__identifier("?WOLGameSetupMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLMapSelectMenuInit", (void *)&__identifier("?Rva00503FA0InitializeMapSelectMenu@@YAXXZ"),
	(void *)0x0, (void *)"WOLBuddyOverlayInit", (void *)&__identifier("?WOLBuddyOverlayInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLBuddyOverlayRCMenuInit", (void *)&__identifier("?WOLBuddyOverlayRCMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"RCGameDetailsMenuInit", (void *)&__identifier("?RCGameDetailsMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"GameSpyPlayerInfoOverlayInit", (void *)&__identifier("?GameSpyPlayerInfoOverlayInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLMessageWindowInit", (void *)&__identifier("?WOLMessageWindowInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLWelcomeMenuInit", (void *)&__identifier("?WOLWelcomeMenuInit@Rva0050C160Twin@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLStatusMenuInit", (void *)&__identifier("?WOLStatusMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLQMScoreScreenInit", (void *)&__identifier("?WOLQMScoreScreenInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLCustomScoreScreenInit", (void *)&__identifier("?WOLCustomScoreScreenInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"NetworkDirectConnectInit", (void *)&__identifier("?NetworkDirectConnectInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"PopupHostGameInit", (void *)&__identifier("?PopupHostGameInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"PopupJoinGameInit", (void *)&__identifier("?PopupJoinGameInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"PopupLadderSelectInit", (void *)&__identifier("?PopupLadderSelectInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"InGamePopupMessageInit", (void *)&__identifier("?InGamePopupMessageInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"GameInfoWindowInit", (void *)&__identifier("?GameInfoWindowInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"ScoreScreenInit", (void *)&__identifier("?init@Rva004E8DC0ScoreScreen@@SAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"DownloadMenuInit", (void *)&__identifier("?DownloadMenuInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"DifficultySelectInit", (void *)&__identifier("?DifficultySelectInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"PopupReplayInit", (void *)&__identifier("?PopupReplayInit@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x012A9B10, read from the retail image.
extern "C" void __identifier("?SinglePlayerMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?MapSelectMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?LanLobbyMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?ReplayMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?SaveLoadMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?CreditsMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?LanGameOptionsMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?LanMapSelectMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLLoginMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLLocaleSelectUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLLobbyMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLGameSetupMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLMapSelectMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLBuddyOverlayUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?GameSpyPlayerInfoOverlayUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLMessageWindowUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLWelcomeMenuUpdate@Rva0050CA80Twin@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLStatusMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLQMScoreScreenUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLCustomScoreScreenUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?NetworkDirectConnectUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?ScoreScreenUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?DownloadMenuUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?PopupReplayUpdate@@YAXPAVWindowLayout@@PAX@Z")();
extern FunctionLexicon::TableEntry g_Va012A9B10[25];
extern "C" void * __identifier("?g_Va012A9B10@@3PAUTableEntry@FunctionLexicon@@A")[75] =
{
	(void *)0x0, (void *)"SinglePlayerMenuUpdate", (void *)&__identifier("?SinglePlayerMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"MapSelectMenuUpdate", (void *)&__identifier("?MapSelectMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"LanLobbyMenuUpdate", (void *)&__identifier("?LanLobbyMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"ReplayMenuUpdate", (void *)&__identifier("?ReplayMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"SaveLoadMenuUpdate", (void *)&__identifier("?SaveLoadMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"CreditsMenuUpdate", (void *)&__identifier("?CreditsMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"LanGameOptionsMenuUpdate", (void *)&__identifier("?LanGameOptionsMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"LanMapSelectMenuUpdate", (void *)&__identifier("?LanMapSelectMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLLoginMenuUpdate", (void *)&__identifier("?WOLLoginMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLLocaleSelectUpdate", (void *)&__identifier("?WOLLocaleSelectUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLLobbyMenuUpdate", (void *)&__identifier("?WOLLobbyMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLGameSetupMenuUpdate", (void *)&__identifier("?WOLGameSetupMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLMapSelectMenuUpdate", (void *)&__identifier("?WOLMapSelectMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLBuddyOverlayUpdate", (void *)&__identifier("?WOLBuddyOverlayUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"GameSpyPlayerInfoOverlayUpdate", (void *)&__identifier("?GameSpyPlayerInfoOverlayUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLMessageWindowUpdate", (void *)&__identifier("?WOLMessageWindowUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLWelcomeMenuUpdate", (void *)&__identifier("?WOLWelcomeMenuUpdate@Rva0050CA80Twin@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLStatusMenuUpdate", (void *)&__identifier("?WOLStatusMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLQMScoreScreenUpdate", (void *)&__identifier("?WOLQMScoreScreenUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLCustomScoreScreenUpdate", (void *)&__identifier("?WOLCustomScoreScreenUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"NetworkDirectConnectUpdate", (void *)&__identifier("?NetworkDirectConnectUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"ScoreScreenUpdate", (void *)&__identifier("?ScoreScreenUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"DownloadMenuUpdate", (void *)&__identifier("?DownloadMenuUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"PopupReplayUpdate", (void *)&__identifier("?PopupReplayUpdate@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x012A9C40, read from the retail image.
extern "C" void __identifier("?SaveLoadMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?PopupCommunicatorShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?KeyboardOptionsMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?SinglePlayerMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?MapSelectMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?LanLobbyMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?ReplayMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?CreditsMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?LanGameOptionsMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?LanMapSelectMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLLoginMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLLocaleSelectShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLLobbyMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLGameSetupMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLMapSelectMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLBuddyOverlayShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?GameSpyPlayerInfoOverlayShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLMessageWindowShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLWelcomeMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLStatusMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLQMScoreScreenShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?WOLCustomScoreScreenShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?NetworkDirectConnectShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?ScoreScreenShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?DownloadMenuShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern "C" void __identifier("?PopupReplayShutdown@@YAXPAVWindowLayout@@PAX@Z")();
extern FunctionLexicon::TableEntry g_Va012A9C40[27];
extern "C" void * __identifier("?g_Va012A9C40@@3PAUTableEntry@FunctionLexicon@@A")[81] =
{
	(void *)0x0, (void *)"SaveLoadMenuShutdown", (void *)&__identifier("?SaveLoadMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"PopupCommunicatorShutdown", (void *)&__identifier("?PopupCommunicatorShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"KeyboardOptionsMenuShutdown", (void *)&__identifier("?KeyboardOptionsMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"SinglePlayerMenuShutdown", (void *)&__identifier("?SinglePlayerMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"MapSelectMenuShutdown", (void *)&__identifier("?MapSelectMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"LanLobbyMenuShutdown", (void *)&__identifier("?LanLobbyMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"ReplayMenuShutdown", (void *)&__identifier("?ReplayMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"CreditsMenuShutdown", (void *)&__identifier("?CreditsMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"LanGameOptionsMenuShutdown", (void *)&__identifier("?LanGameOptionsMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"LanMapSelectMenuShutdown", (void *)&__identifier("?LanMapSelectMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLLoginMenuShutdown", (void *)&__identifier("?WOLLoginMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLLocaleSelectShutdown", (void *)&__identifier("?WOLLocaleSelectShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLLobbyMenuShutdown", (void *)&__identifier("?WOLLobbyMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLGameSetupMenuShutdown", (void *)&__identifier("?WOLGameSetupMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLMapSelectMenuShutdown", (void *)&__identifier("?WOLMapSelectMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLBuddyOverlayShutdown", (void *)&__identifier("?WOLBuddyOverlayShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"GameSpyPlayerInfoOverlayShutdown", (void *)&__identifier("?GameSpyPlayerInfoOverlayShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLMessageWindowShutdown", (void *)&__identifier("?WOLMessageWindowShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLWelcomeMenuShutdown", (void *)&__identifier("?WOLWelcomeMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLStatusMenuShutdown", (void *)&__identifier("?WOLStatusMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLQMScoreScreenShutdown", (void *)&__identifier("?WOLQMScoreScreenShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"WOLCustomScoreScreenShutdown", (void *)&__identifier("?WOLCustomScoreScreenShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"NetworkDirectConnectShutdown", (void *)&__identifier("?NetworkDirectConnectShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"ScoreScreenShutdown", (void *)&__identifier("?ScoreScreenShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"DownloadMenuShutdown", (void *)&__identifier("?DownloadMenuShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)"PopupReplayShutdown", (void *)&__identifier("?PopupReplayShutdown@@YAXPAVWindowLayout@@PAX@Z"),
	(void *)0x0, (void *)0x0, (void *)0x0,
};
