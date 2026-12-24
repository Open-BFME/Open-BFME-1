// cl: /O2 /Ob2 /GR- /EHsc- /MD /DNDEBUG
// stlport
// Retail 0x00755A70, 416 bytes. Walks the sorted animation entries, joins
// neighbours that show the same animation at nearly the same frame, and hands
// each run to the render sharing pass at 0x00755170. Returns the run count.
// The recorded name is address-derived; no semantic owner is proven.
#include <math.h>
#include <vector>

#include "../../../../../../GameEngine/Include/Common/DrawableID.h"

class Drawable
{
public:
	DrawableID getID( void ) const;
};

class Rva00765AC0
{
public:
	unsigned char ready( void ) const;
};

class GameLODManager
{
public:
	char m_pad[ 0x170c ];
	int m_level;
};

extern GameLODManager *TheGameLODManager;

struct Q4Sort00751F50Record
{
	char pad00[ 8 ];
	Drawable *drawable;
	char pad0c[ 8 ];
	Rva00765AC0 *state;

	__declspec(noinline) bool compare( const Q4Sort00751F50Record &other, int *outLeft,
		int *outRight ) const;
};

// Same body as the verified one in Rva007527C0Comparator.cpp. Its visibility
// tells the compiler that the output slots don't escape.
inline bool Q4Sort00751F50Record::compare( const Q4Sort00751F50Record &other,
	int *outLeft, int *outRight ) const
{
	*outRight = 0;
	*outLeft = 0;
	if ( state == 0 )
		return false;
	else
	{
		if ( state != other.state )
			return false;

		int divisor = 3;
		if ( TheGameLODManager->m_level == 0 )
			divisor = 1;
		*outLeft = drawable->getID() % divisor;
		*outRight = other.drawable->getID() % divisor;
		return state->ready();
	}
}

struct Rva00755A70Lod
{
	bool allowed;
	char pad[ 3 ];
	int count1;
	int count2;
	float delta;
	int count3;
};

struct Rva00755A70Data
{
	char pad00[ 0x15c ];
	Rva00755A70Lod lod[ 3 ];
};

struct Rva00755A70Animation
{
	void *animation;
	float frame;
	char pad08[ 8 ];
	int mode;
	int direction;
	char tail[ 4 ];
};

struct Rva00755A70Drawable
{
	char pad[ 0x1f8 ];
	float scale;
};

struct Rva00755A70Module : Q4Sort00751F50Record
{
	char pad18[ 0xc4 ];
	Rva00755A70Animation animations[ 2 ];

	const Rva00755A70Drawable *getObject() const { return reinterpret_cast<const Rva00755A70Drawable *>( drawable ); }
};

struct Entry00755170
{
	Rva00755A70Data *data;
	Rva00755A70Module *module;
	int key;

	bool matches( const Entry00755170 &other, float tolerance ) const;
};

// The inlined copy of the matching-record test at 0x00752A20.
// ?matches@Entry00755170@@QBE_NABU1@M@Z absent-from-retail
__forceinline bool Entry00755170::matches( const Entry00755170 &other, float tolerance ) const
{
	if ( TheGameLODManager->m_level == 4 )
		return false;
	if ( data != other.data )
		return false;
	if ( key != other.key )
		return false;
	if ( module->getObject()->scale != other.module->getObject()->scale )
		return false;
	if ( module && other.module )
	{
		int left, right;
		if ( module->compare( *other.module, &left, &right ) )
			return left == right;
	}
	for ( int i = 0; i <= 1; ++i )
	{
		const Rva00755A70Animation &left = module->animations[ i ];
		const Rva00755A70Animation &right = other.module->animations[ i ];
		if ( left.animation != right.animation )
			return false;
		if ( left.animation )
		{
			if ( left.direction != right.direction )
				return false;
			if ( left.mode != right.mode )
				return false;
		}
	}
	if ( fabs( module->animations[ 0 ].frame - other.module->animations[ 0 ].frame ) > tolerance )
		return false;
	if ( module->animations[ 1 ].animation && fabs( module->animations[ 1 ].frame - other.module->animations[ 1 ].frame ) > tolerance )
		return false;
	return true;
}

static __forceinline int lodIndex()
{
	int index = TheGameLODManager->m_level - 1;
	if ( index < 0 )
		return 0;
	if ( index > 2 )
		return 2;
	return index;
}

class Synchronize00755170
{
public:
	void apply( Entry00755170 **first, Entry00755170 **last );
};

class Gen00754850
{
public:
	void handle();
};

class Gen007558B0
{
public:
	void sortAndPrune();
};

class Gen01304B64
{
public:
	int bfmeQuery();

	std::vector<Entry00755170 *> entries;
};

// ?bfmeQuery@Gen01304B64@@QAEHXZ
int Gen01304B64::bfmeQuery()
{
	int groups = 0;
	reinterpret_cast<Gen00754850 *>( this )->handle();
	reinterpret_cast<Gen007558B0 *>( this )->sortAndPrune();
	if ( entries.empty() )
		return 0;

	Entry00755170 **first = entries.begin(), **end = entries.end();
	Entry00755170 **entry = first;
	while ( entry != end )
	{
		++entry;
		if ( entry != end && ( *entry )->matches( **first, ( *entry )->data->lod[ lodIndex() ].delta ) )
			continue;
		reinterpret_cast<Synchronize00755170 *>( this )->apply( first, entry );
		++groups;
		first = entry;
	}
	return groups;
}
