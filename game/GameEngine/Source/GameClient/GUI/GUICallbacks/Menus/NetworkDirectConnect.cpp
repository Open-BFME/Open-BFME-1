// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Igame/Libraries/Source/WWVegas/WWLib /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// Open-BFME5: retail calls AsciiString(const char *) out of line at 0x00088BC0
// from this TU. The attribute lives guarded in AsciiString.h; the choice is
// per call site, so it is opted into here rather than turned on globally.
#define BFME_ASCIISTRING_CSTR_CTOR_NOINLINE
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
// FILE: NetworkDirectConnect.cpp
// Author: Bryan Cleveland, November 2001
// Description: Lan Lobby Menu
///////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#define ASCIISTRING_H
#include "ascii_string.h"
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

#include "GameSpy/peer/peer.h"

#include "Common/QuotedPrintable.h"
#include "Common/UserPreferences.h"
#include "GameClient/AnimateWindowManager.h"
#include "GameClient/WindowLayout.h"
#include "GameClient/Gadget.h"
#include "GameClient/GameText.h"
#include "GameClient/GameWindowManager.h"
#include "GameClient/GadgetComboBox.h"
#include "GameClient/GadgetTextEntry.h"
#include "GameClient/GadgetStaticText.h"
#include "GameClient/Shell.h"
#include "GameClient/GameWindowTransitions.h"

#ifndef _IPENUMERATION_H_
#define _IPENUMERATION_H_
class EnumeratedIP
{
public:
	UnsignedInt getIP() const { return m_IP; }
	EnumeratedIP *getNext() const { return m_next; }
private:
	AsciiString m_IPstring;
	UnsignedInt m_IP;
	EnumeratedIP *m_next;
};
class IPEnumeration
{
public:
	IPEnumeration();
	~IPEnumeration();
	EnumeratedIP *getAddresses();
private:
	EnumeratedIP *m_IPlist;
	Bool m_isWinsockInitialized;
};
#endif

#ifndef _LANAPI_H_
#define _LANAPI_H_
static const Int g_lanPlayerNameLength = 12;
struct BfmeNetAddress;
class LANAPI
{
public:
	LANAPI();
	virtual ~LANAPI();
	virtual void init();
	virtual void slot2();
	virtual void slot3();
	virtual void reset();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void RequestGameJoinDirectConnect(const BfmeNetAddress &address);
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void RequestGameCreate(UnicodeString gameName, Bool isDirectConnect);
	virtual void slot23();
	virtual void RequestSetName(UnicodeString newName);
	virtual void RequestLobbyLeave(Bool forced);
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void slot30();
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void slot35();
	virtual void slot36();
	virtual void slot37();
	virtual void slot38();
	virtual void slot39();
	virtual void slot40();
	virtual void slot41();
	virtual void slot42();
	virtual void slot43();
	virtual void slot44();
	virtual Bool SetLocalIP(UnsignedInt ip);
	virtual void slot46();
	virtual void slot47();
	virtual void slot48();
	virtual void slot49();
	virtual void slot50();
	virtual void slot51();
	virtual void slot52();
	virtual void slot53();
	virtual void slot54();
	virtual UnsignedInt GetLocalIP();
private:
	unsigned char m_storage[0x64];
};
extern LANAPI *TheLAN;
#endif

#include "GameNetwork/LANAPICallbacks.h"
class BfmeLanCallView
{
public:
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4() = 0;
	virtual void slot5() = 0;
	virtual void slot6() = 0;
	virtual void slot7() = 0;
	virtual void slot8() = 0;
	virtual void slot9() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void slot17() = 0;
	virtual void slot18() = 0;
	virtual void slot19() = 0;
	virtual void slot20() = 0;
	virtual void slot21() = 0;
	virtual void slot22() = 0;
	virtual void slot23() = 0;
	virtual void slot24() = 0;
	virtual void RequestLobbyLeave(Bool forced) = 0;
	virtual void slot26() = 0;
	virtual void slot27() = 0;
	virtual void slot28() = 0;
	virtual void slot29() = 0;
	virtual void slot30() = 0;
	virtual void slot31() = 0;
	virtual void slot32() = 0;
	virtual void slot33() = 0;
	virtual void slot34() = 0;
	virtual void slot35() = 0;
	virtual void slot36() = 0;
	virtual void slot37() = 0;
	virtual void slot38() = 0;
	virtual void slot39() = 0;
	virtual void slot40() = 0;
	virtual void slot41() = 0;
	virtual void slot42() = 0;
	virtual void slot43() = 0;
	virtual void slot44() = 0;
	virtual Bool SetLocalIP(UnsignedInt ip) = 0;
	virtual void slot46() = 0;
	virtual void slot47() = 0;
	virtual void slot48() = 0;
	virtual void slot49() = 0;
	virtual void slot50() = 0;
	virtual void slot51() = 0;
	virtual void slot52() = 0;
	virtual void slot53() = 0;
	virtual void slot54() = 0;
	virtual UnsignedInt *getRva00685630Address() = 0;
};


