// cl:  /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /D_STLP_NO_EXCEPTIONS /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
#define BFME_ASCIISTRING_CSTR_CTOR_NOINLINE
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
// FILE: MainMenuUtils.cpp
// Author: Matthew D. Campbell, Sept 2002
// Description: GameSpy version check, patch download, etc utils
///////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#define ASCIISTRING_H
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include <fcntl.h>

//#include "Common/Registry.h"
#include "Common/UserPreferences.h"
#include "Common/Version.h"
#include "GameClient/GameText.h"
#include "GameClient/MessageBox.h"
#include "GameClient/Shell.h"
#include "GameLogic/ScriptEngine.h"

// ShellHooks.h declares the table `char *`; it is defined `const char *`
// (Scripts.cpp, DIR32 record ?TheShellHookNames@@3PAPBDA).
#define TheShellHookNames TheShellHookNamesZHDeclaration
#include "GameClient/ShellHooks.h"
#undef TheShellHookNames
extern const char *TheShellHookNames[];

#include "GameSpy/ghttp/ghttp.h"

#include "GameNetwork/DownloadManager.h"
#include "GameNetwork/GameSpy/BuddyThread.h"
#include "GameNetwork/GameSpy/MainMenuUtils.h"
#include "GameNetwork/GameSpy/PeerDefs.h"
#include "GameNetwork/GameSpy/PeerThread.h"

#include "WWDownload/Registry.h"
#include "WWDownload/URLBuilder.h"

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

///////////////////////////////////////////////////////////////////////////////////////

static Bool checkingForPatchBeforeGameSpy = FALSE;
Int checksLeftBeforeOnline = 0;
Int timeThroughOnline = 0; // used to avoid having old callbacks cause problems
// ?mustDownloadPatch@@3_NA
unsigned char mustDownloadPatch = FALSE;
// ?cantConnectBeforeOnline@@3_NA
unsigned char cantConnectBeforeOnline = FALSE;
std::list<QueuedDownload> queuedDownloads;

char *MOTDBuffer = NULL;
static char *configBuffer = NULL;
GameWindow *onlineCancelWindow = NULL;
unsigned char showOnlineShellFlag = FALSE;

static Bool s_asyncDNSThreadDone = TRUE;
static Bool s_asyncDNSThreadSucceeded = FALSE;
// ?s_asyncDNSLookupInProgress@@3_NA
unsigned char s_asyncDNSLookupInProgress = FALSE;
static HANDLE s_asyncDNSThreadHandle = NULL;

struct Rva012F49B4Thing
{
	char m_pad[0x259];
	Bool m_flagAt259;
};

class BfmeAptScreenMainMenu;
extern BfmeAptScreenMainMenu *g_rva012F49B4MainMenu;

class BfmeStartDownloadingLayout
{
public:
	virtual void runInit( void *userData = NULL );
	virtual ~BfmeStartDownloadingLayout();
	virtual void runUpdate( void *userData );
	virtual void runShutdown( void *userData );
	virtual void hide( Bool hide );
	virtual void bringForward( void );
};

class BfmeStartAsciiString;

class BfmeStartWindowManager
{
public:
	virtual void slot00( void );
	virtual void slot01( void );
	virtual void slot02( void );
	virtual void slot03( void );
	virtual void slot04( void );
	virtual void slot05( void );
	virtual void slot06( void );
	virtual void slot07( void );
	virtual void slot08( void );
	virtual void slot09( void );
	virtual void slot10( void );
	virtual void slot11( void );
	virtual void slot12( void );
	virtual void slot13( void );
	virtual void slot14( void );
	virtual void slot15( void );
	virtual void slot16( void );
	virtual void slot17( void );
	virtual void slot18( void );
	virtual void slot19( void );
	virtual void slot20( void );
	virtual void slot21( void );
	virtual void slot22( void );
	virtual void slot23( void );
	virtual void slot24( void );
	virtual void slot25( void );
	virtual void slot26( void );
	virtual BfmeStartDownloadingLayout *winCreateLayout( BfmeStartAsciiString layoutName );
};


class BfmeStartAsciiString : public AsciiString
{
public:
	BfmeStartAsciiString() {}
	using AsciiString::operator=;
	BfmeStartAsciiString( const char *text )
		: AsciiString( text ) {}
	BfmeStartAsciiString( const BfmeStartAsciiString &other )
		: AsciiString( other ) {}
	~BfmeStartAsciiString() {}
};

