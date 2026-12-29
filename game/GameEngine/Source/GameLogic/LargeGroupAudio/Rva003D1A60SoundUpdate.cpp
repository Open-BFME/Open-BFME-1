// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Per-frame update of the looping sounds of one large group audio map, retail
// 0x003D1A60 (1465 bytes).  The object holds four overlapping grids of cells
// (Rva003D2E00ElementCall::apply, 0x003D2B80, creates them).
//
//   1. A playing cell whose weight fell below the map's stop threshold gives up its
//      sound.
//   2. The best free neighbour of that cell takes the sound over; the other candidates
//      go into the changed set.  Without one the sound is stopped.
//   3. The changed cells are sorted, and each free one at or above the start threshold
//      starts a new sound.
//   4. Every playing cell moves its sound to its preferred position.
//
// The cell is seen elsewhere as Rva003CC890 (release, position update),
// Rva003CBA90 (neighbour slots) and LargeGroupAudioGridCell (preferred position).
#include <vector>
#include <algorithm>

typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;
typedef signed char SignedByte;

struct Coord3D;

#include "ascii_string.h"

class AudioEventRTS
{
public:
	AudioEventRTS( const AsciiString &name, const Coord3D *position, Int timeOfDay );
	AudioEventRTS( const AudioEventRTS &other );
	~AudioEventRTS();
	void setPlayingHandle( UnsignedInt handle );

	char m_head[0x0c];
	UnsignedInt m_playingHandle;
	char m_tail[0x60];
};

class DynamicAudioEventRTS
{ friend class Rva003D2E00ElementCall;
public:
	// ??0DynamicAudioEventRTS@@QAE@ABVAudioEventRTS@@@Z present-unmatched
	DynamicAudioEventRTS( const AudioEventRTS &event ) : m_event( event ) {}
protected:
	virtual ~DynamicAudioEventRTS();
public:

	AudioEventRTS m_event;
};

// The audio manager's vtable as far as this file uses it.
class Rva003D1A60Audio
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08();
	virtual void slot0c(); virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1c(); virtual void slot20();
	virtual void slot24(); virtual void slot28(); virtual void slot2c();
	virtual void slot30(); virtual void slot34(); virtual void slot38();
	virtual void slot3c(); virtual void slot40();
	virtual UnsignedInt addAudioEvent( const AudioEventRTS *event );
	virtual void slot48();
	virtual void removeAudioEvent( UnsignedInt handle );
};

class AudioManager;
extern AudioManager *TheAudio;

// Returned through a hidden pointer; the declared copy constructor makes it so.
struct Rva003CC940Point
{
	Rva003CC940Point( const Rva003CC940Point &other );

	float m_position[3];
};

class LargeGroupAudioGridCell
{
public:
	Rva003CC940Point getPreferredAudioPosition();
};

class Rva003CC890
{
public:
	void release();
	void updatePosition();
};

class Rva003CBA90
{
public:
	void *releaseSlots();
};

class Rva003CF370Cell
{
public:
	// ?repoint@Rva003CF370Cell@@QAEXPAXH@Z's body with the fade steps passed as a word
	// ?startSound@Rva003CF370Cell@@QAEXPAVDynamicAudioEventRTS@@G@Z present-unmatched
	__forceinline void startSound( DynamicAudioEventRTS *owned, UnsignedShort steps )
	{
		((Rva003CC890 *)this)->release();
		m_owned = owned;
		m_steps = steps;
		Rva003CF370Cell **slots = m_slot;
		if( slots[0] ) ++slots[0]->m_refCount;
		if( slots[1] ) ++slots[1]->m_refCount;
		if( slots[2] ) ++slots[2]->m_refCount;
		if( slots[3] ) ++slots[3]->m_refCount;
		if( slots[4] ) ++slots[4]->m_refCount;
		if( slots[5] ) ++slots[5]->m_refCount;
		if( slots[6] ) ++slots[6]->m_refCount;
		if( slots[7] ) ++slots[7]->m_refCount;
		++m_refCount;
	}

