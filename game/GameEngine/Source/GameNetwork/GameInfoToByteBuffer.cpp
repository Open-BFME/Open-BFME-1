// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// BFME's binary LAN game-info serializer, 0x0068E090 (1037 bytes).
//
// The name comes from Open BFME 2's GameInfoToByteBuffer (0x00447CA9 at
// e2e99959), which guided the body, and retail's thunk table confirms the full
// decorated name. The byte-true callers RequestGameAnnounce (0x00685FC0) and
// handleRequestGameInfo (0x0068B380) reach it through ILT 0x00041579.
//
// Zero Hour builds the same announcement as text (GameInfoToAsciiString in
// GameNetwork/GameInfo.cpp). BFME writes it into a bounded byte buffer: the
// portable map path, four network-order header fields, then one record per
// slot.
//
// Every field goes through one bounded block write: with a limit it is written
// only when it fits whole, and the cursor stays put when it does not. Retail
// has out-of-line copies of these writers at 0x0068D550 to 0x0068D6A0 and
// inlines all of them here.
//
// The GameInfo and GameSlot views carry only the offsets this body reads.
// Fields whose meaning no matched caller proves keep address-derived names.

#include "../../../Libraries/Source/string/StringBase.h"
#include "ascii_string.h"

extern "C" void * __cdecl memset( void *, int, unsigned int );
extern "C" void * __cdecl memcpy( void *, const void *, unsigned int );
#pragma intrinsic( memset, memcpy )

extern "C" __declspec(dllimport) int __stdcall ntohs( unsigned short netshort );
extern "C" __declspec(dllimport) unsigned long __stdcall htonl( unsigned long hostlong );

typedef int Int;
typedef bool Bool;
typedef unsigned int UnsignedInt;
typedef unsigned short WideChar;

enum { MAX_SLOTS = 8 };

enum SlotState
{
	SLOT_OPEN,
	SLOT_CLOSED,
	SLOT_EASY_AI,
	SLOT_MED_AI,
	SLOT_BRUTAL_AI,
	SLOT_PLAYER
};

// Shared empty wide string, VA 0x0107388C (data row in LANAPIRequestHasMap.cpp).
extern const unsigned short BFMEEmptyUnicodeString;

class UnicodeString : public StringBase<unsigned short>
{
public:
	UnicodeString( const WideChar *text, Int length )
		: StringBase<unsigned short>( text, length ) {}
	~UnicodeString() {}

	const WideChar *str( void ) const
	{
		return m_data ? (const WideChar *)((const char *)m_data + 8)
			: &BFMEEmptyUnicodeString;
	}
};

class GameSlot
{
public:
	Bool isHuman( void ) const;							///< 0x0061E580
	Bool isAI( void ) const;							///< 0x0061E5C0
	UnicodeString getName( void ) const;					///< 0x003879C0

	SlotState getState( void ) const { return m_state; }
	Bool isAccepted( void ) const { return m_isAccepted; }
	Bool hasMap( void ) const { return m_hasMap; }
	Int getColor( void ) const { return m_color; }
	Int getPlayerTemplate( void ) const { return m_playerTemplate; }
	Int getStartPos( void ) const { return m_startPos; }
	Int getTeamNumber( void ) const { return m_teamNumber; }
	Int getBfme38( void ) const { return m_bfme38; }

private:
	void *m_vptr;
	SlotState m_state;									///< +0x04
	Bool m_isAccepted;									///< +0x08
	Bool m_hasMap;										///< +0x09
	Bool m_isMuted;										///< +0x0A
	Int m_color;										///< +0x0C
	Int m_startPos;										///< +0x10
	Int m_playerTemplate;								///< +0x14
	Int m_teamNumber;									///< +0x18
	unsigned char m_gap1C[0x30 - 0x1C];

public:
	UnsignedInt m_ip;									///< +0x30
	unsigned short m_port;								///< +0x34

private:
	Int m_bfme38;										///< +0x38
};

class GameInfo
{
public:
	AsciiString getMap( void ) const;					///< 0x00098E70
	const GameSlot *getConstSlot( Int slotNum ) const;		///< 0x0061E900

