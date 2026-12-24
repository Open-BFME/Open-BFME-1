// cl: /DBFME_STLP_NODE_ALLOC /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stlp_nodealloc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Include
// stlport
// WaypointMap::update: copies the initial camera position and the player start
// spots of the loaded map into this waypoint map.
#include <map>
#include <algorithm>
#include "ascii_string.h"
#include "Lib/Coord3D.h"

typedef int Int;

enum NameKeyType;

class StaticNameKey
{
public:
	NameKeyType key() const;
	operator NameKeyType() const { return key(); }
};

class NameKeyGenerator
{
public:
	AsciiString keyToName(NameKeyType key);
};

class WaypointMap : public _STL::map<AsciiString, Coord3D>
{
public:
	void update();
	Int m_numStartSpots;
};

// The ledger's names for the map operator[] at 0x000C0D00.
struct Rva000C0D00Less : _STL::less<AsciiString>
{
};

struct Rva000C0D00Value
{
	Rva000C0D00Value() {}
	float x;
	float y;
	float z;
};

namespace _STL
{
template <> class map<AsciiString, Rva000C0D00Value, Rva000C0D00Less,
	allocator<pair<const AsciiString, Rva000C0D00Value> > >
{
public:
	Rva000C0D00Value &operator[]( const AsciiString &key );
};
}

typedef _STL::map<AsciiString, Rva000C0D00Value, Rva000C0D00Less,
	_STL::allocator<_STL::pair<const AsciiString, Rva000C0D00Value> > > Rva000C0D00Map;

extern const StaticNameKey TheKey_InitialCameraPosition;
extern NameKeyGenerator *TheNameKeyGenerator;
WaypointMap *m_waypoints = 0;

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Counts as a use of v for the register allocator, but leaves no code.
#define KEEP_USE(v)              \
	{                            \
		if (v)                   \
			_ReadWriteBarrier(); \
		else                     \
			_ReadWriteBarrier(); \
	}

// ?update@WaypointMap@@QAEXXZ
void WaypointMap::update( void )
{
	if (!m_waypoints)
	{
		m_numStartSpots = 1;
		return;
	}

	this->clear();

	AsciiString startingCamName = TheNameKeyGenerator->keyToName(TheKey_InitialCameraPosition);
	WaypointMap::const_iterator it;
	WaypointMap *source = m_waypoints;
	it = source->find(startingCamName);
	if (it != source->end())
	{
		KEEP_USE(it._M_node)
		reinterpret_cast<Coord3D &>((*reinterpret_cast<Rva000C0D00Map *>(this))[startingCamName]) = it->second;
	}

	m_numStartSpots = 0;
	for (Int i = 0; i < 8; ++i)
	{
		startingCamName.format("Player_%d_Start", i + 1);
		const WaypointMap *waypoints = m_waypoints;
		WaypointMap::const_iterator start = waypoints->find(startingCamName);
		if (start == m_waypoints->end())
			break;
		reinterpret_cast<Coord3D &>((*reinterpret_cast<Rva000C0D00Map *>(this))[startingCamName]) = start->second;
		++m_numStartSpots;
	}
	m_numStartSpots = (_STL::max)(m_numStartSpots, 1);
}
