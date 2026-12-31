// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/vendor/stlport /Iinputs/reference/shims/stringbaseunicode /Iinputs/reference/shims/stringbaseascii /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Igame/Libraries/Source/WWVegas/WWLib /D_STLP_NO_EXCEPTIONS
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

// FILE: PopupLadderSelect.cpp ////////////////////////////////////////////////
//-----------------------------------------------------------------------------
//                                                                          
//                       Electronic Arts Pacific.                          
//                                                                          
//                       Confidential Information                           
//                Copyright (C) 2002 - All Rights Reserved                  
//                                                                          
//-----------------------------------------------------------------------------
//
//	created:	August 2002
//
//	Filename: 	PopupLadderSelect.cpp
//
//	author:		Matthew D. Campbell
//	
//	purpose:	Contains the Callbacks for the Ladder Select Popup
//
//-----------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
// SYSTEM INCLUDES ////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// USER INCLUDES //////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------
// The Zero Hour inline body is not retail's 0x004D7AC0; keep it off that name.
// Declare that name only; the inline body gets a local one.
#define getLadderIP(x) getLadderIP( void ) const; inline AsciiString getLadderIP_PopupView(x)
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/GlobalData.h"
#include "Common/Encrypt.h"
#include "Common/NameKeyGenerator.h"
#include "GameClient/WindowLayout.h"
#include "GameClient/Gadget.h"
#include "GameClient/GameText.h"
#include "GameClient/KeyDefs.h"
#include "GameClient/MapUtil.h"
#include "GameClient/GadgetListBox.h"
#include "GameClient/GadgetStaticText.h"
#include "GameClient/GadgetTextEntry.h"
#include "GameNetwork/GameSpy/LadderDefs.h"
#include "GameNetwork/GameSpy/PeerDefs.h"
//#include "GameNetwork/GameSpy/PeerThread.h"
#include "GameNetwork/GameSpyOverlay.h"
#undef getLadderIP

// Retail inlines ~AsciiString at every scope exit and calls
// StringBase<char>::releaseBuffer (0x00887940) directly, never the
// 0x0005EE90 jmp body the out-of-line declaration would bind to.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

// Retail inlines ~UnicodeString at every scope exit and calls
// StringBase<unsigned short>::releaseBuffer (0x008881D0) directly, never
// the 0x0005EEA0 jmp body the out-of-line declaration would bind to.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

//-----------------------------------------------------------------------------
// DEFINES ////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------

static NameKeyType parentID = NAMEKEY_INVALID;
static NameKeyType listboxLadderSelectID = NAMEKEY_INVALID;
static NameKeyType listboxLadderDetailsID = NAMEKEY_INVALID;
static NameKeyType staticTextLadderNameID = NAMEKEY_INVALID;
static NameKeyType buttonOkID = NAMEKEY_INVALID;
static NameKeyType buttonCancelID = NAMEKEY_INVALID;

static GameWindow *parent = NULL;
static GameWindow *listboxLadderSelect = NULL;
static GameWindow *listboxLadderDetails = NULL;
static GameWindow *staticTextLadderName = NULL;
static GameWindow *buttonOk = NULL;
static GameWindow *buttonCancel = NULL;

// password entry popup
static NameKeyType passwordParentID = NAMEKEY_INVALID;
static NameKeyType buttonPasswordOkID = NAMEKEY_INVALID;
static NameKeyType buttonPasswordCancelID = NAMEKEY_INVALID;
static NameKeyType textEntryPasswordID = NAMEKEY_INVALID;
static GameWindow *passwordParent = NULL;
static GameWindow *textEntryPassword = NULL;

// incorrect password popup
static NameKeyType badPasswordParentID = NAMEKEY_INVALID;
static NameKeyType buttonBadPasswordOkID = NAMEKEY_INVALID;
static GameWindow *badPasswordParent = NULL;

static void updateLadderDetails( Int ladderID, GameWindow *staticTextLadderName, GameWindow *listboxLadderDetails );

