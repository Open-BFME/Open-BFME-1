// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME: ReplayMenuInit, retail 0x004E1D00, 808 bytes.
// Converted from gen-dump d_004e1d00. ZH twin is in ReplayMenu.cpp; that TU
// already owns PopulateReplayFileListbox unwind labels, so this lives here.
// BFME clears GameWindow+0x1F4 on the menu parent (same field SaveLoadMenuInit
// writes). GadgetParent uses the const-char nameToKey overload; the six
// child IDs go through a by-value AsciiString temp.

#include "../../../../../Include/Common/ScalarTypes.h"


#include "../../../../../Include/Common/NameKeyType.h"
#include "../../../../../Include/Common/ScalarTypes/WideChar.h"




#include "ascii_string.h"
#include "unicode_string.h"

// Retail calls StringBase directly for these lifetimes.
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::UnicodeString( const UnicodeString &that )
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(
		*(const StringBase<unsigned short> *)&that );
}
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }
inline UnicodeString &UnicodeString::operator=( const UnicodeString &that )
{
	((StringBase<unsigned short> *)this)->set( *(const StringBase<unsigned short> *)&that );
	return *this;
}

class GameWindow
{
public:
	int winHide( Bool hide );
	Int winGetWindowId();

	char m_pad[ 0x1F4 ];
	void *m_fieldAt1F4;
};

class WindowLayout
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void hide( Bool hide );
};

class Shell
{
public:
	Bool showShellMap( Bool show );
	void pop();
	void hide( Bool shutdownImmediate );
};

class NameKeyGenerator
{
public:
	NameKeyType nameToKey( const char *name );
};

class GameWindowManager
{
public:
#define WM_SLOT(n) virtual void _wm_##n();
	WM_SLOT(0)  WM_SLOT(1)  WM_SLOT(2)  WM_SLOT(3)  WM_SLOT(4)
	WM_SLOT(5)  WM_SLOT(6)  WM_SLOT(7)  WM_SLOT(8)  WM_SLOT(9)
	WM_SLOT(10) WM_SLOT(11) WM_SLOT(12) WM_SLOT(13) WM_SLOT(14)
	WM_SLOT(15) WM_SLOT(16) WM_SLOT(17) WM_SLOT(18) WM_SLOT(19)
	WM_SLOT(20) WM_SLOT(21) WM_SLOT(22) WM_SLOT(23) WM_SLOT(24)
	WM_SLOT(25) WM_SLOT(26) WM_SLOT(27) WM_SLOT(28) WM_SLOT(29)
	WM_SLOT(30) WM_SLOT(31) WM_SLOT(32) WM_SLOT(33) WM_SLOT(34)
	WM_SLOT(35) WM_SLOT(36) WM_SLOT(37) WM_SLOT(38) WM_SLOT(39)
	WM_SLOT(40) WM_SLOT(41) WM_SLOT(42) WM_SLOT(43)
#undef WM_SLOT
	virtual void winSetFocus( GameWindow *window );
#define WM_SLOT(n) virtual void _wm2_##n();
	WM_SLOT(45) WM_SLOT(46) WM_SLOT(47) WM_SLOT(48) WM_SLOT(49)
	WM_SLOT(50) WM_SLOT(51) WM_SLOT(52) WM_SLOT(53) WM_SLOT(54)
#undef WM_SLOT
	virtual GameWindow *winGetWindowFromId( GameWindow *window, NameKeyType id );
};

extern Shell *TheShell;
extern NameKeyGenerator *TheNameKeyGenerator;
extern GameWindowManager *TheWindowManager;

void GadgetListBoxReset( GameWindow *listbox );
void PopulateReplayFileListbox( GameWindow *listbox );

static NameKeyType parentReplayMenuID = NAMEKEY_INVALID;
// Shared with the other ReplayMenu units, which read the same retail globals.
NameKeyType g_Va012F40F4 = NAMEKEY_INVALID;
#define buttonLoadID g_Va012F40F4
NameKeyType g_Va012F40F8 = NAMEKEY_INVALID;
#define buttonBackID g_Va012F40F8
NameKeyType g_Va012F40FC = NAMEKEY_INVALID;
#define listboxReplayFilesID g_Va012F40FC
NameKeyType g_Va012F4100 = NAMEKEY_INVALID;
#define buttonDeleteID g_Va012F4100
NameKeyType g_Va012F4104 = NAMEKEY_INVALID;
#define buttonCopyID g_Va012F4104

