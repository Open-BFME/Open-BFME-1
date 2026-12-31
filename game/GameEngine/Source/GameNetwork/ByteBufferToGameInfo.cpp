// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// ByteBufferToGameInfo, 0x0068EF70 (1881 bytes): reads the packet that
// GameInfoToByteBuffer (0x0068E090) writes back into a GameInfo.
//
// The name comes from Open BFME 2's ByteBufferToGameInfo (0x00448423 at
// e2e99959), which guided the body, and retail's thunk table confirms the full
// decorated name. The only caller is ParseGameOptionsString (0x00690490).
//
// Every reader returns the cursor it was given when the field does not fit, so
// a cursor that did not move, or that passed the limit, is a parse failure.
// The slots are decoded into a local array and copied to the game only when
// the whole packet is valid.
//
// m_NATBehavior follows Zero Hour's GameSlot order (address, port, NAT
// behavior). The setter at 0x0061E9C0 keeps an address-derived name.

#include "../../../Libraries/Source/string/StringBase.h"
#include "ascii_string.h"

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

class UnicodeString : public StringBase<unsigned short>
{
public:
	static const UnicodeString TheEmptyString;
	UnicodeString() : StringBase<unsigned short>() {}
	UnicodeString( const UnicodeString &other ) : StringBase<unsigned short>( other ) {}
	~UnicodeString() {}
};

struct GameSlotConnectInfo
{
	GameSlotConnectInfo() : ip( 0 ), port( 0 ) {}
	UnsignedInt ip;
	unsigned short port;
};

class GameSlot
{
public:
	GameSlot();
	GameSlot( const GameSlot & );
	~GameSlot();
	virtual void reset();
	void setState( SlotState state, UnicodeString name, const GameSlotConnectInfo *info );
	void unAccept();
	void setAccept() { m_isAccepted = true; }
	void setMapAvailability( Bool hasMap );
	void setPlayerTemplate( Int playerTemplate );
	void setColor( Int value ) { m_color = value; }
	void setStartPos( Int value ) { m_startPos = value; }
	void setTeamNumber( Int value ) { m_teamNumber = value; }
	void setNATBehavior( Int value ) { m_NATBehavior = value; }

	SlotState m_state;									///< +0x04
	Bool m_isAccepted;									///< +0x08
	Bool m_hasMap;										///< +0x09
	Bool m_isMuted;										///< +0x0A
	Int m_color;										///< +0x0C
	Int m_startPos;										///< +0x10
	Int m_playerTemplate;								///< +0x14
	Int m_teamNumber;									///< +0x18
	Int m_origColor;									///< +0x1C
	Int m_origStartPos;									///< +0x20
	Int m_origPlayerTemplate;							///< +0x24
	unsigned char m_gap28[0x30 - 0x28];
	GameSlotConnectInfo m_connectInfo;					///< +0x30
	Int m_NATBehavior;									///< +0x38
	unsigned char m_gap3C[0x44 - 0x3C];
};

extern "C" void __identifier( "?m@Gen_0061e9c0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?setOptimalExtrusionPadding@W3DVolumetricShadow@@IAEXM@Z" )() throw( ... );
class GameInfo
{
public:
	void setSlot( Int slot, GameSlot slotInfo );
	void setMap( AsciiString mapName );
	void setMapCRC( UnsignedInt mapCRC );
	void setMapSize( UnsignedInt mapSize );
	__forceinline void rva0061E9C0( Int value )
	{
		union { void (*symbol)(); void (GameInfo::*member)( Int ); } call;
		call.symbol = &__identifier( "?m@Gen_0061e9c0@@QAEXH@Z" );
		(this->*call.member)( value );
	}
	__forceinline void setSeed( UnsignedInt seed )
	{
		union { void (*symbol)(); void (GameInfo::*member)( UnsignedInt ); } call;
		call.symbol = &__identifier( "?setOptimalExtrusionPadding@W3DVolumetricShadow@@IAEXM@Z" );
		(this->*call.member)( seed );
	}
};

class MultiplayerSettings
{
public:
	Int getNumColors();
};

class PlayerTemplateStore
{
public:
	Int getPlayerTemplateCount() const;
};

extern MultiplayerSettings *TheMultiplayerSettings;
extern PlayerTemplateStore *ThePlayerTemplateStore;
AsciiString _Rva00621350GameInfoMapPath( const AsciiString &input, Bool option );

extern "C" unsigned char *readAsciiFieldFromBuffer( unsigned char *buffer, StringBase<char> *out, unsigned char *end );
extern "C" unsigned char *readByteFromBuffer( unsigned char *buffer, unsigned char *out, unsigned char *end );
extern "C" unsigned char *readByteFromBuffer_0068D9C0( unsigned char *buffer, unsigned char *out, unsigned char *end );
extern "C" unsigned char *readByteFromBuffer_0068D9F0( unsigned char *buffer, unsigned char *out, unsigned char *end );
unsigned char *rva68d830( unsigned char *buffer, unsigned short *out, unsigned char *end );
unsigned char *rva68d8e0( unsigned char *buffer, unsigned short *out, unsigned char *end );
char *rva68d7e0( char *buffer, char *out, unsigned int size, char *end );
const unsigned char *bfmeReadKM( const unsigned char *buffer, unsigned long *out, const unsigned char *end );
const unsigned char *bfmeReadKJ( const unsigned char *buffer, unsigned long *out, const unsigned char *end );

