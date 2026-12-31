// cl: /O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Include/Precompiled /D_STLP_NO_EXCEPTIONS
// stlport
//
// Constructor of one quarter of the large group audio grid at retail 0x003D28D0
// (549 bytes, ret 8), created four times by Rva003D2E00ElementCall::apply.  It
// divides the area between its corner and the source's extent into square cells and
// stores one record per cell: the cell's centre, no sounds and no neighbours yet.
// Rva003D2B80Child::update (Rva003D2B80ChildUpdate.cpp) links the neighbours later.
//
// The brackets in the centre sums set the order of the x87 additions between the
// stores of the empty record.
#include "PreRTS.h"
#include <vector>

extern "C" __declspec(dllimport) double __cdecl ceil( double value );

class Rva003D2B80Source
{
public:
	char m_pad00[0x0c];
	float m_step;
	char m_pad10[0x90];
	float m_extentX;
	float m_extentY;
};

struct Rva003D2B80Coord
{
	float m_x;
	float m_y;

	Rva003D2B80Coord() {}
	Rva003D2B80Coord( const float *point ) : m_x( point[0] ), m_y( point[1] ) {}
};

class Rva003CC890
{
public:
	void release();
};

extern "C" void __identifier("??0Rva003CC780Record@@QAE@ABU0@@Z")() throw(...);
// 0x003CC780 is the record's copy constructor (Rva003CC780RecordCopyConstructor.cpp).
class Rva003CC780CopyView
{
public:
	__forceinline void rva003CC780(const void *other)
	{
		union { void (*symbol)(); void (Rva003CC780CopyView::*member)(const void *); } call;
		call.symbol = &__identifier("??0Rva003CC780Record@@QAE@ABU0@@Z");
		(this->*call.member)(other);
	}
};

// The grid's cell record.  Its vector shares every body with the vector of
// ParkingPlaceBehavior::ParkingPlaceInfo, whose ledger rows carry that name, so the
// record is declared under it here; the fields are the ones this constructor writes.
// class-gate: allow ParkingPlaceBehavior record of a folded vector instantiation, not the behavior module
class ParkingPlaceBehavior
{
public:
	struct ParkingPlaceInfo
	{
		float m_centerX;
		float m_centerY;
		Rva003D2B80Source *m_source;
		void *m_ownedAudio;
		ParkingPlaceInfo *m_neighbors[8];
		int m_30;
		int m_34;
		unsigned char m_refCount;
		unsigned char m_nullCount;

		__forceinline ParkingPlaceInfo( const Rva003D2B80Coord &center, Rva003D2B80Source *source ) :
			m_centerX( center.m_x ), m_centerY( center.m_y ), m_source( source ), m_ownedAudio( 0 ),
			m_30( 0 ), m_34( 0 ), m_refCount( 0 ), m_nullCount( 8 )
		{
			memset( m_neighbors, 0, sizeof( m_neighbors ) );
		}
		__forceinline ParkingPlaceInfo( const ParkingPlaceInfo &other )
		{
			((Rva003CC780CopyView *)this)->rva003CC780( &other );
		}
		__forceinline ~ParkingPlaceInfo() { ((Rva003CC890 *)this)->release(); }
	};
};
typedef ParkingPlaceBehavior::ParkingPlaceInfo Rva003D2B80Entry;
typedef _STL::vector<Rva003D2B80Entry> Rva003D2B80Entries;

class Rva003D2B80Child
{
public:
	Rva003D2B80Child( Rva003D2B80Source *source, float *corner );

private:
	Rva003D2B80Coord m_corner;
	Rva003D2B80Entries m_entries;
	Rva003D2B80Source *m_source;
	int m_countX;
};

Rva003D2B80Child::Rva003D2B80Child( Rva003D2B80Source *source, float *corner ) :
	m_corner( corner )
{
	m_source = source;
	float step = source->m_step;
	const float scale = 1.0f / step;
	m_countX = fast_float2long_round( (float)ceil( (source->m_extentX - corner[0]) * scale ) );
	int countY = fast_float2long_round( (float)ceil( (source->m_extentY - corner[1]) * scale ) );
	m_entries.reserve( m_countX * countY );

	Rva003D2B80Coord center;
	for( int y = 0; y < countY; ++y )
	{
		center.m_y = (y * step + corner[1]) + step * 0.5f;
		for( int x = 0; x < m_countX; ++x )
		{
			center.m_x = (x * step) + step * 0.5f + corner[0];
			m_entries.push_back( Rva003D2B80Entry( center, source ) );
		}
	}
}
