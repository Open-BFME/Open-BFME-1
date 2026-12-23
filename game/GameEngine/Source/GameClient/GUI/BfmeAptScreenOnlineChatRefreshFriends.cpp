// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// ?Rva00533EA0@@YAXPAVGameWindow@@@Z
// Retail 0x00533EA0 (999 bytes) refills the OnlineChat friends list box from the buddy map. It
// notes which profiles were selected, adds the buddies again in sorted order, and selects the
// same profiles in their new rows. The three OnlineChat bodies that call it already use this
// address-derived name.
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#include <algorithm>
#include <map>
#include <set>
#include <vector>
#include "ascii_string.h"
#include "unicode_string.h"

inline UnicodeString::UnicodeString() : m_text(0) {}
inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->releaseBuffer();
}

class GameWindow;
int GadgetListBoxGetNumEntries( GameWindow *listbox );
void GadgetListBoxGetSelected( GameWindow *listbox, int *selection );
void *GadgetListBoxGetItemData( GameWindow *listbox, int row, int column );
int GadgetListBoxGetTopVisibleEntry( GameWindow *listbox );
void GadgetListBoxReset( GameWindow *listbox );
void GadgetListBoxSetSelected( GameWindow *listbox, const int *selection, int count );
void GadgetListBoxSetTopVisibleEntry( GameWindow *listbox, int row );

struct Rva00533EA0Buddy
{
	int m_profileID;
	AsciiString m_name;
	int m_unmodelled_08[ 2 ];
	int m_status;
};
typedef _STL::map<int, Rva00533EA0Buddy> BuddyMap;

template <int N> class SlotRun : public SlotRun<N - 1>
{
public:
	virtual void unused( char (*)[ N ] ) = 0;
};
template <> class SlotRun<0>
{
};

class GameSpyInfo : public SlotRun<21>
{
public:
	virtual BuddyMap *getBuddyMap() = 0;
};
extern GameSpyInfo *TheGameSpyInfo;

class GameWindowManager : public SlotRun<47>
{
public:
	virtual void winSetLoneWindow( GameWindow *window ) = 0;
};
extern GameWindowManager *TheWindowManager;

extern int GameSpyColor[];

// The comparison the sort driver at 0x005336D0 takes; a caller passes an empty object.
struct Q4Sort00533470
{
	bool operator()( int, int ) const;
};
void Rva005336D0( int *first, int *last, Q4Sort00533470 compare );
int Rva0052DC00AddFriend( GameWindow *listbox, int profileID, const AsciiString *name, int color );

void Rva00533EA0( GameWindow *listbox )
{
	if( !listbox || !TheGameSpyInfo )
		return;

	BuddyMap *buddies = TheGameSpyInfo->getBuddyMap();
	int entries = GadgetListBoxGetNumEntries( listbox );
	int *selected;
	GadgetListBoxGetSelected( listbox, (int *)&selected );

	_STL::set<int> selectedIDs;
	_STL::vector<int> newSelection;
	UnicodeString text;		// never used; retail constructs and destroys it
	int selectedCount = 0;
	_STL::vector<Rva00533EA0Buddy *> sorted;

	for( int i = 0; i < entries; ++i )
	{
		if( selected[ i ] < 0 )
			break;
		++selectedCount;
		AsciiString name;
		int profileID = (int)GadgetListBoxGetItemData( listbox, selected[ i ], 0 );
		selectedIDs.insert( profileID );
	}

	int top = GadgetListBoxGetTopVisibleEntry( listbox );
	GadgetListBoxReset( listbox );

	for( BuddyMap::iterator it = buddies->begin(); it != buddies->end(); ++it )
		sorted.push_back( &it->second );
	Rva005336D0( (int *)sorted.begin(), (int *)sorted.end(), Q4Sort00533470() );

	for( _STL::vector<Rva00533EA0Buddy *>::iterator buddy = sorted.begin(); buddy != sorted.end(); ++buddy )
	{
		Rva00533EA0Buddy *info = *buddy;
		int color = info->m_status ? 8 : 9;
		int row = Rva0052DC00AddFriend( listbox, info->m_profileID, &info->m_name, GameSpyColor[ color ] );
		if( selectedIDs.find( info->m_profileID ) != selectedIDs.end() )
			newSelection.push_back( row );
	}

	int count = newSelection.size();
	if( count )
	{
		_STL::sort( newSelection.begin(), newSelection.end() );
		int *rows = new int[ count ];
		int next = 0;
		for( _STL::vector<int>::iterator row = newSelection.begin(); row != newSelection.end(); ++row )
			rows[ next++ ] = *row;
		GadgetListBoxSetSelected( listbox, rows, count );
		delete[] rows;
	}
	if( count != selectedCount )
		TheWindowManager->winSetLoneWindow( 0 );
	GadgetListBoxSetTopVisibleEntry( listbox, top );
}
