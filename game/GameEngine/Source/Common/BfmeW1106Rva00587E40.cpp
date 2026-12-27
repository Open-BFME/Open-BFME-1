// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// ?rva00587E40@BfmeW1106@@QAEXPAURva00587E40Key@@HH@Z, retail 0x00587E40 (477 bytes, ret 0Ch).
// Owner: the body calls the matched BfmeW1106::bfmeGo1106B (0x00586360) on its own receiver, and
// that method walks the same record tree at +0x24. The names here are address-derived.
//
// It takes the next record number, asks the region table for the key's map position, reads the
// ground height there, and files a new record under that number. It then indexes the key to the
// number. If that second insertion throws, the catch block at 0x0058801D takes the record out
// again and rethrows.

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <vector>
#include <map>

template <int Bits> class BitFlags;

class Rva003C9530Key
{
};

class Rva003C9530Owner
{
public:
	bool updateStatus( Rva003C9530Key *key, BitFlags<45> *status );
};

class Glo012F1028Type
{
public:
	unsigned char m_unmodelled_00[ 0x28 ];
	Rva003C9530Owner *m_regions;					// +0x28
};
extern "C" Glo012F1028Type *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");				// 0x012F1028
#define Glo012F1028 __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")

struct BfmeCoordESM
{
	BfmeCoordESM() {}
	BfmeCoordESM( const BfmeCoordESM &other ) throw() : m_x( other.m_x ), m_y( other.m_y ) {}
	float m_x;
	float m_y;
};

class BfmeHostESM
{
public:
	char bfmeRunESM( BfmeCoordESM position, float *height );
};
extern "C" BfmeHostESM *__identifier("?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A");					// 0x012F7048
#define g_bfmeStateDF __identifier("?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A")

extern int g_bfmeRingReset;							// 0x012F4B7C

struct Rva00587E40Position
{
	BfmeCoordESM m_xy;
	float m_z;
};

class ThingTemplate {};
struct Rva00587E40Key : public ThingTemplate
{
	unsigned char m_unmodelled_00[ 4 ];
	Rva003C9530Key m_name;							// +0x04
};

// 0x3C bytes; the out-of-line copy constructor is 0x00587050.
struct Rva00587A60Value
{
	Rva00587A60Value( Rva00587E40Key *key, const Rva00587E40Position &position, int start, int first, int second )
		: m_key( key ), m_position( position ), m_1C( 0 ), m_start( start ), m_24( false ),
		m_28( 0 ), m_2C( 0 ), m_30( 0 ), m_first( first ), m_second( second )
	{
	}
	Rva00587A60Value( const Rva00587A60Value &other );

private:
	Rva00587E40Key *m_key;
	Rva00587E40Position m_position;					// +0x04
	_STL::vector<int> m_items;						// +0x10
	int m_1C;
	int m_start;									// +0x20
	bool m_24;
	int m_28;
	int m_2C;
	int m_30;
	int m_first;									// +0x34
	int m_second;									// +0x38
};

typedef _STL::map<int, Rva00587A60Value> Rva00587E40Records;
typedef _STL::pair<const int, Rva00587A60Value> Rva00587A60Pair;
typedef _STL::_Rb_tree<int, Rva00587A60Pair, _STL::_Select1st<Rva00587A60Pair>,
	_STL::less<int>, _STL::allocator<Rva00587A60Pair> > Rva00587A60Tree;

// RvaTreeInsertUniqueSigned.cpp owns the verified insertion; the removal is 0x00587750.
template <>
void Rva00587E40Records::erase( Rva00587A60Tree::iterator );
template <>
_STL::pair<Rva00587A60Tree::iterator, bool> Rva00587A60Tree::insert_unique( const Rva00587A60Pair & );

// zhstl_007.cpp gives the map at 0x005874C0 this comparator and key type.
struct Gen_lt_005874c0 : public _STL::less<const ThingTemplate *> {};
typedef _STL::map<const ThingTemplate *, int, Gen_lt_005874c0> Rva00587E40Ids;

extern void j_000196b4();		// ILT to make_pair 0x00587550

class BfmeW1106
{
public:
	int bfmeGo1106B();
	void rva00587E40( Rva00587E40Key *key, int first, int second );

private:
	unsigned char m_unmodelled_00[ 0x18 ];
	Rva00587E40Ids m_ids;							// +0x18
	Rva00587E40Records m_records;					// +0x24
};

void BfmeW1106::rva00587E40( Rva00587E40Key *key, int first, int second )
{
	int id = g_bfmeRingReset++;

	BfmeCoordESM location;
	Rva003C9530Owner *regions = Glo012F1028->m_regions;
	regions->updateStatus( &key->m_name, (BitFlags<45> *)&location );

	Rva00587E40Position position;
	position.m_xy = location;
	g_bfmeStateDF->bfmeRunESM( location, &position.m_z );

	typedef _STL::pair<int, Rva00587A60Value> (*MakePair)( const int &, const Rva00587A60Value & );
	_STL::pair<Rva00587E40Records::iterator, bool> result = m_records.insert(
		((MakePair)j_000196b4)( id, Rva00587A60Value( key, position, bfmeGo1106B(), first, second ) ) );

	try
	{
		m_ids[ key ] = id;
	}
	catch( ... )
	{
		m_records.erase( result.first );
		throw;
	}
}