inline unsigned int bfmeUnicodeStringLength( const UnicodeString &value )
{
	const unsigned short *data = *(const unsigned short *const *)&value;
	return data ? data[2] : 0;
}

// Retail reads the string buffer directly here: a 16-bit length at +4 and the
// text at +8.
inline unsigned short bfmeNameLength(const UnicodeString &value)
{
	const unsigned short *data = *(const unsigned short *const *)&value;
	return data ? data[2] : 0;
}

inline const WideChar *bfmeNameText(const UnicodeString &value)
{
	const WideChar *data = *(const WideChar *const *)&value;
	return data ? data + 4 : L"";
}

inline void bfmeRemoveLastChar(UnicodeString &value)
{
	((StringBase<WideChar> *)&value)->removeLastChar();
}

inline NameKeyType bfmeNameToKey( const AsciiString &value )
{
	const char *header = *(const char *const *)&value;
	const char *text = header ? header + 8 : "";
	return TheNameKeyGenerator->nameToKey(text);
}

class BfmeLayoutCallView
{
public:
	virtual void slot0() = 0;
	virtual void slot4() = 0;
	virtual void slot8() = 0;
	virtual void slotC() = 0;
	virtual void hide(Bool immediate) = 0;
	virtual void bringForward() = 0;
};

// UnicodeString is StringBase<WideChar>, and retail inlined its one-line
// forwarders away: the call sites below encode ?set@?$StringBase@G@@QAEXABV1@@Z
// (0x00888530) and ??0?$StringBase@G@@AAE@ABV0@@Z (0x00888400) directly.  The
// StringBase template itself comes from the shim this TU already uses.
inline void UnicodeString::set( const UnicodeString &stringSrc )
{
	reinterpret_cast<StringBase<WideChar> &>( *this ).set(
		reinterpret_cast<const StringBase<WideChar> &>( stringSrc ) );
}

inline UnicodeString::UnicodeString( const UnicodeString &stringSrc )
{
	((StringBase<WideChar> *)this)->StringBase<WideChar>::StringBase(
		*(const StringBase<WideChar> *)&stringSrc );
}

inline UnicodeString::UnicodeString( const WideChar *stringSrc )
{
	((StringBase<WideChar> *)this)->StringBase<WideChar>::StringBase( stringSrc );
}

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

// window ids ------------------------------------------------------------------------------

// Window Pointers ------------------------------------------------------------------------

// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////

extern Bool LANbuttonPushed;
extern Bool LANisShuttingDown;

static Bool isShuttingDown = false;
// Retail 0x012F3E9D / 0x012F3EA4 / 0x012F3EA8 are external cells of this TU:
// other units read them, so none is TU-local.
Bool buttonPushed = false;

NameKeyType buttonBackID = NAMEKEY_INVALID;
NameKeyType buttonHostID = NAMEKEY_INVALID;
NameKeyType buttonJoinID = NAMEKEY_INVALID;
static NameKeyType editPlayerNameID = NAMEKEY_INVALID;
static NameKeyType comboboxRemoteIPID = NAMEKEY_INVALID;
static NameKeyType staticLocalIPID = NAMEKEY_INVALID;

static GameWindow *buttonBack = NULL;
static GameWindow *buttonHost = NULL;
static GameWindow *buttonJoin = NULL;
static GameWindow *editPlayerName = NULL;
static GameWindow *comboboxRemoteIP = NULL;
static GameWindow *staticLocalIP = NULL;