void PopulateQMLadderComboBox( void );
void PopulateCustomLadderComboBox( void );

void PopulateQMLadderListBox( GameWindow *win );
void PopulateCustomLadderListBox( GameWindow *win );

void HandleQMLadderSelection(Int ladderID);
void HandleCustomLadderSelection(Int ladderID);

void CustomMatchHideHostPopup(Bool hide);

static void populateLadderComboBox( void )
{
	// only one of these will do any work...
	PopulateQMLadderComboBox();
	PopulateCustomLadderComboBox();
}

static void populateLadderListBox( void )
{
	// only one of these will do any work...
	PopulateQMLadderListBox(listboxLadderSelect);
	PopulateCustomLadderListBox(listboxLadderSelect);

	Int selIndex, selID;
	GadgetListBoxGetSelected(listboxLadderSelect, &selIndex);
	if (selIndex < 0)
		return;
	selID = (Int)GadgetListBoxGetItemData(listboxLadderSelect, selIndex);
	if (!selID)
		return;
	updateLadderDetails(selID, staticTextLadderName, listboxLadderDetails);
}

static void handleLadderSelection( Int ladderID )
{
	// only one of these will do any work...
	HandleQMLadderSelection(ladderID);
	HandleCustomLadderSelection(ladderID);
}


enum PasswordMode
{
	PASS_NONE,
	PASS_ENTRY,
	PASS_ERROR
};

static PasswordMode s_currentMode = PASS_NONE;
static void setPasswordMode(PasswordMode mode)
{
	s_currentMode = mode;
	switch(mode)
	{
		case PASS_NONE:
			if (passwordParent)
				passwordParent->winHide(TRUE);
			if (badPasswordParent)
				badPasswordParent->winHide(TRUE);
			if (buttonOk)
				buttonOk->winEnable(TRUE);
			if (buttonCancel)
				buttonCancel->winEnable(TRUE);
			if (textEntryPassword)
				textEntryPassword->winEnable(FALSE);
			if (listboxLadderSelect)
				listboxLadderSelect->winEnable(TRUE);
			TheWindowManager->winSetFocus(listboxLadderSelect);
			break;
		case PASS_ENTRY:
			if (passwordParent)
				passwordParent->winHide(FALSE);
			if (badPasswordParent)
				badPasswordParent->winHide(TRUE);
			if (buttonOk)
				buttonOk->winEnable(FALSE);
			if (buttonCancel)
				buttonCancel->winEnable(FALSE);
			if (textEntryPassword)
			{
				textEntryPassword->winEnable(TRUE);
				GadgetTextEntrySetText(textEntryPassword, UnicodeString::TheEmptyString);
			}
			if (listboxLadderSelect)
				listboxLadderSelect->winEnable(FALSE);
			TheWindowManager->winSetFocus(textEntryPassword);
			break;
		case PASS_ERROR:
			if (passwordParent)
				passwordParent->winHide(TRUE);
			if (badPasswordParent)
				badPasswordParent->winHide(FALSE);
			if (buttonOk)
				buttonOk->winEnable(FALSE);
			if (buttonCancel)
				buttonCancel->winEnable(FALSE);
			if (textEntryPassword)
				textEntryPassword->winEnable(FALSE);
			if (listboxLadderSelect)
				listboxLadderSelect->winEnable(FALSE);
			TheWindowManager->winSetFocus(parent);
			break;
	}
}

