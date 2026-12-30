// stlport
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// BFME widens WindowLayoutInfo with one scalar and two AsciiString members.

#include <list>

#include "../../../Include/Common/ScalarTypes.h"

class WindowLayout;
class GameWindow;

typedef void (*WindowLayoutInitFunc)(WindowLayout *, void *);
typedef void (*WindowLayoutUpdateFunc)(WindowLayout *, void *);
typedef void (*WindowLayoutShutdownFunc)(WindowLayout *, void *);

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

typedef std::list<GameWindow *> GameWindowList;

class WindowLayoutInfo
{
public:
	WindowLayoutInfo();

	UnsignedInt version;
	WindowLayoutInitFunc init;
	WindowLayoutUpdateFunc update;
	WindowLayoutShutdownFunc shutdown;
	void *_bfme_unk_10;
	AsciiString initNameString;
	AsciiString updateNameString;
	AsciiString shutdownNameString;
	AsciiString _bfme_unk_20;
	AsciiString _bfme_unk_24;
	GameWindowList windows;
};

WindowLayoutInfo::WindowLayoutInfo() :
	version(0),
	init(0),
	update(0),
	shutdown(0),
	_bfme_unk_10(0),
	initNameString(AsciiString::TheEmptyString),
	updateNameString(AsciiString::TheEmptyString),
	shutdownNameString(AsciiString::TheEmptyString)
{
	windows.clear();
}

// window_layout.h holds the file name in a class of its own; retail calls the
// string bodies for it.
class MatchedBodyView {};
extern "C" void __identifier( "?releaseBuffer@?$StringBase@D@@AAEXXZ" )() throw( ... );
extern "C" void __identifier( "?set@?$StringBase@D@@QAEXPBDH@Z" )() throw( ... );

class LayoutFilename
{
public:
	~LayoutFilename();
	void set( const char *text, int length );
};

// ??1LayoutFilename@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
LayoutFilename::~LayoutFilename()
{
	union { void ( *symbol )(); void ( MatchedBodyView::*member )(); } call;
	call.symbol = &__identifier( "?releaseBuffer@?$StringBase@D@@AAEXXZ" );
	( ( ( MatchedBodyView * )( void * )this )->*call.member )();
}

// ?set@LayoutFilename@@QAEXPBDH@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
void LayoutFilename::set( const char *text, int length )
{
	union { void ( *symbol )(); void ( MatchedBodyView::*member )( const char *, int ); } call;
	call.symbol = &__identifier( "?set@?$StringBase@D@@QAEXPBDH@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( text, length );
}

// Rva003631D0LivingWorldEntryFind.cpp has a string class of its own, too.
class Rva003631D0String
{
public:
	~Rva003631D0String();
};

// ??1Rva003631D0String@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
Rva003631D0String::~Rva003631D0String()
{
	union { void ( *symbol )(); void ( MatchedBodyView::*member )(); } call;
	call.symbol = &__identifier( "?releaseBuffer@?$StringBase@D@@AAEXXZ" );
	( ( ( MatchedBodyView * )( void * )this )->*call.member )();
}
