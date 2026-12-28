// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// ReplayMenuSystem, retail 0x004E0A70, 1,248 bytes.  The body follows Zero
// Hour's ReplayMenu.cpp; the cells are named as in ReplayMenuReallyLoadReplay.cpp.

#include "../../../../../Include/Common/ScalarTypes.h"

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
};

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

class Shell
{
public:
	void pop();
};

extern GameTextInterface *TheGameText;
extern RecorderClass *TheRecorder;
extern Shell *TheShell;

// ReplayMenu.cpp's file-local cells, at the retail globals this body reads.
// None has a recorded symbol, so each keeps its address.
extern GameWindow *g_Va012F4118;	// listboxReplayFiles
extern GameWindow *g_Va012F410C;	// parentReplayMenu
extern enum NameKeyType g_Va012F40F4;	// buttonLoadID
extern enum NameKeyType g_Va012F40F8;	// buttonBackID
extern enum NameKeyType g_Va012F40FC;	// listboxReplayFilesID
extern enum NameKeyType g_Va012F4100;	// buttonDeleteID
extern enum NameKeyType g_Va012F4104;	// buttonCopyID

#define listboxReplayFiles (g_Va012F4118)
#define parentReplayMenu (g_Va012F410C)
#define buttonLoadID (g_Va012F40F4)
#define buttonBackID (g_Va012F40F8)
#define listboxReplayFilesID (g_Va012F40FC)
#define buttonDeleteID (g_Va012F4100)
#define buttonCopyID (g_Va012F4104)

void GadgetListBoxGetSelected( GameWindow *listbox, Int *selected );
UnicodeString GetReplayFilenameFromListbox( GameWindow *listbox, Int index );
GameWindow *MessageBoxOk( UnicodeString title, UnicodeString message,
	void (*callback)( void ) );

GameWindow *MessageBoxYesNo( UnicodeString title, UnicodeString message,
	void (*yesCallback)( void ), void (*noCallback)( void ) );

void reallyLoadReplay( void );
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