//-----------------------------------------------------------------------------
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
/** Initialize the menu */
//-------------------------------------------------------------------------------------------------
void PopupLadderSelectInit( WindowLayout *layout, void *userData )
{
	parentID = NAMEKEY("PopupLadderSelect.wnd:Parent");
	parent = TheWindowManager->winGetWindowFromId(NULL, parentID);

	listboxLadderSelectID = NAMEKEY("PopupLadderSelect.wnd:ListBoxLadderSelect");
	listboxLadderSelect = TheWindowManager->winGetWindowFromId(parent, listboxLadderSelectID);

	listboxLadderDetailsID = NAMEKEY("PopupLadderSelect.wnd:ListBoxLadderDetails");
	listboxLadderDetails = TheWindowManager->winGetWindowFromId(parent, listboxLadderDetailsID);

	staticTextLadderNameID = NAMEKEY("PopupLadderSelect.wnd:StaticTextLadderName");
	staticTextLadderName = TheWindowManager->winGetWindowFromId(parent, staticTextLadderNameID);

	buttonOkID = NAMEKEY("PopupLadderSelect.wnd:ButtonOk");
	buttonCancelID = NAMEKEY("PopupLadderSelect.wnd:ButtonCancel");

	buttonOk = TheWindowManager->winGetWindowFromId(parent, buttonOkID);
	buttonCancel = TheWindowManager->winGetWindowFromId(parent, buttonCancelID);

	TheWindowManager->winSetFocus( parent );
	TheWindowManager->winSetModal( parent );

	// password entry popup
	passwordParentID = NAMEKEY("PopupLadderSelect.wnd:PasswordParent");
	passwordParent = TheWindowManager->winGetWindowFromId(parent, passwordParentID);
	buttonPasswordOkID = NAMEKEY("PopupLadderSelect.wnd:ButtonPasswordOk");
	buttonPasswordCancelID = NAMEKEY("PopupLadderSelect.wnd:ButtonPasswordCancel");
	textEntryPasswordID = NAMEKEY("PopupLadderSelect.wnd:PasswordEntry");
	textEntryPassword = TheWindowManager->winGetWindowFromId(parent, textEntryPasswordID);

	// bad password popup
	badPasswordParentID = NAMEKEY("PopupLadderSelect.wnd:BadPasswordParent");
	badPasswordParent = TheWindowManager->winGetWindowFromId(parent, badPasswordParentID);
	buttonBadPasswordOkID = NAMEKEY("PopupLadderSelect.wnd:ButtonBadPasswordOk");

	setPasswordMode(PASS_NONE);

	CustomMatchHideHostPopup(TRUE);

	// populate list box (based on whether we're in custom or quickmatch)
	populateLadderListBox();
}

//-------------------------------------------------------------------------------------------------
/** Input callback */
//-------------------------------------------------------------------------------------------------
WindowMsgHandledType PopupLadderSelectInput( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 )
{
	switch( msg ) 
	{

		// --------------------------------------------------------------------------------------------
		case GWM_CHAR:
		{
			UnsignedByte key = mData1;
			UnsignedByte state = mData2;
//			if (buttonPushed)
//				break;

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
						switch (s_currentMode)
						{
						case PASS_NONE:
							// re-select whatever was chosen before
							populateLadderComboBox();
							GameSpyCloseOverlay(GSOVERLAY_LADDERSELECT);
							break;
						case PASS_ENTRY:
						case PASS_ERROR:
							setPasswordMode(PASS_NONE);
							break;
						}

					}  // end if

					// don't let key fall through anywhere else
					return MSG_HANDLED;

				}  // end escape

			}  // end switch( key )

		}  // end char

	}  // end switch( msg )

	return MSG_IGNORED;

}

static Int ladderIndex = 0;
void ladderSelectedCallback(void)
{
	handleLadderSelection( ladderIndex );

	// update combo box
	populateLadderComboBox();

	// tear down overlay
	GameSpyCloseOverlay( GSOVERLAY_LADDERSELECT );
}

static __forceinline const char *bfmePasswordString(const AsciiString &value)
{
	const char *data = *(const char **)&value;
	return data ? data + 8 : "";
}

extern const char g_bfmeEmptyAscii[];
extern const unsigned short BFMEEmptyUnicodeString;

static __forceinline const char *bfmeLadderString(const AsciiString &value)
{
	const void *data = *(const void *const *)&value;
	return data ? (const char *)data + 8 : g_bfmeEmptyAscii;
}

static __forceinline const WideChar *bfmeLadderUnicodeString(const UnicodeString &value)
{
	const void *data = *(const void *const *)&value;
	return data ? (const WideChar *)((const char *)data + 8)
		: (const WideChar *)((const char *)&BFMEEmptyUnicodeString);
}