class BfmeErasedValue_00627200
{
public:
	BfmeErasedValue_00627200() {}
	~BfmeErasedValue_00627200();

	BfmeStartAsciiString server;
	BfmeStartAsciiString userName;
	BfmeStartAsciiString password;
	BfmeStartAsciiString file;
	BfmeStartAsciiString localFile;
	BfmeStartAsciiString regKey;
	Bool tryResume;
};

// The list copies the six strings and resume flag through 0x006270C0.
class Open2Rec6270C0 : public BfmeErasedValue_00627200
{
public:
	Open2Rec6270C0() {}
	Open2Rec6270C0( const Open2Rec6270C0 &other );
};

class BfmeStartNodeAllocAccess
{
public:
	static void deallocate( void *memory, unsigned int bytes );
};

template <typename T> class BfmeStartNodeAllocator
{
public:
	typedef T value_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef size_t size_type;

	template <typename U> struct rebind
	{
		typedef BfmeStartNodeAllocator<U> other;
	};

	BfmeStartNodeAllocator() {}

	pointer allocate( size_type count, const void * = NULL ) const
	{
		return (pointer)_STL::__node_alloc<true, 0>::allocate(
			count * sizeof(value_type));
	}

	void deallocate( pointer memory, size_type count ) const
	{
		BfmeStartNodeAllocAccess::deallocate(memory, count * sizeof(value_type));
	}

	void construct( pointer place, const value_type &value ) const
	{
		new (place) value_type(value);
	}

	void destroy( pointer place ) const
	{
		place->~value_type();
	}
};

namespace _STL
{
template <typename T, typename U>
inline BfmeStartNodeAllocator<U> &__stl_alloc_rebind(
	BfmeStartNodeAllocator<T> &allocator, const U *)
{
	return (BfmeStartNodeAllocator<U> &)allocator;
}
}

typedef std::list<Open2Rec6270C0,
	BfmeStartNodeAllocator<Open2Rec6270C0> > BfmeStartDownloadList;

class BfmeStartDownloadManager
{
public:
	void queueFileForDownload( BfmeStartAsciiString server,
		BfmeStartAsciiString username, BfmeStartAsciiString password,
		BfmeStartAsciiString file, BfmeStartAsciiString localfile,
		BfmeStartAsciiString regkey, Bool tryResume );
	long downloadNextQueuedFile( void );
};
enum {
	LOOKUP_INPROGRESS,
	LOOKUP_FAILED,
	LOOKUP_SUCCEEDED,
};

///////////////////////////////////////////////////////////////////////////////////////

void Rva0062EA60StartOnline( void );
extern volatile unsigned char g_rva012F7178PatchCheckLayoutActive;
void Rva004C5490( void );
void _bfme_showOnlineShell( void );
static void reallyStartPatchCheck( void );

///////////////////////////////////////////////////////////////////////////////////////

// someone has hit a button allowing downloads to start
void StartDownloadingPatches( void )
{
	BfmeStartDownloadList &downloadQueue =
		*(BfmeStartDownloadList *)&queuedDownloads;
	if (downloadQueue.empty())
	{
		Rva012F49B4Thing *state = reinterpret_cast<Rva012F49B4Thing * &>(g_rva012F49B4MainMenu);
		if (state)
			state->m_flagAt259 = FALSE;
		return;
	}

	BfmeStartDownloadingLayout *layout;
	layout = ((BfmeStartWindowManager *)TheWindowManager)->winCreateLayout(
		BfmeStartAsciiString( "Menus/DownloadMenu.wnd" ) );
	layout->runInit();
	layout->hide( FALSE );
	layout->bringForward();
	Rva012F49B4Thing *state = reinterpret_cast<Rva012F49B4Thing * &>(g_rva012F49B4MainMenu);
	if (state)
		state->m_flagAt259 = FALSE;
	DEBUG_ASSERTCRASH(TheDownloadManager, ("No download manager!"));
	if (TheDownloadManager == NULL)
		return;
	else
	{
		std::list<Open2Rec6270C0>::iterator it = downloadQueue.begin();
		while (it != downloadQueue.end())
		{
			Open2Rec6270C0 q = *it;
			((BfmeStartDownloadManager *)TheDownloadManager)->queueFileForDownload(
				q.server, q.userName, q.password,
				q.file, q.localFile, q.regKey, q.tryResume);
			downloadQueue.pop_front();
			it = downloadQueue.begin();
		}
		((BfmeStartDownloadManager *)TheDownloadManager)->downloadNextQueuedFile();
	}
}