static Bool isShuttingDown = false;

static GameWindow *parentReplayMenu = 0;
static GameWindow *buttonLoad = 0;
GameWindow *g_Va012F4114 = 0;
#define buttonBack g_Va012F4114
GameWindow *g_Va012F4118 = 0;
#define listboxReplayFiles g_Va012F4118
static GameWindow *buttonDelete = 0;
static GameWindow *buttonCopy = 0;

static Int initialGadgetDelay = 2;
static Bool justEntered = false;

// ?ReplayMenuInit@@YAXPAVWindowLayout@@PAX@Z
void ReplayMenuInit( WindowLayout *layout, void *userData )
{
	TheShell->showShellMap( true );

	parentReplayMenuID = TheNameKeyGenerator->nameToKey( AsciiString( "ReplayMenu.wnd:ParentReplayMenu" ).str() );
	buttonLoadID = TheNameKeyGenerator->nameToKey( AsciiString( "ReplayMenu.wnd:ButtonLoadReplay" ).str() );
	buttonBackID = TheNameKeyGenerator->nameToKey( AsciiString( "ReplayMenu.wnd:ButtonBack" ).str() );
	listboxReplayFilesID = TheNameKeyGenerator->nameToKey( AsciiString( "ReplayMenu.wnd:ListboxReplayFiles" ).str() );
	buttonDeleteID = TheNameKeyGenerator->nameToKey( AsciiString( "ReplayMenu.wnd:ButtonDeleteReplay" ).str() );
	buttonCopyID = TheNameKeyGenerator->nameToKey( AsciiString( "ReplayMenu.wnd:ButtonCopyReplay" ).str() );

	parentReplayMenu = TheWindowManager->winGetWindowFromId( 0, parentReplayMenuID );
	buttonLoad = TheWindowManager->winGetWindowFromId( parentReplayMenu, buttonLoadID );
	buttonBack = TheWindowManager->winGetWindowFromId( parentReplayMenu, buttonBackID );
	listboxReplayFiles = TheWindowManager->winGetWindowFromId( parentReplayMenu, listboxReplayFilesID );
	buttonDelete = TheWindowManager->winGetWindowFromId( parentReplayMenu, buttonDeleteID );
	buttonCopy = TheWindowManager->winGetWindowFromId( parentReplayMenu, buttonCopyID );

	GadgetListBoxReset( listboxReplayFiles );
	PopulateReplayFileListbox( listboxReplayFiles );

	layout->hide( false );

	TheWindowManager->winSetFocus( parentReplayMenu );
	if ( parentReplayMenu )
		parentReplayMenu->m_fieldAt1F4 = 0;

	justEntered = true;
	initialGadgetDelay = 2;
	GameWindow *win = TheWindowManager->winGetWindowFromId( 0,
		TheNameKeyGenerator->nameToKey( "ReplayMenu.wnd:GadgetParent" ) );
	if ( win )
		win->winHide( true );
	isShuttingDown = false;
}

class GameTextInterface
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual UnicodeString fetch( const char *label, Bool *exists = 0 );
};

class RecorderClass
{
public:
	Bool playbackFile( AsciiString filename );
	Bool testVersionPlayback( AsciiString filename );
};

extern GameTextInterface *TheGameText;
extern RecorderClass *TheRecorder;

void GadgetListBoxGetSelected( GameWindow *listbox, Int *selected );
UnicodeString GetReplayFilenameFromListbox( GameWindow *listbox, Int index );
GameWindow *MessageBoxOk( UnicodeString title, UnicodeString message,
	void (*callback)( void ) );

GameWindow *MessageBoxYesNo( UnicodeString title, UnicodeString message,
	void (*yesCallback)( void ), void (*noCallback)( void ) );

void reallyLoadReplay( void )
{
	UnicodeString filename;
	Int selected;
	GadgetListBoxGetSelected( listboxReplayFiles, &selected );
	if( selected < 0 )
	{
		MessageBoxOk( TheGameText->fetch( "GUI:NoFileSelected" ),
			TheGameText->fetch( "GUI:PleaseSelectAFile" ), 0 );
		return;
	}

	filename = GetReplayFilenameFromListbox( listboxReplayFiles, selected );

	AsciiString asciiFilename;
	asciiFilename.translate( filename );

	TheRecorder->playbackFile( asciiFilename );

	if( parentReplayMenu != 0 )
	{
		parentReplayMenu->winHide( true );
	}
	TheShell->pop();
	TheShell->hide( true );
}