static __forceinline Bool bfmeUnicodeStringIsEmpty(const UnicodeString &value)
{
	const char *data = *(const char **)&value;
	return !data || *(const WideChar *)(data + 4) == 0;
}

//-------------------------------------------------------------------------------------------------
/** System callback */
//-------------------------------------------------------------------------------------------------
WindowMsgHandledType PopupLadderSelectSystem( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 )
{
  switch( msg ) 
	{
		// --------------------------------------------------------------------------------------------
		case GWM_CREATE:
		{
			break;
		}  // end create
    //---------------------------------------------------------------------------------------------
		case GWM_DESTROY:
		{
			parent = NULL;
			listboxLadderSelect = NULL;
			listboxLadderDetails = NULL;
			CustomMatchHideHostPopup(FALSE);
			break;
		}  // end case

    //----------------------------------------------------------------------------------------------
    case GWM_INPUT_FOCUS:
		{
			// if we're given the opportunity to take the keyboard focus we must say we want it
			if( mData1 == TRUE )
				*(Bool *)mData2 = TRUE;
			break;
		}  // end input
    //----------------------------------------------------------------------------------------------
    case GBM_SELECTED:
		{
			GameWindow *control = (GameWindow *)mData1;
			Int controlID = control->winGetWindowId();
			if (controlID == buttonOkID)
			{
				// save selection
				Int selectPos = -1;
				GadgetListBoxGetSelected( listboxLadderSelect, &selectPos );
				if (selectPos < 0)
					break;

				ladderIndex = (Int)GadgetListBoxGetItemData( listboxLadderSelect, selectPos, 0 );
				const LadderInfo *li = TheLadderList->findLadderByIndex( ladderIndex );
				if (li && li->cryptedPassword.isNotEmpty())
				{
					// need password asking
					setPasswordMode(PASS_ENTRY);
				}
				else
				{
					ladderSelectedCallback();
				}
			}
			else if (controlID == buttonCancelID)
			{
				// reset what had been
				populateLadderComboBox();

				// tear down overlay
				GameSpyCloseOverlay( GSOVERLAY_LADDERSELECT );
			}
			else if (controlID == buttonPasswordOkID)
			{
				const LadderInfo *li = TheLadderList->findLadderByIndex( ladderIndex );
				if (!li || li->cryptedPassword.isEmpty())
				{
					// eh?  something's not right.  just pretend they typed something wrong...
					setPasswordMode(PASS_ERROR);
					break;
				}

				AsciiString pass;
				pass.translate(GadgetTextEntryGetText(textEntryPassword));
				if ( pass.isNotEmpty() ) // password ok
				{
					AsciiString cryptPass = EncryptString(bfmePasswordString(pass));
					DEBUG_LOG(("pass is %s, crypted pass is %s, comparing to %s\n",
						pass.str(), cryptPass.str(), li->cryptedPassword.str()));
					if (cryptPass.compare(li->cryptedPassword) == 0)
						ladderSelectedCallback();
					else
						setPasswordMode(PASS_ERROR);
				}
				else
				{
					setPasswordMode(PASS_ERROR);
				}
			}
			else if (controlID == buttonPasswordCancelID)
			{
				setPasswordMode(PASS_NONE);
			}
			else if (controlID == buttonBadPasswordOkID)
			{
				setPasswordMode(PASS_NONE);
			}
			break;
		}  // end input

    //---------------------------------------------------------------------------------------------
		case 0x4014: // BFME GLM_SELECTED
		{
			Int selIndex, selID;
			GadgetListBoxGetSelected(listboxLadderSelect, &selIndex);
			if (selIndex < 0)
				break;

			selID = (Int)GadgetListBoxGetItemData(listboxLadderSelect, selIndex);
			if (!selID)
				break;

            updateLadderDetails(selID, staticTextLadderName, listboxLadderDetails);
			break;
		}  // end GLM_DOUBLE_CLICKED

    //---------------------------------------------------------------------------------------------
		case 0x4015: // BFME GLM_DOUBLE_CLICKED
		{
			GameWindow *control = (GameWindow *)mData1;
			Int controlID = control->winGetWindowId();
			Int selectPos = (Int)mData2;
			GadgetListBoxSetSelected(control, &selectPos);

      if( controlID == listboxLadderSelectID )
			{
				TheWindowManager->winSendSystemMsg( parent, GBM_SELECTED, 
																					(WindowMsgData)buttonOk, buttonOk->winGetWindowId() );
			}
			break;
		}

    //---------------------------------------------------------------------------------------------
		case GEM_EDIT_DONE:
		{
			GameWindow *control = (GameWindow *)mData1;
			Int controlID = control->winGetWindowId();
			if (controlID == textEntryPasswordID)
			{
				TheWindowManager->winSendSystemMsg( parent, GBM_SELECTED, 
																					(WindowMsgData)(TheWindowManager->winGetWindowFromId(passwordParent, buttonPasswordOkID)), buttonPasswordOkID );
			}
			break;
		}

		default:
			return MSG_IGNORED;

	}  // end switch

	return MSG_HANDLED;

}