extern Int GadgetComboBoxAddEntry(
	GameWindow *comboBox, UnicodeString text, Color color);

void PopulateRemoteIPComboBox()
{
	LANPreferences userprefs;
	GadgetComboBoxReset(comboboxRemoteIP);

	Int numRemoteIPs = userprefs.getNumRemoteIPs();
	Color white = GameMakeColor(255,255,255,255);

	for (Int i = 0; i < numRemoteIPs; ++i)
	{
		UnicodeString entry;
		entry = userprefs.getRemoteIPEntry(i);
		GadgetComboBoxAddEntry(comboboxRemoteIP, entry, white);
	}

	if (numRemoteIPs > 0)
	{
		GadgetComboBoxSetSelectedPos(comboboxRemoteIP, 0, TRUE);
	}
	userprefs.write();
}

void HostDirectConnectGame()
{
	// Init LAN API Singleton
	DEBUG_ASSERTCRASH(TheLAN != NULL, ("TheLAN is NULL!"));
	if (!TheLAN)
	{
		TheLAN = NEW LANAPI();
	}

	UnsignedInt localIP = *((BfmeLanCallView *)TheLAN)->getRva00685630Address();
	UnicodeString localIPString;
	localIPString.format(UnicodeString(L"%d.%d.%d.%d"), localIP >> 24, (localIP & 0xff0000) >> 16, (localIP & 0xff00) >> 8, localIP & 0xff);

	UnicodeString name;
	name = GadgetTextEntryGetText(editPlayerName);

	LANPreferences prefs;
	prefs["UserName"] = UnicodeStringToQuotedPrintable(name);
	prefs.write();

	while (bfmeNameLength(name) > g_lanPlayerNameLength)
		name.removeLastChar();
	TheLAN->RequestSetName(name);
	TheLAN->RequestGameCreate(localIPString, TRUE);
}

//-------------------------------------------------------------------------------------------------
/** Initialize the WOL Welcome Menu */
//-------------------------------------------------------------------------------------------------
void NetworkDirectConnectInit( WindowLayout *layout, void *userData )
{
	LANbuttonPushed = false;
	LANisShuttingDown = false;

	if (TheLAN == NULL)
	{
		TheLAN = NEW LANAPI();
		TheLAN->init();
	}
	TheLAN->reset();

	buttonPushed = false;
	isShuttingDown = false;
	TheShell->showShellMap(TRUE);
	buttonBackID = bfmeNameToKey( AsciiString( "NetworkDirectConnect.wnd:ButtonBack" ) );
	buttonHostID = bfmeNameToKey( AsciiString( "NetworkDirectConnect.wnd:ButtonHost" ) );
	buttonJoinID = bfmeNameToKey( AsciiString( "NetworkDirectConnect.wnd:ButtonJoin" ) );
	editPlayerNameID = bfmeNameToKey( AsciiString( "NetworkDirectConnect.wnd:EditPlayerName" ) );
	comboboxRemoteIPID = bfmeNameToKey( AsciiString( "NetworkDirectConnect.wnd:ComboboxRemoteIP" ) );
	staticLocalIPID = bfmeNameToKey( AsciiString( "NetworkDirectConnect.wnd:StaticLocalIP" ) );

	buttonBack = TheWindowManager->winGetWindowFromId( NULL,  buttonBackID);
	buttonHost = TheWindowManager->winGetWindowFromId( NULL,	buttonHostID);
	buttonJoin = TheWindowManager->winGetWindowFromId( NULL,	buttonJoinID);
	editPlayerName = TheWindowManager->winGetWindowFromId( NULL,	editPlayerNameID);
	comboboxRemoteIP = TheWindowManager->winGetWindowFromId( NULL,	comboboxRemoteIPID);
	staticLocalIP = TheWindowManager->winGetWindowFromId( NULL, staticLocalIPID);

//	// animate controls
//	TheShell->registerWithAnimateManager(buttonBack, WIN_ANIMATION_SLIDE_LEFT, TRUE, 800);
//	TheShell->registerWithAnimateManager(buttonHost, WIN_ANIMATION_SLIDE_LEFT, TRUE, 600);
//	TheShell->registerWithAnimateManager(buttonJoin, WIN_ANIMATION_SLIDE_LEFT, TRUE, 200);
//
	LANPreferences userprefs;
	UnicodeString name;
	name = userprefs.getUserName();

	if (bfmeUnicodeStringLength(name) == 0)
	{
		name = TheGameText->fetch("GUI:Player");
	}

	GadgetTextEntrySetText(editPlayerName, name);

	PopulateRemoteIPComboBox();

	UnicodeString ipstr;

	delete TheLAN;
	TheLAN = NULL;

	if (TheLAN == NULL) {
//		DEBUG_ASSERTCRASH(TheLAN != NULL, ("TheLAN is null initializing the direct connect screen."));
		TheLAN = NEW LANAPI();

		OptionPreferences prefs;
		UnsignedInt IP = prefs.getOnlineIPAddress();
		
		IPEnumeration IPs;

//		if (!IP)
//		{
			EnumeratedIP *IPlist = IPs.getAddresses();
			DEBUG_ASSERTCRASH(IPlist, ("No IP addresses found!"));
			if (!IPlist)
			{
				/// @todo: display error and exit lan lobby if no IPs are found
			}

			Bool foundIP = FALSE;
			EnumeratedIP *tempIP = IPlist;
			while ((tempIP != NULL) && (foundIP == FALSE)) {
				if (IP == tempIP->getIP()) {
					foundIP = TRUE;
				}
				tempIP = tempIP->getNext();
			}

			if (foundIP == FALSE) {
				// The IP that we had no longer exists, we need to pick a new one.
				IP = IPlist->getIP();
			}

//			IP = IPlist->getIP();
//		}
		TheLAN->init();
		TheLAN->SetLocalIP(IP);
	}

	UnsignedInt ip = *((BfmeLanCallView *)TheLAN)->getRva00685630Address();
	ipstr.format(UnicodeString(L"%d.%d.%d.%d"), ip >> 24, (ip & 0xff0000) >> 16, (ip & 0xff00) >> 8, ip & 0xff);
	GadgetStaticTextSetText(staticLocalIP, ipstr);

	TheLAN->RequestLobbyLeave(true);
	((BfmeLayoutCallView *)layout)->hide(FALSE);
	((BfmeLayoutCallView *)layout)->bringForward();
	TheTransitionHandler->setGroup("NetworkDirectConnectFade");


} // NetworkDirectConnectInit

