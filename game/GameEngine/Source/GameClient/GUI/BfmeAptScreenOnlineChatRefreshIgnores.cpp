// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// ?Rva00534380@BfmeAptScreenOnlineChat@@QAEXXZ
// Retail 0x00534380 (1358 bytes) refills the OnlineChat ignore list box from the map of ignored
// profiles. It notes which profiles were selected, adds the ignored players again in sorted order
// (one colour for those the GameSpy slot at +0x50 knows, another for the rest), and selects the
// same profiles in their new rows. The friends list version is 0x00533EA0.
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#include <algorithm>
#include <map>
#include <vector>
#include "ascii_string.h"
#include "unicode_string.h"

inline UnicodeString::UnicodeString() : m_text(0) {}
inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->releaseBuffer();
}

// Retail calls the int find copy at ILT 0x0003D5AA (body 0x0052D210); the copy
// that owns the _STL::__find name is ILT 0x0000D89B.
extern void j_0003d5aa();
typedef int *(__cdecl *FindInt_LocalView)( int *, int *, const int &, const _STL::random_access_iterator_tag & );

class GameWindow;
int GadgetListBoxGetNumEntries( GameWindow *listbox );
void GadgetListBoxGetSelected( GameWindow *listbox, int *selection );
void *GadgetListBoxGetItemData( GameWindow *listbox, int row, int column );
int GadgetListBoxGetTopVisibleEntry( GameWindow *listbox );
void GadgetListBoxReset( GameWindow *listbox );
void GadgetListBoxSetSelected( GameWindow *listbox, const int *selection, int count );
void GadgetListBoxSetTopVisibleEntry( GameWindow *listbox, int row );

typedef _STL::map<int, AsciiString> IgnoreMap;

template <int N> class SlotRun : public SlotRun<N - 1>
{
public:
	virtual void unused( char (*)[ N ] ) = 0;
};
template <> class SlotRun<0>
{
};
template <int N> class SlotRunB : public SlotRunB<N - 1>
{
public:
	virtual void unusedB( char (*)[ N ] ) = 0;
};
template <> class SlotRunB<0> : public SlotRun<20>
{
public:
	virtual void *slot50( int profileID ) = 0;
};

class GameSpyInfo : public SlotRunB<55>
{
public:
	virtual IgnoreMap *slot130() = 0;
};
extern "C" GameSpyInfo *__identifier("?TheGameSpyInfo@@3PAVGameSpyInfoInterface@@A");
#define TheGameSpyInfo __identifier("?TheGameSpyInfo@@3PAVGameSpyInfoInterface@@A")

class GameWindowManager : public SlotRun<47>
{
public:
	virtual void winSetLoneWindow( GameWindow *window ) = 0;
};
extern GameWindowManager *TheWindowManager;

extern int GameSpyColor[];

// One list entry. The name is the one the pinned sort helpers at 0x00530050 and 0x00532080 use.
struct S4SortElem12_00532740
{
	S4SortElem12_00532740( bool flag, const AsciiString &name, int profileID )
		: m_flag( flag ), m_name( name ), m_profileID( profileID ) {}
	bool m_flag;
	AsciiString m_name;
	int m_profileID;
};
// The base class keeps an empty temporary from being zeroed, as with _STL::less.
struct S4Cmp00532740 : public _STL::binary_function<S4SortElem12_00532740, S4SortElem12_00532740, bool>
{
	bool operator()( const S4SortElem12_00532740 &, const S4SortElem12_00532740 & ) const;
};
// The two-argument _STL::sort, which gives each half its own comparison object.
static inline void sortEntries( S4SortElem12_00532740 *first, S4SortElem12_00532740 *last )
{
	if( first != last )
	{
		_STL::__introsort_loop( first, last, (S4SortElem12_00532740 *)0, _STL::__lg( last - first ) * 2, S4Cmp00532740() );
		_STL::__final_insertion_sort( first, last, S4Cmp00532740() );
	}
}
int Rva0052DC00AddFriend( GameWindow *listbox, int profileID, const AsciiString *name, int color );

class BfmeAptScreenOnlineChat
{
public:
	void Rva00534380( void );

private:
	unsigned char m_unmodelled000[ 0x48 ];
	GameWindow *m_ignoreList;
};

void BfmeAptScreenOnlineChat::Rva00534380( void )
{
	if( !m_ignoreList || !TheGameSpyInfo )
		return;

	IgnoreMap *ignored = TheGameSpyInfo->slot130();
	int entries = GadgetListBoxGetNumEntries( m_ignoreList );
	int *selected;
	GadgetListBoxGetSelected( m_ignoreList, (int *)&selected );

	_STL::vector<int> selectedIDs;
	_STL::vector<int> newSelection;
	UnicodeString text;		// never used; retail constructs and destroys it
	int selectedCount = 0;
	_STL::vector<S4SortElem12_00532740> sorted;

	for( int i = 0; i < entries; ++i )
	{
		if( selected[ i ] < 0 )
			break;
		++selectedCount;
		AsciiString name;
		int profileID = (int)GadgetListBoxGetItemData( m_ignoreList, selected[ i ], 0 );
		selectedIDs.push_back( profileID );
	}
	_STL::sort( selectedIDs.begin(), selectedIDs.end() );

	int top = GadgetListBoxGetTopVisibleEntry( m_ignoreList );
	GadgetListBoxReset( m_ignoreList );

	for( IgnoreMap::iterator it = ignored->begin(); it != ignored->end(); ++it )
	{
		int profileID = it->first;
		const AsciiString &name = it->second;
		S4SortElem12_00532740 entry( TheGameSpyInfo->slot50( profileID ) != 0, name, profileID );
		sorted.push_back( entry );
	}
	sortEntries( sorted.begin(), sorted.end() );

	for( _STL::vector<S4SortElem12_00532740>::iterator entry = sorted.begin(); entry != sorted.end(); ++entry )
	{
		int color = entry->m_flag ? 11 : 12;
		int row = Rva0052DC00AddFriend( m_ignoreList, entry->m_profileID, &entry->m_name, GameSpyColor[ color ] );
		_STL::vector<int>::iterator found = ((FindInt_LocalView)j_0003d5aa)( selectedIDs.begin(), selectedIDs.end(), entry->m_profileID, _STL::random_access_iterator_tag() );
		if( found != selectedIDs.end() )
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
		GadgetListBoxSetSelected( m_ignoreList, rows, count );
		delete[] rows;
	}
	if( count != selectedCount )
		TheWindowManager->winSetLoneWindow( 0 );
	GadgetListBoxSetTopVisibleEntry( m_ignoreList, top );
}