	// ?getNullCount@Rva003CF370Cell@@QBECXZ present-unmatched
	SignedByte getNullCount() const { return m_nullCount; }

	char m_lead[0x0c];
	DynamicAudioEventRTS *m_owned;
	Rva003CF370Cell *m_slot[8];			// neighbouring cells
	Int m_weight;
	Int m_steps;
	SignedByte m_refCount;			// sounds playing here or in a neighbour
	SignedByte m_nullCount;			// neighbours missing at the grid's edge
};

// The sort's three out-of-line parts, under their ledger names.  They order the cells
// heaviest first, and cells of equal weight by the number of missing neighbours.
struct Q3SortElem4;
struct Q3SortCompare {};
extern "C" void __cdecl __identifier( "??$__introsort_loop@PAHHHUQ4Sort003D15A0@@@_STL@@YAXPAH00HUQ4Sort003D15A0@@@Z" )( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, int, Q3SortCompare ) throw( ... );
void Gen003CEC30( Q3SortElem4 *first, Q3SortElem4 *last, Q3SortCompare compare );
extern "C" void __cdecl __identifier( "?Gen003CDC60@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z" )( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw( ... );

// STLport's __final_insertion_sort and sort over cell pointers.
template <class Iter, class Compare>
void finalSort( Iter first, Iter last, Compare compare )
{
	if( last - first > 16 )
	{
		Gen003CEC30( (Q3SortElem4 *)first, (Q3SortElem4 *)(first + 16), compare );
		__identifier( "?Gen003CDC60@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z" )( (Q3SortElem4 *)(first + 16), (Q3SortElem4 *)last, 0, compare );
	}
	else
		Gen003CEC30( (Q3SortElem4 *)first, (Q3SortElem4 *)last, compare );
}

template <class Iter, class Compare>
void sortCells( Iter first, Iter last, Compare compare )
{
	if( first != last )
	{
		__identifier( "??$__introsort_loop@PAHHHUQ4Sort003D15A0@@@_STL@@YAXPAH00HUQ4Sort003D15A0@@@Z" )( (Q3SortElem4 *)first, (Q3SortElem4 *)last, 0, _STL::__lg( last - first ) * 2, compare );
		finalSort( first, last, compare );
	}
}

struct Rva003CE2A0Less
{
	// ??RRva003CE2A0Less@@QBE_NPBVRva003CF370Cell@@0@Z present-unmatched
	bool operator()( const Rva003CF370Cell *a, const Rva003CF370Cell *b ) const { return a < b; }
};

// STLport's lower_bound body, retail 0x003CE2A0: called once and inlined once here.
struct Rva003CE2A0Search
{
	static Rva003CF370Cell **lowerBound( Rva003CF370Cell **first, Rva003CF370Cell **last,
		Rva003CF370Cell *const &value, Rva003CE2A0Less compare, int * );
};

inline Rva003CF370Cell **Rva003CE2A0Search::lowerBound( Rva003CF370Cell **first, Rva003CF370Cell **last,
	Rva003CF370Cell *const &value, Rva003CE2A0Less compare, int * )
{
	int length = last - first;
	int half;
	Rva003CF370Cell **middle;

	while( length > 0 )
	{
		half = length >> 1;
		middle = first;
		middle += half;
		if( compare( *middle, value ) )
		{
			first = middle;
			++first;
			length = length - half - 1;
		}
		else
			length = half;
	}
	return first;
}

struct Rva003CFF30Released
{
	DynamicAudioEventRTS *m_event;
	Rva003CF370Cell *m_cell;
};

// The overflow body behind push_back is shared with vector<int>, whose name the ledger
// uses, so cells are appended through that type.
typedef _STL::vector<Rva003CF370Cell *> CellVector;
typedef _STL::vector<Rva003CFF30Released> ReleasedVector;

struct Rva003D1A60Map
{
	char m_head[0x8c];
	Int m_startThreshold;
	Int m_stopThreshold;
	UnsignedShort m_handOffModeDuration;
};

class Rva003D2E00ElementCall
{
public:
	void processRva003D1A60();

private:
	// ?addChanged@Rva003D2E00ElementCall@@AAEXPAVRva003CF370Cell@@@Z present-unmatched
	void addChanged( Rva003CF370Cell *cell )
	{
		CellVector::iterator it = Rva003CE2A0Search::lowerBound( m_changed.begin(), m_changed.end(), cell, Rva003CE2A0Less(), (int *)0 );
		if( it == m_changed.end() || *it != cell )
			m_changed.insert( it, cell );
	}

	char m_keyMap[0x0c];
	AsciiString m_sound;
	void *m_grids[4];
	Rva003D1A60Map *m_map;
	CellVector m_playing;
	CellVector m_changed;			// kept sorted by address
};

void Rva003D2E00ElementCall::processRva003D1A60()
{
	Int startThreshold = m_map->m_startThreshold;
	Int stopThreshold = m_map->m_stopThreshold;

	if( !m_changed.empty() )
	{
		ReleasedVector pending;
		pending.reserve( m_changed.size() );

		CellVector::iterator it;
		for( it = m_changed.begin(); it != m_changed.end(); ++it )
		{
			if( (*it)->m_owned && (*it)->m_weight < stopThreshold )
			{
				Rva003CFF30Released released;
				released.m_event = (DynamicAudioEventRTS *)((Rva003CBA90 *)*it)->releaseSlots();
				released.m_cell = *it;
				pending.push_back( released );

				for( CellVector::iterator playing = m_playing.begin(); playing != m_playing.end(); ++playing )
				{
					if( *playing == *it )
					{
						m_playing.erase( playing );
						break;
					}
				}
			}
		}

		for( ReleasedVector::iterator release = pending.begin(); release != pending.end(); ++release )
		{
			Rva003CF370Cell *best = 0;
			for( Int i = 0; i < 8; ++i )
			{
				Rva003CF370Cell *candidate = release->m_cell->m_slot[i];
				if( candidate && candidate->m_weight >= startThreshold && candidate->m_refCount <= 0 )
				{
					if( best == 0 )
						best = candidate;
					else if( candidate->m_weight > best->m_weight ||
						(candidate->m_weight == best->m_weight && candidate->getNullCount() < best->getNullCount()) )
					{
						addChanged( best );
						best = candidate;
					}
					else
						addChanged( candidate );
				}
			}

			if( best )
			{
				best->startSound( release->m_event, m_map->m_handOffModeDuration );
				((_STL::vector<int> &)m_playing).push_back( (const int &)best );
			}
			else
			{
				UnsignedInt handle = release->m_event->m_event.m_playingHandle;
				((Rva003D1A60Audio *)TheAudio)->removeAudioEvent( handle );
				delete release->m_event;
			}
		}

		sortCells( m_changed.begin(), m_changed.end(), Q3SortCompare() );

		for( it = m_changed.begin(); it != m_changed.end(); ++it )
		{
			if( (*it)->m_weight < startThreshold )
				break;

			if( (*it)->m_refCount <= 0 )
			{
				Rva003CC940Point preferred = ((LargeGroupAudioGridCell *)*it)->getPreferredAudioPosition();
				DynamicAudioEventRTS *event = new DynamicAudioEventRTS( AudioEventRTS( m_sound, (const Coord3D *)&preferred, 0 ) );
				event->m_event.setPlayingHandle( ((Rva003D1A60Audio *)TheAudio)->addAudioEvent( &event->m_event ) );
				(*it)->startSound( event, 0 );
				((_STL::vector<int> &)m_playing).push_back( (const int &)*it );
			}
		}
		m_changed.clear();
	}

	for( CellVector::iterator it = m_playing.begin(); it != m_playing.end(); ++it )
		((Rva003CC890 *)*it)->updatePosition();
}