///////////////////////////////////////////////////////////////////////////////////////

// Retail 0x0062E6B0, the "yes" callback of both patch message boxes. BFME does
// not download the patch here as Zero Hour does: it asks the engine to quit
// (GameEngine slot 0x34, as the download menu's successQuitCallback does) and
// leaves through exit().
struct BfmeStartOnlineEngineView
{
	virtual void slot00(); virtual void slot04(); virtual void slot08();
	virtual void slot0c(); virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1c(); virtual void slot20();
	virtual void slot24(); virtual void slot28(); virtual void slot2c();
	virtual void slot30();
	virtual void setQuitting( int quitting );
};
class GameEngine;
extern GameEngine *TheGameEngine;

void patchBeforeOnlineCallback( void )
{
	reinterpret_cast<BfmeStartOnlineEngineView *>(TheGameEngine)->setQuitting(1);
	exit(123456789);
}

class Gen00627270Owner { public: void cleanup(); };

// user doesn't want to patch before going online (retail 0x0062E8B0)
void noPatchBeforeOnlineCallback( void )
{
	reinterpret_cast<Gen00627270Owner *>(&queuedDownloads)->cleanup();
	if (!mustDownloadPatch && !cantConnectBeforeOnline)
		return Rva0062EA60StartOnline();
	Rva012F49B4Thing *state = reinterpret_cast<Rva012F49B4Thing * &>(g_rva012F49B4MainMenu);
	if (state)
		state->m_flagAt259 = FALSE;
}

///////////////////////////////////////////////////////////////////////////////////////

static Bool hasWriteAccess()
{
	const char* filename = "PatchAccessTest.txt";	

	remove(filename);

	int handle = _open( filename, _O_CREAT | _O_RDWR, _S_IREAD | _S_IWRITE);
	if (handle == -1)
	{
		return false;
	}

	_close(handle);
	remove(filename);
	
	unsigned int val;
	if (!GetUnsignedIntFromRegistry("", "Version", val))
	{
		return false;
	}

	if (!SetUnsignedIntInRegistry("", "Version", val))
	{
		return false;
	}

	return true;
}

///////////////////////////////////////////////////////////////////////////////////////

// BFME's Apt window manager (0x012F19E8), not the game's TheWindowManager (0x012F1B40).
class WindowManager { public: void bfme_hideBackground( bool hide ); };
extern WindowManager *g_rva012F19E8WindowManager;
class Rva0051D690 { public: void apply(); };

// BFME slot 0x28 of the text interface, slot 0xA0 of the script engine.
class StartOnlineGameText
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08();
	virtual void slot0c(); virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1c(); virtual void slot20();
	virtual void slot24();
	virtual UnicodeString fetch( const char *label, bool *exists = 0 );
};
class StartOnlineScriptEngine
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2c();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3c();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4c();
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5c();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual void slot6c();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7c();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8c();
	virtual void slot90();
	virtual void slot94();
	virtual void slot98();
	virtual void slot9c();
	virtual void signalUIInteract( const AsciiString &name );
};
#define BFME_FETCH(label) ((StartOnlineGameText *)TheGameText)->fetch(label)