	unsigned char m_gap00[0x40];
	UnsignedInt m_bfme40;								///< +0x40
	UnsignedInt m_bfme44;								///< +0x44
	Int m_bfme48;										///< +0x48
	UnsignedInt m_bfme4C;								///< +0x4C
};

AsciiString _Rva00621170MapPathHelperConcat( const AsciiString &input, Bool option );
char *rva68d730( char *cursor, char *text, char *limit );

static inline char *writeBlock( char *cursor, const void *data, unsigned int n, char *limit )
{
	if( limit != 0 )
	{
		if( cursor > limit )
			return cursor;

		if( cursor + n > limit )
			return cursor;
	}

	memcpy( cursor, data, n );
	return cursor + n;
}

static inline char *writeByte( char *cursor, char value, char *limit )
{
	return writeBlock( cursor, &value, sizeof( value ), limit );
}

// A template so that a 16-bit field is loaded as one and an Int field as an Int.
template <typename T>
static inline char *writeNetWord( char *cursor, T value, char *limit )
{
	unsigned short raw = ntohs( value );
	return writeBlock( cursor, &raw, sizeof( raw ), limit );
}

static inline char *writeNetLong( char *cursor, unsigned long value, char *limit )
{
	unsigned long raw = htonl( value );
	return writeBlock( cursor, &raw, sizeof( raw ), limit );
}

void GameInfoToByteBuffer( const GameInfo *game, unsigned char *buffer, UnsignedInt size )
{
	if( !buffer )
		return;

	memset( buffer, 0, size );
	if( !game )
		return;

	char *start = (char *)buffer;
	char *end = start + size;

	AsciiString mapName;
	mapName = _Rva00621170MapPathHelperConcat( game->getMap(), true );
	char *cursor = rva68d730( start, (char *)mapName.str(), end );

	cursor = writeNetWord( cursor, game->m_bfme48, end );
	cursor = writeNetLong( cursor, game->m_bfme40, end );
	cursor = writeNetLong( cursor, game->m_bfme44, end );
	cursor = writeNetLong( cursor, game->m_bfme4C, end );

	for( UnsignedInt i = 0; i < MAX_SLOTS; ++i )
	{
		const GameSlot *slot = game->getConstSlot( i );
		if( slot && slot->isHuman() )
		{
			cursor = writeByte( cursor, 'P', end );
			{
				UnicodeString name( slot->getName().str(), 12 );
				cursor = writeBlock( cursor, name.str(), 26, end );
			}
			cursor = writeNetLong( cursor, slot->m_ip, end );
			cursor = writeNetWord( cursor, slot->m_port, end );
			char flags = 0;
			flags |= slot->isAccepted() ? 1 : 0;
			flags |= ( slot->hasMap() ? 1 : 0 ) << 1;
			cursor = writeByte( cursor, flags, end );
			cursor = writeByte( cursor, slot->getColor(), end );
			cursor = writeByte( cursor, slot->getPlayerTemplate(), end );
			cursor = writeByte( cursor, slot->getStartPos(), end );
			cursor = writeByte( cursor, slot->getTeamNumber(), end );
			cursor = writeByte( cursor, slot->getBfme38(), end );
		}
		else if( slot && slot->isAI() )
		{
			char c;
			if( slot->getState() == SLOT_EASY_AI )
				c = 'E';
			else if( slot->getState() == SLOT_MED_AI )
				c = 'M';
			else
				c = 'H';
			cursor = writeByte( cursor, c, end );
			cursor = writeByte( cursor, slot->getColor(), end );
			cursor = writeByte( cursor, slot->getPlayerTemplate(), end );
			cursor = writeByte( cursor, slot->getStartPos(), end );
			cursor = writeByte( cursor, slot->getTeamNumber(), end );
		}
		else if( slot && slot->getState() == SLOT_OPEN )
		{
			cursor = writeByte( cursor, 'O', end );
		}
		else if( slot && slot->getState() == SLOT_CLOSED )
		{
			cursor = writeByte( cursor, 'C', end );
		}
		else
		{
			cursor = writeByte( cursor, 'X', end );
		}
	}
}