//-----------------------------------------------------------------------------
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------

static void updateLadderDetails( Int selID, GameWindow *staticTextLadderName, GameWindow *listboxLadderDetails )
{
	if (!staticTextLadderName || !listboxLadderDetails)
		return;

	GadgetStaticTextSetText(staticTextLadderName, UnicodeString::TheEmptyString);
	GadgetListBoxReset(listboxLadderDetails);

	const LadderInfo *info = TheLadderList->findLadderByIndex(selID);
	if (!info)
		return;

	UnicodeString line;
	Color color = GameMakeColor( 255, 255, 255, 255 );
	Color captionColor = GameMakeColor( 0, 255, 255, 255 );

	// name
	line.format(TheGameText->fetch("GUI:LadderNameAndSize"), bfmeLadderUnicodeString(info->name), info->playersPerTeam, info->playersPerTeam);
	GadgetStaticTextSetText(staticTextLadderName, line);

	// location
	if (!bfmeUnicodeStringIsEmpty(info->location))
		GadgetListBoxAddEntryText(listboxLadderDetails, info->location, captionColor, -1);

	// homepage
	line.format(TheGameText->fetch("GUI:LadderURL"), info->homepageURL.str());
	GadgetListBoxAddEntryText(listboxLadderDetails, line, captionColor, -1);

	// description
	if (!bfmeUnicodeStringIsEmpty(info->description))
		GadgetListBoxAddEntryText(listboxLadderDetails, info->description, color, -1);

	// requires password?
	if (info->cryptedPassword.isNotEmpty())
	{
		GadgetListBoxAddEntryText(listboxLadderDetails, TheGameText->fetch("GUI:LadderHasPassword"), captionColor, -1);
	}

	// wins limits
	if (info->minWins)
	{
		line.format(TheGameText->fetch("GUI:LadderMinWins"), info->minWins);
		GadgetListBoxAddEntryText(listboxLadderDetails, line, captionColor, -1);
	}
	if (info->maxWins)
	{
		line.format(TheGameText->fetch("GUI:LadderMaxWins"), info->maxWins);
		GadgetListBoxAddEntryText(listboxLadderDetails, line, captionColor, -1);
	}

	// random factions?
	if (info->randomFactions)
	{
		GadgetListBoxAddEntryText(listboxLadderDetails, TheGameText->fetch("GUI:LadderRandomFactions"), captionColor, -1);
	}
	else
	{
		GadgetListBoxAddEntryText(listboxLadderDetails, TheGameText->fetch("GUI:LadderFactions"), captionColor, -1);
	}

	// factions
	AsciiStringList validFactions = info->validFactions;
	for (AsciiStringListIterator it = validFactions.begin(); it != validFactions.end(); ++it)
	{
		AsciiString marker;
		marker.format("INI:Faction%s", it->str());
		GadgetListBoxAddEntryText(listboxLadderDetails, TheGameText->fetch(marker), color, -1);
	}

	// random maps?
	if (info->randomMaps)
	{
		GadgetListBoxAddEntryText(listboxLadderDetails, TheGameText->fetch("GUI:LadderRandomMaps"), captionColor, -1);
	}
	else
	{
		GadgetListBoxAddEntryText(listboxLadderDetails, TheGameText->fetch("GUI:LadderMaps"), captionColor, -1);
	}

	// maps
	AsciiStringList validMaps = info->validMaps;
	for (it = validMaps.begin(); it != validMaps.end(); ++it)
	{
		const MapMetaData *md = TheMapCache->findMap(*it);
		if (md)
		{
			GadgetListBoxAddEntryText(listboxLadderDetails, md->m_displayName, color, -1);
		}
	}
}