// retail 0x0062EA60
void Rva0062EA60StartOnline( void )
{
	unsigned char hadCancel = g_rva012F7178PatchCheckLayoutActive;
	checkingForPatchBeforeGameSpy = FALSE;
	if (hadCancel)
	{
		Rva004C5490();
		g_rva012F7178PatchCheckLayoutActive = 0;
	}

	if (cantConnectBeforeOnline || queuedDownloads.size())
	{
		if (g_rva012F19E8WindowManager)
			g_rva012F19E8WindowManager->bfme_hideBackground(false);
		if (reinterpret_cast<Rva0051D690 * &>(g_rva012F49B4MainMenu))
			reinterpret_cast<Rva0051D690 * &>(g_rva012F49B4MainMenu)->apply();
		if (cantConnectBeforeOnline)
		{
			MessageBoxOk(BFME_FETCH("GUI:CannotConnectToServservTitle"),
				BFME_FETCH("GUI:CannotConnectToServserv"), noPatchBeforeOnlineCallback);
			return;
		}
	}

	if (queuedDownloads.size())
	{
		if (!hasWriteAccess())
			MessageBoxOk(BFME_FETCH("GUI:Error"),
				BFME_FETCH("GUI:MustHaveAdminRights"), noPatchBeforeOnlineCallback);
		else if (mustDownloadPatch)
			MessageBoxOkCancel(BFME_FETCH("GUI:PatchAvailable"),
				BFME_FETCH("GUI:MustPatchForOnline"), patchBeforeOnlineCallback,
				noPatchBeforeOnlineCallback);
		else
			MessageBoxYesNo(BFME_FETCH("GUI:PatchAvailable"),
				BFME_FETCH("GUI:CanPatchForOnline"), patchBeforeOnlineCallback,
				noPatchBeforeOnlineCallback);
		return;
	}

	{
		AsciiString hook(TheShellHookNames[SHELL_SCRIPT_HOOK_MAIN_MENU_ONLINE_SELECTED]);
		((StartOnlineScriptEngine *)TheScriptEngine)->signalUIInteract(hook);
	}
	SetUpGameSpy(MOTDBuffer, configBuffer);
	if (MOTDBuffer) { delete[] MOTDBuffer; MOTDBuffer = 0; }
	if (configBuffer) { delete[] configBuffer; configBuffer = 0; }
	if (showOnlineShellFlag)
		_bfme_showOnlineShell();
	else
		TheShell->push(AsciiString("Menus/GameSpyLoginProfile.wnd"), false);
}
#undef BFME_FETCH

///////////////////////////////////////////////////////////////////////////////////////

static void queuePatch(Bool mandatory, AsciiString downloadURL)
{
	QueuedDownload q;
	Bool success = TRUE;

	AsciiString connectionType;
	success &= downloadURL.nextToken(&connectionType, ":");

	AsciiString server;
	success &= downloadURL.nextToken(&server, ":/");

	AsciiString user;
	success &= downloadURL.nextToken(&user, ":@");

	AsciiString pass;
	success &= downloadURL.nextToken(&pass, "@/");

	AsciiString filePath;
	success &= downloadURL.nextToken(&filePath, "");

	if (!success && user.isNotEmpty())
	{
		// no user/pass combo - move the file into it's proper place
		filePath = user;
		user = ""; // LFeenanEA - Credentials removed as per Security requirements
		pass = "";
		success = TRUE;
	}

	AsciiString fileStr = filePath;
	const char *s = filePath.reverseFind('/');
	if (s)
		fileStr = s+1;
	AsciiString fileName = "patches\\";
	fileName.concat(fileStr);

	DEBUG_LOG(("download URL split: %d [%s] [%s] [%s] [%s] [%s] [%s]\n",
		success, connectionType.str(), server.str(), user.str(), pass.str(),
		filePath.str(), fileName.str()));

	if (!success)
		return;

	q.file = filePath;
	q.localFile = fileName;
	q.password = pass;
	q.regKey = "";
	q.server = server;
	q.tryResume = TRUE;
	q.userName = user;

	std::list<QueuedDownload>::iterator it = queuedDownloads.begin();
	while (it != queuedDownloads.end())
	{
		if (it->localFile == q.localFile)
			return; // don't add it if it exists already (because we can check multiple times)
		++it;
	}

	queuedDownloads.push_back(q);
}

///////////////////////////////////////////////////////////////////////////////////////

static GHTTPBool motdCallback( GHTTPRequest request, GHTTPResult result,
															char * buffer, int bufferLen, void * param )
{
	Int run = (Int)param;
	if (run != timeThroughOnline)
	{
		DEBUG_CRASH(("Old callback being called!"));
		return GHTTPTrue;
	}

	if (MOTDBuffer)
	{
		delete[] MOTDBuffer;
		MOTDBuffer = NULL;
	}

	MOTDBuffer = NEW char[bufferLen];
	memcpy(MOTDBuffer, buffer, bufferLen);
	MOTDBuffer[bufferLen-1] = 0;

	--checksLeftBeforeOnline;
	DEBUG_ASSERTCRASH(checksLeftBeforeOnline>=0, ("Too many callbacks"));
	if (onlineCancelWindow && !checksLeftBeforeOnline)
	{
		TheWindowManager->winDestroy(onlineCancelWindow);
		onlineCancelWindow = NULL;
	}

	DEBUG_LOG(("------- Got MOTD before going online -------\n"));
	DEBUG_LOG(("%s\n", (MOTDBuffer)?MOTDBuffer:""));
	DEBUG_LOG(("--------------------------------------------\n"));

	if (!checksLeftBeforeOnline)
		Rva0062EA60StartOnline();

	return GHTTPTrue;
}

