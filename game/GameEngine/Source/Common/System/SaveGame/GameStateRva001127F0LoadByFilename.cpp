// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Retail 0x001127F0, 254 bytes through the int3 run at +0xFE; Ghidra split it
// at the success arm (+0xAE).  It resolves the leaf name to its path in the
// save directory, fills an AvailableGameInfo (ZH layout: filename, a 0x30-byte
// SaveGameInfo, next/prev) from that file, and loads it by value through the
// loadGame body behind ILT 0x00016716; 1 when the file yields no save info.
// Nothing calls it directly, so the method keeps the address.
//
// Retail opens no EH state between the filename and the SaveGameInfo
// constructor, which a throw() constructor reproduces, and zeroes next/prev
// only after the filename is assigned.  The loadGame call is spelled through
// the name pinned on that ILT; the ledger's GameState::loadGame row sits at a
// different address (0x001109CF).

#include "ascii_string.h"

#include "../../../../Include/Common/ScalarTypes.h"


#include "../../../../Include/Common/Enums/SaveCode.h"

class SaveGameInfo
{
public:
	SaveGameInfo() throw();
	~SaveGameInfo();
private:
	char m_unmodelled00[ 0x30 ];
};

struct AvailableGameInfo
{
	AvailableGameInfo() {}
	AvailableGameInfo( const AvailableGameInfo &that );
	~AvailableGameInfo();

	AsciiString filename;
	SaveGameInfo saveGameInfo;
	AvailableGameInfo *next;
	AvailableGameInfo *prev;
};

class BfmePopupSaveGameState
{
public:
	SaveCode loadGame( AvailableGameInfo gameInfo );
};
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?loadGame@GameState@@QAE?AW4SaveCode@@UAvailableGameInfo@@@Z")() throw(...);
typedef SaveCode (BfmePopupSaveGameState::*LoadGameBodyFn)(AvailableGameInfo);
static __forceinline LoadGameBodyFn loadGameBody()
{
	union { void (*symbol)(); LoadGameBodyFn member; } body;
	body.symbol = &__identifier("?loadGame@GameState@@QAE?AW4SaveCode@@UAvailableGameInfo@@@Z");
	return body.member;
}

class GameState
{
public:
	AsciiString getFilePathInSaveDirectory( const AsciiString &leaf ) const;
	Bool getSaveGameInfoFromFile( AsciiString filename, SaveGameInfo *saveGameInfo );
	SaveCode rva001127F0( const AsciiString &filename );
};

SaveCode GameState::rva001127F0( const AsciiString &filename )
{
	AsciiString filepath = getFilePathInSaveDirectory( filename );
	AvailableGameInfo info;
	info.filename = filename;
	info.next = 0;
	info.prev = 0;
	if( getSaveGameInfoFromFile( filepath, &info.saveGameInfo ) == false )
		return SC_NO_FILE_AVAILABLE;

	return (( (BfmePopupSaveGameState *)this )->*loadGameBody())( info );
}