//-------------------------------------------------------------------------------------------------
// Open-BFME5: BFME made WindowLayout::hide VIRTUAL. Retail reaches it through
// vtable slot 0x10 -- `mov eax,[esi]` then `call dword ptr [eax+0x10]` -- where
// the Zero Hour WindowLayout.h in this tree declares it an ordinary member and
// we emit a direct `call 0x00497A00`. That direct target is the right function;
// only the dispatch is wrong. Correcting the declaration would touch every TU
// that includes WindowLayout.h and force the full repo gate, so it is spelled
// TU-locally instead: a shim whose fifth virtual lands on that slot, and a cast
// at the one call site that needs it. Slots 0-3 stay anonymous because nothing
// here needs them.
//-------------------------------------------------------------------------------------------------
class BfmeVirtualHideLayout
{
public:
	virtual void slot0() = 0;
	virtual void slot4() = 0;
	virtual void slot8() = 0;
	virtual void slotC() = 0;
	virtual void hide( Bool immediate ) = 0;
};

//-------------------------------------------------------------------------------------------------
/** This is called when a shutdown is complete for this menu */
//-------------------------------------------------------------------------------------------------
// Retail 0x004D2440 (31 B): this menu static over isShuttingDown
// (VA 0x012F3E9C); layout arrives in ESI beside NetworkDirectConnectUpdate
// and Shutdown (vtable slot 0x10 hide(TRUE), then Shell::shutdownComplete
// via ILT 0x2F1D). Update/Shutdown inline the same sequence; refs=0.
// ?shutdownCompleteNetworkDirectConnect@@YAXPAVWindowLayout@@@Z
static void shutdownCompleteNetworkDirectConnect( WindowLayout *layout )
{

	isShuttingDown = false;

	// hide the layout
	((BfmeVirtualHideLayout *)layout)->hide( TRUE );

	// our shutdown is complete
	TheShell->shutdownComplete( layout );

}  // end if