void copyReplayFlag( void );
void deleteReplayFlag( void );

enum WindowMsgHandledType { MSG_IGNORED, MSG_HANDLED };
typedef UnsignedInt WindowMsgData;

enum
{
	GWM_CREATE = 1,
	GWM_DESTROY = 2,
	GWM_INPUT_FOCUS = 23,
	GBM_SELECTED = 0x4008,
	GLM_DOUBLE_CLICKED = 0x4015
};

WindowMsgHandledType ReplayMenuSystem( GameWindow *window, UnsignedInt msg,
														 WindowMsgData mData1, WindowMsgData mData2 )
{

	switch( msg )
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

			// if we're givin the opportunity to take the keyboard focus we must say we want it
			if( mData1 == true )
				*(Bool *)mData2 = true;

			return MSG_HANDLED;

		}
		case GLM_DOUBLE_CLICKED:
			{
				GameWindow *control = (GameWindow *)mData1;
				Int controlID = control->winGetWindowId();
				if( controlID == listboxReplayFilesID )
				{
					int rowSelected = mData2;

					if (rowSelected >= 0)
					{
						UnicodeString filename;
						filename = GetReplayFilenameFromListbox(listboxReplayFiles, rowSelected);

						AsciiString asciiFilename;
						asciiFilename.translate(filename);
						TheRecorder->playbackFile(asciiFilename);

						if(parentReplayMenu != 0)
						{
							parentReplayMenu->winHide(true);
						}
					}
				}
				break;
			}
		case GBM_SELECTED:
		{
			UnicodeString filename;
			GameWindow *control = (GameWindow *)mData1;
			Int controlID = control->winGetWindowId();

			if( controlID == buttonLoadID )
			{
				if(listboxReplayFiles)
				{
					Int selected;
					GadgetListBoxGetSelected( listboxReplayFiles,  &selected );
					if(selected < 0)
					{
						MessageBoxOk(TheGameText->fetch("GUI:NoFileSelected"),TheGameText->fetch("GUI:PleaseSelectAFile"), 0);
						break;
					}

					filename = GetReplayFilenameFromListbox(listboxReplayFiles, selected);

					AsciiString asciiFilename;
					asciiFilename.translate(filename);

					if(TheRecorder->testVersionPlayback(asciiFilename))
					{
						MessageBoxYesNo(TheGameText->fetch("GUI:OlderReplayVersionTitle"), TheGameText->fetch("GUI:OlderReplayVersion"),reallyLoadReplay ,0);
					}
					else
					{
						TheRecorder->playbackFile(asciiFilename);

						if(parentReplayMenu != 0)
						{
							parentReplayMenu->winHide(true);
						}
					}

				}
			}
			else if( controlID == buttonBackID )
			{

				// thou art directed to return to thy known solar system immediately!
				TheShell->pop();

			}
			else if( controlID == buttonDeleteID )
			{
				Int selected;
				GadgetListBoxGetSelected( listboxReplayFiles,  &selected );
				if(selected < 0)
				{
					MessageBoxOk(TheGameText->fetch("GUI:NoFileSelected"),TheGameText->fetch("GUI:PleaseSelectAFile"), 0);
					break;
				}
				filename = GetReplayFilenameFromListbox(listboxReplayFiles, selected);
				MessageBoxYesNo(TheGameText->fetch("GUI:DeleteFile"), TheGameText->fetch("GUI:AreYouSureDelete"), deleteReplayFlag, 0);
			}
			else if( controlID == buttonCopyID )
			{
				Int selected;
				GadgetListBoxGetSelected( listboxReplayFiles,  &selected );
				if(selected < 0)
				{
					MessageBoxOk(TheGameText->fetch("GUI:NoFileSelected"),TheGameText->fetch("GUI:PleaseSelectAFile"), 0);
					break;
				}
				filename = GetReplayFilenameFromListbox(listboxReplayFiles, selected);
				MessageBoxYesNo(TheGameText->fetch("GUI:CopyReplay"), TheGameText->fetch("GUI:AreYouSureCopy"), copyReplayFlag, 0);
			}
			break;
		}

		default:
			return MSG_IGNORED;
	}

	return MSG_HANDLED;
}