///////////////////////////////////////////////////////////////////////////////////////

static GHTTPBool configCallback( GHTTPRequest request, GHTTPResult result,
																char * buffer, int bufferLen, void * param )
{
	Int run = (Int)param;
	if (run != timeThroughOnline)
	{
		DEBUG_CRASH(("Old callback being called!"));
		return GHTTPTrue;
	}

	if (configBuffer)
	{
		delete[] configBuffer;
		configBuffer = NULL;
	}

	if (result != GHTTPSuccess || bufferLen < 100)
	{
		if (!checkingForPatchBeforeGameSpy)
			return GHTTPTrue;
		--checksLeftBeforeOnline;
		if (onlineCancelWindow && !checksLeftBeforeOnline)
		{
			TheWindowManager->winDestroy(onlineCancelWindow);
			onlineCancelWindow = NULL;
		}
		cantConnectBeforeOnline = TRUE;
		if (!checksLeftBeforeOnline)
		{
			Rva0062EA60StartOnline();
		}
		return GHTTPTrue;
	}

	configBuffer = NEW char[bufferLen];
	memcpy(configBuffer, buffer, bufferLen);
	configBuffer[bufferLen-1] = 0;

	AsciiString fname;
	fname.format("%sGeneralsOnline\\Config.txt", TheGlobalData->getPath_UserData().str());
	FILE *fp = fopen(fname.str(), "wb");
	if (fp)
	{
		fwrite(configBuffer, bufferLen, 1, fp);
		fclose(fp);
	}

	--checksLeftBeforeOnline;
	DEBUG_ASSERTCRASH(checksLeftBeforeOnline>=0, ("Too many callbacks"));
	if (onlineCancelWindow && !checksLeftBeforeOnline)
	{
		TheWindowManager->winDestroy(onlineCancelWindow);
		onlineCancelWindow = NULL;
	}

	DEBUG_LOG(("Got Config before going online\n"));

	if (!checksLeftBeforeOnline)
		Rva0062EA60StartOnline();

	return GHTTPTrue;
}

///////////////////////////////////////////////////////////////////////////////////////

static GHTTPBool configHeadCallback( GHTTPRequest request, GHTTPResult result,
																		char * buffer, int bufferLen, void * param )
{
	Int run = (Int)param;
	if (run != timeThroughOnline)
	{
		DEBUG_CRASH(("Old callback being called!"));
		return GHTTPTrue;
	}

	DEBUG_LOG(("HTTP head resp: res=%d, len=%d, buf=[%s]\n", result, bufferLen, buffer));

	if (result == GHTTPSuccess)
	{
		DEBUG_LOG(("Headers are [%s]\n", ghttpGetHeaders( request )));

		AsciiString headers(ghttpGetHeaders( request ));
		AsciiString line;
		while (headers.nextToken(&line, "\n\r"))
		{
			AsciiString key, val;
			line.nextToken(&key, ": ");
			line.nextToken(&val, ": \r\n");

			if (key.compare("Content-Length") == 0 && val.isNotEmpty())
			{
				Int serverLen = atoi(val.str());
				Int fileLen = 0;
				AsciiString fname;
				fname.format("%sGeneralsOnline\\Config.txt", TheGlobalData->getPath_UserData().str());
				FILE *fp = fopen(fname.str(), "rb");
				if (fp)
				{
					fseek(fp, 0, SEEK_END);
					fileLen = ftell(fp);
					fclose(fp);
				}

				if (serverLen == fileLen)
				{
					// we don't need to download the MOTD again
					--checksLeftBeforeOnline;
					DEBUG_ASSERTCRASH(checksLeftBeforeOnline>=0, ("Too many callbacks"));
					if (onlineCancelWindow && !checksLeftBeforeOnline)
					{
						TheWindowManager->winDestroy(onlineCancelWindow);
						onlineCancelWindow = NULL;
					}

					if (configBuffer)
					{
						delete[] configBuffer;
						configBuffer = NULL;
					}

					AsciiString fname;
					fname.format("%sGeneralsOnline\\Config.txt", TheGlobalData->getPath_UserData().str());
					FILE *fp = fopen(fname.str(), "rb");
					if (fp)
					{
						configBuffer = NEW char[fileLen];
						fread(configBuffer, fileLen, 1, fp);
						configBuffer[fileLen-1] = 0;
						fclose(fp);

						DEBUG_LOG(("Got Config before going online\n"));

						if (!checksLeftBeforeOnline)
							Rva0062EA60StartOnline();

						return GHTTPTrue;
					}
				}
			}
		}
	}

	// we need to download the MOTD again
	std::string gameURL, mapURL;
	std::string configURL, motdURL;
	FormatURLFromRegistry(gameURL, mapURL, configURL, motdURL);
	ghttpGet( configURL.c_str(), GHTTPFalse, configCallback, param );

	return GHTTPTrue;
}