//-------------------------------------------------------------------------------------------------
/** WOL Welcome Menu shutdown method */
//-------------------------------------------------------------------------------------------------
void NetworkDirectConnectShutdown( WindowLayout *layout, void *userData )
{
	isShuttingDown = true;

	// if we are shutting down for an immediate pop, skip the animations
	Bool popImmediate = *(Bool *)userData;
	if( popImmediate )
	{

		shutdownCompleteNetworkDirectConnect( layout );
		return;

	}  //end if

	TheShell->reverseAnimatewindow();

	TheTransitionHandler->reverse("NetworkDirectConnectFade");
}  // NetworkDirectConnectShutdown


//-------------------------------------------------------------------------------------------------
/** WOL Welcome Menu update method */
//-------------------------------------------------------------------------------------------------
void NetworkDirectConnectUpdate( WindowLayout * layout, void *userData)
{
	// We'll only be successful if we've requested to 
	if(isShuttingDown && TheShell->isAnimFinished() && TheTransitionHandler->isFinished())
		shutdownCompleteNetworkDirectConnect(layout);
}// NetworkDirectConnectUpdate

//-------------------------------------------------------------------------------------------------
/** WOL Welcome Menu input callback */
//-------------------------------------------------------------------------------------------------
WindowMsgHandledType NetworkDirectConnectInput( GameWindow *window, UnsignedInt msg,
																			 WindowMsgData mData1, WindowMsgData mData2 )
{
	switch( msg ) 
	{

		// --------------------------------------------------------------------------------------------
		case GWM_CHAR:
		{
			UnsignedByte key = mData1;
			UnsignedByte state = mData2;
			if (buttonPushed)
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
}// NetworkDirectConnectInput

#include <stdio.h>
#include <string.h>

// Identity: ZH NetworkDirectConnect.cpp UpdateRemoteIPList; RemoteIP0 and
// NumRemoteIPs writes and matched JoinDirectConnectGame's call to this body.
void UpdateRemoteIPList()
{
	Int n1[4], n2[4];
	LANPreferences prefs;
	Int numEntries = GadgetComboBoxGetLength(comboboxRemoteIP);
	Int currentSelection = -1;
	GadgetComboBoxGetSelectedPos(comboboxRemoteIP, &currentSelection);
	UnicodeString unisel = GadgetComboBoxGetText(comboboxRemoteIP);
	AsciiString sel;
	sel.translate(unisel);

//	UnicodeString newEntry = prefs.getRemoteIPEntry(0);
	UnicodeString newEntry = unisel;
	UnicodeString newIP;
	((StringBase<unsigned short> *)&newEntry)->nextToken((StringBase<unsigned short> *)&newIP, (const unsigned short *)bfmeNameText(UnicodeString(L":")));
	Int numFields = swscanf(bfmeNameText(newIP), L"%d.%d.%d.%d", &(n1[0]), &(n1[1]), &(n1[2]), &(n1[3]));

	if (numFields != 4) {
		// this is not a properly formatted IP, don't change a thing.
		return;
	}

	prefs["RemoteIP0"] = sel;

	Int currentINIEntry = 1;

	for (Int i = 0; i < numEntries; ++i)
	{
		if (i != currentSelection)
		{
			GadgetComboBoxSetSelectedPos(comboboxRemoteIP, i, FALSE);
			UnicodeString uni;
			uni = GadgetComboBoxGetText(comboboxRemoteIP);
			AsciiString ascii;
			ascii.translate(uni);

			// prevent more than one copy of an IP address from being put in the list.
			if (currentSelection == -1)
			{
				UnicodeString oldEntry = uni;
				UnicodeString oldIP;
				((StringBase<unsigned short> *)&oldEntry)->nextToken((StringBase<unsigned short> *)&oldIP, (const unsigned short *)bfmeNameText(UnicodeString(L":")));

				swscanf(bfmeNameText(oldIP), L"%d.%d.%d.%d", &(n2[0]), &(n2[1]), &(n2[2]), &(n2[3]));

				Bool isEqual = TRUE;
				for (Int i = 0; (i < 4) && (isEqual == TRUE); ++i) {
					if (n1[i] != n2[i]) {
						isEqual = FALSE;
					}
				}
				// check to see if this is a duplicate or if this is not a properly formatted IP address.
				if (isEqual == TRUE)
				{
					--numEntries;
					continue;
				}
			}
			AsciiString temp;
			temp.format("RemoteIP%d", currentINIEntry);
			++currentINIEntry;
			prefs[temp.str()] = ascii;
		}
	}

	if (currentSelection == -1)
	{
		++numEntries;
	}

	AsciiString numRemoteIPs;
	numRemoteIPs.format("%d", numEntries);

	prefs["NumRemoteIPs"] = numRemoteIPs;

	prefs.write();
}

// Retail's direct-connect body passes the BFME address pair to vtable slot 12
// as a temporary; a named local keeps its own frame slot and makes the frame
// four bytes too big.
// The caller ILT at 0x000208E7 names this body JoinDirectConnectGame; the
// class owner is otherwise left unclaimed here.
struct BfmeNetAddress
{
	BfmeNetAddress(UnsignedInt ip, UnsignedShort port) : m_ip(ip), m_port(port) {}
	UnsignedInt m_ip;
	UnsignedShort m_port;
};

void JoinDirectConnectGame()
{
	if (!TheLAN)
	{
		TheLAN = NEW LANAPI();
	}

	UnicodeString ipunistring = GadgetComboBoxGetText(comboboxRemoteIP);
	AsciiString asciientry;
	asciientry.translate(ipunistring);

	AsciiString ipstring;
	asciientry.nextToken(&ipstring, "(");

	char ipstr[16];
	strcpy(ipstr, ipstring.str());

	Int ip1, ip2, ip3, ip4;
	sscanf(ipstr, "%d.%d.%d.%d", &ip1, &ip2, &ip3, &ip4);

	DEBUG_LOG(("JoinDirectConnectGame - joining at %d.%d.%d.%d\n", ip1, ip2, ip3, ip4));
	UnsignedInt ipaddress = (ip1 << 24) + (ip2 << 16) + (ip3 << 8) + ip4;

	UnicodeString name;
	name = GadgetTextEntryGetText(editPlayerName);

	LANPreferences prefs;
	prefs["UserName"] = UnicodeStringToQuotedPrintable(name);
	prefs.write();

	UpdateRemoteIPList();
	PopulateRemoteIPComboBox();

	while (bfmeNameLength(name) > g_lanPlayerNameLength)
		bfmeRemoveLastChar(name);
	TheLAN->RequestSetName(name);

	TheLAN->RequestGameJoinDirectConnect(BfmeNetAddress(ipaddress, 0x1f98));
}

// ?NetworkDirectConnectSystem@@YA?AW4WindowMsgHandledType@@PAVGameWindow@@III@Z
WindowMsgHandledType NetworkDirectConnectSystem(GameWindow *window,
	UnsignedInt msg, UnsignedInt mData1, UnsignedInt mData2)
{
	UnicodeString txtInput;

	switch (msg)
	{
		case GWM_CREATE:
		{
			break;
		}

		case GWM_DESTROY:
		{
			break;
		}

		case GWM_INPUT_FOCUS:
		{
			if (mData1 == 1)
				*(Bool *)mData2 = true;

			return MSG_HANDLED;
		}

		case GBM_SELECTED:
		{
			if (buttonPushed)
				break;

			GameWindow *control = (GameWindow *)mData1;
			Int controlID = control->winGetWindowId();

			if (controlID == buttonBackID)
			{
				UnicodeString name;
				name = GadgetTextEntryGetText(editPlayerName);

				LANPreferences prefs;
				prefs["UserName"] = UnicodeStringToQuotedPrintable(name);
				prefs.write();

				while (bfmeNameLength(name) > 12)
					bfmeRemoveLastChar(name);
				TheLAN->RequestSetName(name);

				buttonPushed = true;
				LANbuttonPushed = true;
				TheShell->pop();
			}
			else if (controlID == buttonHostID)
			{
				HostDirectConnectGame();
			}
			else if (controlID == buttonJoinID)
			{
				JoinDirectConnectGame();
			}
			break;
		}

		case GEM_EDIT_DONE:
		{
			break;
		}
		default:
			return MSG_IGNORED;
	}

	return MSG_HANDLED;
}