// BFME's WindowLayout vtable has the virtual operations used by retail here;
// the shared Zero Hour header models these as non-virtual pool methods.
class Rva004D8440WindowLayout
{
public:
	virtual void runInit(void *userData);
	virtual ~Rva004D8440WindowLayout();
	virtual void runUpdate(void *userData);
	virtual void runShutdown(void *userData);
	virtual void hide(Bool hide);
	virtual void bringForward(void);
	virtual void addWindow(GameWindow *window);
	virtual void removeWindow(GameWindow *window);
	virtual void destroyWindows(void);

	void deleteInstance(void) { delete this; }
};

class Rva004D8440GameSpyInfo
{
public:
#define RVA004D8440_GS_SLOT(N) virtual void slot##N();
	RVA004D8440_GS_SLOT(00) RVA004D8440_GS_SLOT(01)
	RVA004D8440_GS_SLOT(02) RVA004D8440_GS_SLOT(03)
	RVA004D8440_GS_SLOT(04) RVA004D8440_GS_SLOT(05)
	RVA004D8440_GS_SLOT(06) RVA004D8440_GS_SLOT(07)
	RVA004D8440_GS_SLOT(08) RVA004D8440_GS_SLOT(09)
	RVA004D8440_GS_SLOT(10) RVA004D8440_GS_SLOT(11)
	RVA004D8440_GS_SLOT(12) RVA004D8440_GS_SLOT(13)
	RVA004D8440_GS_SLOT(14) RVA004D8440_GS_SLOT(15)
	RVA004D8440_GS_SLOT(16) RVA004D8440_GS_SLOT(17)
	RVA004D8440_GS_SLOT(18) RVA004D8440_GS_SLOT(19)
	RVA004D8440_GS_SLOT(20) RVA004D8440_GS_SLOT(21)
	RVA004D8440_GS_SLOT(22) RVA004D8440_GS_SLOT(23)
	RVA004D8440_GS_SLOT(24) RVA004D8440_GS_SLOT(25)
	RVA004D8440_GS_SLOT(26) RVA004D8440_GS_SLOT(27)
	RVA004D8440_GS_SLOT(28) RVA004D8440_GS_SLOT(29)
	RVA004D8440_GS_SLOT(30) RVA004D8440_GS_SLOT(31)
	RVA004D8440_GS_SLOT(32) RVA004D8440_GS_SLOT(33)
	RVA004D8440_GS_SLOT(34) RVA004D8440_GS_SLOT(35)
	RVA004D8440_GS_SLOT(36) RVA004D8440_GS_SLOT(37)
#undef RVA004D8440_GS_SLOT
	virtual StagingRoomMap *getStagingRoomList(void);
};

class Rva004D8440GameSpyStagingRoom
{
public:
	// ?getLadderPort@GameSpyStagingRoom@@QBEGXZ
	UnsignedShort getLadderPort(void) const
	{
		return *(const UnsignedShort *)((const char *)this + 0x450);
	}
};