///////////////////////////////////////////////////////////////////////////////////////

static GHTTPBool gamePatchCheckCallback( GHTTPRequest request, GHTTPResult result, char * buffer, int bufferLen, void * param )
{
	Int run = (Int)param;
	if (run != timeThroughOnline)
	{
		DEBUG_CRASH(("Old callback being called!"));
		return GHTTPTrue;
	}

	--checksLeftBeforeOnline;
	DEBUG_ASSERTCRASH(checksLeftBeforeOnline>=0, ("Too many callbacks"));

	DEBUG_LOG(("Result=%d, buffer=[%s], len=%d\n", result, buffer, bufferLen));
	if (result != GHTTPSuccess)
	{
		if (!checkingForPatchBeforeGameSpy)
			return GHTTPTrue;
		cantConnectBeforeOnline = TRUE;
		if (!checksLeftBeforeOnline)
		{
			Rva0062EA60StartOnline();
		}
		return GHTTPTrue;
	}

	AsciiString message = buffer;
	AsciiString line;
	while (message.nextToken(&line, "\r\n"))
	{
		AsciiString type, req, url;
		Bool ok = TRUE;
		ok &= line.nextToken(&type, " ");
		ok &= line.nextToken(&req, " ");
		ok &= line.nextToken(&url, " ");
		if (ok && type == "patch")
		{
			DEBUG_LOG(("Saw a patch: %d/[%s]\n", atoi(req.str()), url.str()));
			queuePatch( atoi(req.str()), url );
			if (atoi(req.str()))
			{
				mustDownloadPatch = TRUE;
			}
		}
		else if (ok && type == "server")
		{
		}
	}

	if (!checksLeftBeforeOnline)
	{
		Rva0062EA60StartOnline();
	}

	return GHTTPTrue;
}

///////////////////////////////////////////////////////////////////////////////////////

void CancelPatchCheckCallbackAndReopenDropdown( void )
{
	HandleCanceledDownload();
	CancelPatchCheckCallback();
}

// CancelPatchCheckCallback is supplied by CancelPatchCheckCallback_BFME.cpp.

///////////////////////////////////////////////////////////////////////////////////////

static GHTTPBool overallStatsCallback( GHTTPRequest request, GHTTPResult result, char * buffer, int bufferLen, void * param )
{
	DEBUG_LOG(("overallStatsCallback() - Result=%d, len=%d\n", result, bufferLen));
	if (result != GHTTPSuccess)
	{
		return GHTTPTrue;
	}

	HandleOverallStats( buffer, bufferLen );
	return GHTTPTrue;
}

///////////////////////////////////////////////////////////////////////////////////////

static GHTTPBool numPlayersOnlineCallback( GHTTPRequest request, GHTTPResult result, char * buffer, int bufferLen, void * param )
{
	DEBUG_LOG(("numPlayersOnlineCallback() - Result=%d, buffer=[%s], len=%d\n", result, buffer, bufferLen));
	if (result != GHTTPSuccess)
	{
		return GHTTPTrue;
	}

	AsciiString message = buffer;
	message.StringBase<char>::trim();
	const char *s = message.reverseFind('\\');
	if (!s)
	{
		return GHTTPTrue;
	}

	if (*s == '\\')
		++s;

	DEBUG_LOG(("Message was '%s', trimmed to '%s'=%d\n", buffer, s, atoi(s)));
	HandleNumPlayersOnline(atoi(s));

	return GHTTPTrue;
}

///////////////////////////////////////////////////////////////////////////////////////

void CheckOverallStats( void )
{
	ghttpGet("http://gamestats.gamespy.com/ccgenzh/display.html",
		GHTTPFalse, overallStatsCallback, NULL);
}

///////////////////////////////////////////////////////////////////////////////////////