// Read one field, then check that the cursor moved and stayed inside the packet.
#define READ( call ) \
	{ \
		next = (unsigned char *)( call ); \
		if( next <= cursor ) \
			return false; \
		if( next > limit ) \
			return false; \
		cursor = next; \
	}

Bool ByteBufferToGameInfo( GameInfo *game, const unsigned char *data, UnsignedInt size )
{
	if( !game || !data )
		return false;
	UnsignedInt i;
	unsigned char *cursor = (unsigned char *)data;
	unsigned char *next = 0;
	unsigned char *limit = (unsigned char *)data + size;
	AsciiString map;
	READ( readAsciiFieldFromBuffer( cursor, &map, limit ) );
	map = _Rva00621350GameInfoMapPath( map, true );
	if( !map.getLength() )
		return false;
	short mask;
	unsigned long crc, mapSize, seed;
	READ( rva68d830( cursor, (unsigned short *)&mask, limit ) );
	READ( bfmeReadKM( cursor, &crc, limit ) );
	READ( bfmeReadKM( cursor, &mapSize, limit ) );
	READ( bfmeReadKJ( cursor, &seed, limit ) );
	GameSlot slots[ MAX_SLOTS ];

	for( i = 0; i < MAX_SLOTS; ++i )
	{
		GameSlot *slot = &slots[ i ];
		char state;
		READ( readByteFromBuffer( cursor, (unsigned char *)&state, limit ) );
		if( state == 'P' )
		{
			{
				UnicodeString name;
				WideChar text[ 13 ];
				READ( rva68d7e0( (char *)cursor, (char *)text, 26, (char *)limit ) );
				name.concat( text );
				if( !name.getLength() )
					return false;
				unsigned long ip;
				unsigned short port;
				READ( bfmeReadKM( cursor, &ip, limit ) );
				READ( rva68d8e0( cursor, &port, limit ) );
				GameSlotConnectInfo connect;
				connect.ip = ip;
				connect.port = port;
				slot->setState( SLOT_PLAYER, name, &connect );
			}
			unsigned char flags;
			READ( readByteFromBuffer_0068D9C0( cursor, &flags, limit ) );
			Bool accept = ( flags & 1 ) != 0;
			Bool hasMap = ( ( flags >> 1 ) & 1 ) != 0;
			if( accept )
				slot->setAccept();
			else
				slot->unAccept();
			if( hasMap )
				slot->setMapAvailability( true );
			else
				slot->setMapAvailability( false );
			char color, player, start, team, nat;
			READ( readByteFromBuffer_0068D9F0( cursor, (unsigned char *)&color, limit ) );
			if( color < -1 || color >= TheMultiplayerSettings->getNumColors() )
				return false;
			slot->setColor( color );
			READ( readByteFromBuffer_0068D9F0( cursor, (unsigned char *)&player, limit ) );
			if( player < -2 || player >= ThePlayerTemplateStore->getPlayerTemplateCount() )
				return false;
			slot->setPlayerTemplate( player );
			READ( readByteFromBuffer_0068D9F0( cursor, (unsigned char *)&start, limit ) );
			if( start < -1 || start >= MAX_SLOTS )
				return false;
			slot->setStartPos( start );
			READ( readByteFromBuffer_0068D9F0( cursor, (unsigned char *)&team, limit ) );
			if( team < -1 || team >= 4 )
				return false;
			slot->setTeamNumber( team );
			READ( readByteFromBuffer_0068D9F0( cursor, (unsigned char *)&nat, limit ) );
			Int natBehavior = nat;
			if( natBehavior < 0 || natBehavior > 128 )
				return false;
			slot->setNATBehavior( natBehavior );
		}
		else if( state == 'E' || state == 'M' || state == 'H' )
		{
			switch( state )
			{
				case 'E':
				{
					GameSlotConnectInfo connect;
					slot->setState( SLOT_EASY_AI, UnicodeString::TheEmptyString, &connect );
					break;
				}
				case 'M':
				{
					GameSlotConnectInfo connect;
					slot->setState( SLOT_MED_AI, UnicodeString::TheEmptyString, &connect );
					break;
				}
				case 'H':
				{
					GameSlotConnectInfo connect;
					slot->setState( SLOT_BRUTAL_AI, UnicodeString::TheEmptyString, &connect );
					break;
				}
				default:
					return false;
			}
			char color, player, start, team;
			READ( readByteFromBuffer_0068D9F0( cursor, (unsigned char *)&color, limit ) );
			slot->setColor( color );
			READ( readByteFromBuffer_0068D9F0( cursor, (unsigned char *)&player, limit ) );
			slot->setPlayerTemplate( player );
			READ( readByteFromBuffer_0068D9F0( cursor, (unsigned char *)&start, limit ) );
			slot->setStartPos( start );
			READ( readByteFromBuffer_0068D9F0( cursor, (unsigned char *)&team, limit ) );
			slot->setTeamNumber( team );
		}
		else if( state == 'O' )
		{
			GameSlotConnectInfo connect;
			slot->setState( SLOT_OPEN, UnicodeString::TheEmptyString, &connect );
		}
		else if( state == 'C' )
		{
			GameSlotConnectInfo connect;
			slot->setState( SLOT_CLOSED, UnicodeString::TheEmptyString, &connect );
		}
		else
			return false;
	}
	for( i = 0; i < MAX_SLOTS; ++i )
		game->setSlot( i, slots[ i ] );
	game->setMap( map );
	game->setMapCRC( crc );
	game->setMapSize( mapSize );
	Int mapMask = mask;
	game->rva0061E9C0( mapMask );
	game->setSeed( seed );
	return true;
}