static __forceinline void closeRightClickMenu(GameWindow *win)
{
	if(!win)
		return;

	{
		Rva004D8440WindowLayout *winLay =
			(Rva004D8440WindowLayout *)win->winGetLayout();
		if(!winLay)
			return;
		winLay->destroyWindows();
		winLay->deleteInstance();
		winLay = NULL;
	}

}
void RCGameDetailsMenuInit( WindowLayout *layout, void *userData )
{
}
// Opaque owner for retail 0x004D79E0 (34 B): GameWindow in ECX on entry,
// winGetLayout, null check, destroyWindows (slot 8), virtual deleting
// destructor (slot 1, arg 1). No named caller names it; identity stays at
// the address token.
// ?Rva004D79E0@Rva004D79E0Owner@@QAEXXZ
class Rva004D79E0Owner
{
public:
	void Rva004D79E0();
};
void Rva004D79E0Owner::Rva004D79E0()
{
	GameWindow *win = (GameWindow *)this;
	if(!win)
		return;
	{
		Rva004D8440WindowLayout *winLay =
			(Rva004D8440WindowLayout *)win->winGetLayout();
		if(!winLay)
			return;
		winLay->destroyWindows();
		winLay->deleteInstance();
		winLay = NULL;
	}
}

// ?RCGameDetailsMenuSystem@@YA?AW4WindowMsgHandledType@@PAVGameWindow@@III@Z
WindowMsgHandledType RCGameDetailsMenuSystem( GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2 )
{

	static NameKeyType ladderInfoID = NAMEKEY_INVALID;
	static NameKeyType buttonOkID = NAMEKEY_INVALID;
	switch( msg )
	{
		
		case GWM_CREATE:
			{
				ladderInfoID = NAMEKEY("RCGameDetailsMenu.wnd:ButtonLadderDetails");
				buttonOkID = NAMEKEY("PopupLadderDetails.wnd:ButtonOk");
				break;
			} // case GWM_DESTROY:

		case GGM_CLOSE:
			{
				closeRightClickMenu(window);
				//rcMenu = NULL;
				break;
			}

		case GWM_DESTROY:
			{
				break;
			} // case GWM_DESTROY:

		case GBM_SELECTED:
			{
				GameWindow *control = (GameWindow *)mData1;
				Int controlID = control->winGetWindowId();
				Int selectedID = (Int)window->winGetUserData();
				if(!selectedID)
					break;
				closeRightClickMenu(window);

				if (controlID == ladderInfoID)
				{
					StagingRoomMap *srm =
						((Rva004D8440GameSpyInfo *)TheGameSpyInfo)->getStagingRoomList();
					StagingRoomMap::iterator srmIt = srm->find(selectedID);
					if (srmIt != srm->end())
					{
						GameSpyStagingRoom *theRoom = srmIt->second;
						if (!theRoom)
							break;
						const LadderInfo *linfo = TheLadderList->findLadder(
							theRoom->getLadderIP(),
							((Rva004D8440GameSpyStagingRoom *)theRoom)->getLadderPort());
						if (linfo)
						{
							WindowLayout *rcLayout = TheWindowManager->winCreateLayout(
								AsciiString("Menus/PopupLadderDetails.wnd"));	
							if (!rcLayout)
								break;

							GameWindow *rcMenu = rcLayout->getFirstWindow();
							((Rva004D8440WindowLayout *)rcMenu->winGetLayout())->runInit(NULL);
							rcMenu->winBringToTop();
							rcMenu->winHide(FALSE);
							
							rcMenu->winSetUserData((void *)selectedID);
							TheWindowManager->winSetLoneWindow(rcMenu);

							GameWindow *st = TheWindowManager->winGetWindowFromId(NULL,
								NAMEKEY("PopupLadderDetails.wnd:StaticTextLadderName"));
							GameWindow *lb = TheWindowManager->winGetWindowFromId(NULL,
								NAMEKEY("PopupLadderDetails.wnd:ListBoxLadderDetails"));
							updateLadderDetails(selectedID, st, lb);
						}
					}
				}
				break;
			}
		default:
			return MSG_IGNORED;
	
	}//Switch		
	return MSG_HANDLED;
}