void CheckNumPlayersOnline( void )
{
	ghttpGet("http://launch.gamespyarcade.com/software/launch/arcadecount2.dll?svcname=ccgenzh",
		GHTTPFalse, numPlayersOnlineCallback, NULL);
}

///////////////////////////////////////////////////////////////////////////////////////

DWORD WINAPI asyncGethostbynameThreadFunc( void * szName )
{
	HOSTENT *he = gethostbyname( (const char *)szName );

	if (he)
	{
		s_asyncDNSThreadSucceeded = TRUE;
	}
	else
	{
		s_asyncDNSThreadSucceeded = FALSE;
	}

	s_asyncDNSThreadDone = TRUE;
	return 0;
}

///////////////////////////////////////////////////////////////////////////////////////

int asyncGethostbyname(char * szName)
{
	static int            stat = 0;
	static unsigned long  threadid;

	if( stat == 0 )
	{
		/* Kick off gethostname thread */
		s_asyncDNSThreadDone = FALSE;
		s_asyncDNSThreadHandle = CreateThread( NULL, 0, asyncGethostbynameThreadFunc, szName, 0, &threadid );

		if( s_asyncDNSThreadHandle == NULL )
		{
			return( LOOKUP_FAILED );
		}
		stat = 1;
	}
	if( !s_asyncDNSThreadDone )
	{
		while( !s_asyncDNSThreadDone )
		{
			Sleep(5);
		}
	}

	if (stat == 1 && s_asyncDNSThreadDone)
	{
		/* Thread finished */
		stat = 0;
		s_asyncDNSLookupInProgress = FALSE;
		s_asyncDNSThreadHandle = NULL;
		return( (s_asyncDNSThreadSucceeded)?LOOKUP_SUCCEEDED:LOOKUP_FAILED );
	}

	return( LOOKUP_INPROGRESS );
}

///////////////////////////////////////////////////////////////////////////////////////

// GameSpy's HTTP SDK has had at least 1 crash bug, so we're going to just bail and
// never try again if they crash us.  We won't be able to get back online again (we'll
// time out) but at least we'll live.
// External symbol: ?isHttpOk@@3_NA
Bool isHttpOk = TRUE;

// HTTPThinkWrapper is supplied by the retail-matched HTTPThinkWrapperBFME.cpp.

///////////////////////////////////////////////////////////////////////////////////////

void StopAsyncDNSCheck( void )
{
	if (s_asyncDNSThreadHandle)
	{
#ifdef DEBUG_CRASHING
		Int res =
#endif
			TerminateThread(s_asyncDNSThreadHandle,0);
		DEBUG_ASSERTCRASH(res, ("Could not terminate the Async DNS Lookup thread!"));	// Thread still not killed!
	}
	s_asyncDNSThreadHandle = NULL;
	s_asyncDNSLookupInProgress = FALSE;
}

///////////////////////////////////////////////////////////////////////////////////////

void StartPatchCheck( void )
{
	checkingForPatchBeforeGameSpy = TRUE;
	cantConnectBeforeOnline = FALSE;
	timeThroughOnline++;
	checksLeftBeforeOnline = 0;

	onlineCancelWindow = MessageBoxCancel(TheGameText->fetch("GUI:CheckingForPatches"),
		TheGameText->fetch("GUI:CheckingForPatches"), CancelPatchCheckCallbackAndReopenDropdown);

	s_asyncDNSLookupInProgress = TRUE;
	Int ret = asyncGethostbyname("servserv.generals.ea.com");
	switch(ret)
	{
	case LOOKUP_FAILED:
		cantConnectBeforeOnline = TRUE;
		Rva0062EA60StartOnline();
		break;
	case LOOKUP_SUCCEEDED:
		reallyStartPatchCheck();
		break;
	}
}

///////////////////////////////////////////////////////////////////////////////////////

