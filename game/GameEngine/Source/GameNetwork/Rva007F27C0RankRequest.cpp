// ?buildRva007F27C0@@YGXPAVRva007E8810Message@@PBDPBURva007F27C0User@@H@Z
// Evidence: targets/game/reverse/identity_evidence/007f27c0-rank-request.md
// cl: /GS
#include <stdio.h>

#include "../../Include/Common/ScalarTypes/Source/FeslInt64.h"

class Rva007E8AC0
{
public:
	void run();
};

class Rva007E8810Message
{
public:
	void addString( const char *key, const char *value );
	void addInt( const char *key, int value );
	void addInt64( const char *key, FeslInt64 value );

	char m_head[ 0x1C ];
	unsigned int m_category;
};

struct Rva007F27C0Stat
{
	int userType;
	const char *key;
	float value;
	const char *text;
};

struct Rva007F27C0UserHeader
{
	FeslInt64 owner;
	int ownerType;
	unsigned char field0C[ 4 ];
};

struct Rva007F27C0UserData
{
	int statCount;
	Rva007F27C0Stat *stats;
};

struct Rva007F27C0User
{
	Rva007F27C0UserHeader header;
	Rva007F27C0UserData data;
};

// Loader-zero transaction-name cell at VA 0x0130A690. This body's `mov edi,
// [0x0130A690]` at +0x19 (retail 0x007F27D9) is its only absolute reference in
// retail .text, so this file owns the definition. Same family as the cells
// V2FeslTxnRequests.cpp defines (g_Rva0130A63C, g_Rva0130A6CC, g_Rva0130A6E4,
// g_Rva0130A768) and as g_bfme0130A6A8, which the sibling rank serializer
// Rva007F2C10RankSerialize.cpp owns and reads in its own TU.
//
// The cell is BSS, not file-backed data: .data's virtual size is 0xB3000 but its
// raw size is 0x49000, and this VA is at offset 0x65690, so the loader zeroes it
// and the four bytes are 0 at runtime. Naming it here replaces the hard-coded
// image address link_debt charges this file for.
//
// It is deliberately a non-const, uninitialized global, the shape
// Rva007F2C10RankSerialize.cpp uses. A `const char * const` with a visible
// initializer is a const object, so /O2 folds the read to `push 0`; retail loads
// the cell with `mov edi,[abs]`. Non-const with external linkage cannot be folded
// because another TU may write it, which is what emits the load.
const char *g_Rva0130A690;

void __stdcall buildRva007F27C0( Rva007E8810Message *msg, const char *gsid,
	const Rva007F27C0User *users, int userCount )
{
	register Rva007E8810Message *message;
	register const char *txn;
	char name[ 0x40 ];
	char value[ 0x40 ];
	int i;

	message = msg;
	txn = g_Rva0130A690;
	((Rva007E8AC0 *)message)->run();
	message->m_category = 'rank';
	message->addString( "TXN", txn );
	message->addString( "gsid", gsid );
	for( i = 0; i < userCount; ++i )
	{
		const Rva007F27C0UserData *data = &users[ i ].data;
		Rva007F27C0UserHeader header = users[ i ].header;

		if( header.owner )
		{
			sprintf( name, "u.%d.o", i );
			message->addInt64( name, header.owner );
			sprintf( name, "u.%d.ot", i );
			message->addInt( name, header.ownerType );
		}

		{
			int j;
			for( j = 0; j < data->statCount; ++j )
			{
				sprintf( name, "u.%d.s.%d.ut", i, j );
				int userType = data->stats[ j ].userType;
				message->addInt( name, userType );
				sprintf( name, "u.%d.s.%d.k", i, j );
				message->addString( name, data->stats[ j ].key );
				sprintf( name, "u.%d.s.%d.v", i, j );
				sprintf( value, "%.4f", data->stats[ j ].value );
				message->addString( name, value );
				sprintf( name, "u.%d.s.%d.t", i, j );
				message->addString( name, data->stats[ j ].text );
			}
		}

		sprintf( name, "u.%d.s.[]", i );
		message->addInt( name, data->statCount );
	}
	message->addInt( "u.[]", userCount );
}