static void reallyStartPatchCheck( void )
{
	checksLeftBeforeOnline = 4;

	std::string gameURL, mapURL;
	std::string configURL, motdURL;

	FormatURLFromRegistry(gameURL, mapURL, configURL, motdURL);

	std::string proxy;
	if (GetStringFromRegistry("", "Proxy", proxy))
	{
		if (!proxy.empty())
		{
			ghttpSetProxy(proxy.c_str());
		}
	}

	// check for a patch first
	DEBUG_LOG(("Game patch check: [%s]\n", gameURL.c_str()));
	DEBUG_LOG(("Map patch check: [%s]\n", mapURL.c_str()));
	DEBUG_LOG(("Config: [%s]\n", configURL.c_str()));
	DEBUG_LOG(("MOTD: [%s]\n", motdURL.c_str()));
	ghttpGet(gameURL.c_str(), GHTTPFalse, gamePatchCheckCallback, (void *)timeThroughOnline);
	ghttpGet(mapURL.c_str(), GHTTPFalse, gamePatchCheckCallback, (void *)timeThroughOnline);
	ghttpHead(configURL.c_str(), GHTTPFalse, configHeadCallback, (void *)timeThroughOnline);
	ghttpGet(motdURL.c_str(), GHTTPFalse, motdCallback, (void *)timeThroughOnline);
	
	// check total game stats
	CheckOverallStats();

	// check the users online
	CheckNumPlayersOnline();
}

///////////////////////////////////////////////////////////////////////////////////////

template<typename T> inline bool StringBase<T>::isEmpty() const { return !m_data || !m_data->length; }
#include <string.h>
#pragma intrinsic(strlen)
// ?patchSet@@YAXAAVAsciiString@@PBD@Z absent-from-retail
static __forceinline void patchSet(AsciiString &string, const char *value)
{
 static_cast<StringBase<char> &>(string).set(value, value ? strlen(value) : 0);
}
// ?patchReverseFind@@YAPBDABVAsciiString@@D@Z absent-from-retail
static __forceinline const char *patchReverseFind(const AsciiString &string, char value)
{
 const char *start = string.str();
 const char *end = start + string.getLength();
 while (end != start) {
  --end;
  if (*end == value) return end;
 }
 return 0;
}

// Open BFME 2: Code/GameEngine/Source/GameNetwork/GameSpy/MainMenuUtils.cpp.
static void Rva0062FA20(int mandatory,AsciiString downloadURL){
 Open2Rec6270C0 q;bool success=true;
 AsciiString connectionType;success &= downloadURL.nextToken(&connectionType,":");
 AsciiString server;success &= downloadURL.nextToken(&server,":/");
 AsciiString user;success &= downloadURL.nextToken(&user,":@");
 AsciiString pass;success &= downloadURL.nextToken(&pass,"@/");
 AsciiString filePath;success &= downloadURL.nextToken(&filePath,"");
 if(!success && !user.isEmpty()){filePath=user;patchSet(user,"anonymous");patchSet(pass,"ccgenerals");success=true;}
 AsciiString fileStr=filePath;const char *slash=patchReverseFind(filePath, '/');if(slash)patchSet(fileStr,slash+1);
 AsciiString fileName="patches\\";static_cast<StringBase<char> &>(fileName).concat(fileStr.str(), fileStr.getLength());
 if(!success)return;
 q.file=filePath;q.localFile=fileName;q.password=pass;patchSet(q.regKey,"");q.server=server;q.tryResume=true;q.userName=user;
 BfmeStartDownloadList &queue = *(BfmeStartDownloadList *)&queuedDownloads;
 BfmeStartDownloadList::iterator it=queue.begin();
 while(it!=queue.end()){if(it->localFile.compare(q.localFile)==0)return;++it;}
 queue.push_back(q);
}


void Rva0062EA60StartOnline();
// Open BFME 2: Code/GameEngine/Source/GameNetwork/GameSpy/MainMenuUtils.cpp.
int Rva0062FE40(int request, int status, char *buffer, int bytes, int stamp, int run)
{
 if(run!=timeThroughOnline) return 1;
 --checksLeftBeforeOnline;
 if(status!=0) {
  if(checkingForPatchBeforeGameSpy) {
   cantConnectBeforeOnline=1;
   if(!checksLeftBeforeOnline) Rva0062EA60StartOnline();
  }
  return 1;
 }
 {
  AsciiString message(buffer), line;
  while(message.nextToken(&line,"\r\n")) {
   AsciiString type, requirement, url;
   bool ok=true;
   ok &= line.nextToken(&type," ");
   ok &= line.nextToken(&requirement," ");
   ok &= line.nextToken(&url," ");
   if(ok && type.compare("patch")==0) {
    Rva0062FA20(atoi(requirement.str()),url);
    if(atoi(requirement.str())) mustDownloadPatch=1;
   }
  }
  if(!checksLeftBeforeOnline) Rva0062EA60StartOnline();
 }
 return 1;
}
