// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// ?handle@Gen0021CE60@@QAEXH@Z, retail 0x0021CE60 (214 bytes).
// Takes an object into a garrison: its contain module gets this container's
// callback, the object is entered in the tree at +0x9C4, hidden, removed from
// its old garrison point, given status 36 and moved to the container's
// position. The receiver's class name is not proven; +8 is read exactly like
// GarrisonContain::m_object (GarrisonContainTrackTargets.cpp).

// Nothing defines this name; its pin is the ILT entry below.

typedef bool Bool;
typedef unsigned int UnsignedInt;
typedef int Int;

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <map>
#include <bitset>

#include "../../../../../Libraries/Include/Lib/Coord3D.h"

// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
class Thing
{
public:
	void setPosition( const Coord3D *position );

private:
	unsigned char m_pad00[ 0x38 ];
public:
	Coord3D m_cachedPos;
};

class Drawable;
class Gen_00411DD0
{
public:
	void bfmeSet( bool value );
};

class HordeContainInterface;
class Gen0021CE60;

// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ContainModule.h
// Slot count and slot-26 signature match the proven declaration in
// ObjectTeamAndPlayer.cpp.
class ContainModuleInterface
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25();
	virtual HordeContainInterface *getHordeContainInterface();
	virtual void slot27(); virtual void slot28(); virtual void slot29();
	virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33();
	virtual void slot34(); virtual void slot35(); virtual void slot36(); virtual void slot37();
	virtual void slot38(); virtual void slot39(); virtual void slot40(); virtual void slot41();
	virtual void slot42(); virtual void slot43(); virtual void slot44(); virtual void slot45();
	virtual void slot46(); virtual void slot47(); virtual void slot48(); virtual void slot49();
	virtual void slot50(); virtual void slot51(); virtual void slot52(); virtual void slot53();
	virtual void slot54(); virtual void slot55(); virtual void slot56(); virtual void slot57();
	virtual void slot58(); virtual void slot59(); virtual void slot60(); virtual void slot61();
	virtual void slot62();
	virtual void slot63( void ( *callback )( int, Gen0021CE60 * ), Gen0021CE60 *self, int mask );	// +0xFC
	virtual void slot64();
	virtual void slot65();
};

// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/BitFlags.h
template <int NUMBITS>
class BitFlags
{
public:
	enum _dummy_kInit { kInit };
	BitFlags() { }
	BitFlags( _dummy_kInit, Int idx1 ) { m_bits.set( idx1 ); }
	void set( const BitFlags &other ) { m_bits |= other.m_bits; }
private:
	_STL::bitset<NUMBITS> m_bits;
};

typedef BitFlags<86> ObjectStatusMaskType;
#define MAKE_OBJECT_STATUS_MASK(k) ObjectStatusMaskType(ObjectStatusMaskType::kInit, (k))

extern "C" void __identifier("?handle@Gen001C9A10@@QAEXH@Z")() throw(...);
class Object
{
public:
	virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
	virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
	virtual void vf20(); virtual void vf24();
	virtual Drawable *getDrawable();
	void *unidentified_001BFE20( void ) const;
	void setStatus( const ObjectStatusMaskType &objectStatus, Bool set );
	__forceinline void clearCondition(Int condition)
	{
		union { void (*symbol)(); void (Object::*member)(Int); } call;
		call.symbol = &__identifier("?handle@Gen001C9A10@@QAEXH@Z");
		(this->*call.member)(condition);
	}

	unsigned char m_unmodelled_004[ 0x94 - 4 ];
	unsigned char m_flags94;			// +0x94, bit 0x20 tested
	unsigned char m_unmodelled_095[ 0x1fc - 0x95 ];
	ContainModuleInterface *m_contain;		// +0x1FC
};

// GarrisonContain's proven layout (GarrisonContainTrackTargets.cpp): only the
// one member this body reaches is redeclared here.
class GarrisonContain
{
	friend class Gen0021CE60;
protected:
	void removeObjectFromGarrisonPoint( Object *object, int index );
};

struct Rva0021BE20Value
{
	Rva0021BE20Value() : m_value( 0 ), m_flag( false ) { }
	int m_value;
	bool m_flag;
};

typedef _STL::pair<const unsigned int, Rva0021BE20Value> Rva0021BE20Pair;

typedef _STL::_Rb_tree<unsigned int,
	Rva0021BE20Pair,
	_STL::_Select1st<Rva0021BE20Pair>,
	_STL::less<unsigned int>,
	_STL::allocator<Rva0021BE20Pair> > Rva0021BE20Tree;
template<> Rva0021BE20Tree::iterator Rva0021BE20Tree::_M_insert(
	_STL::_Rb_tree_node_base *, _STL::_Rb_tree_node_base *,
	const Rva0021BE20Pair &, _STL::_Rb_tree_node_base *);

class Gen0021CE60
{
public:
	unsigned char m_pad00[ 8 ];
	Object *m_object;				// +8, matches GarrisonContain::m_object
	unsigned char m_pad0c[ 0x9c4 - 0xc ];
	Rva0021BE20Tree m_tree;			// +0x9C4

	void handle( int value );
};

// R1ForwardToStoredObject.cpp; already-landed forwarder this body registers
// as the hold module's callback (retail passes its address through the ILT
// thunk at 0x00033CA3).
void Rva0021A2D0( int value, Gen0021CE60 *target );

void Gen0021CE60::handle( int value )
{
	Object *obj = ( Object * )value;
	ContainModuleInterface *hold = obj->m_contain;

	if ( hold != 0 )
	{
		if ( obj->unidentified_001BFE20() != 0 )
		{
			hold->slot63( &Rva0021A2D0, this, 1 );
			hold->slot63( &Rva0021A2D0, this, 0x10 );
		}
	}
	if ( hold != 0 || !( obj->m_flags94 & 0x20 ) )
	{
		m_tree.insert_unique( Rva0021BE20Pair( ( unsigned int )obj, Rva0021BE20Value() ) );
	}

	reinterpret_cast<Gen_00411DD0 *>(obj->getDrawable())->bfmeSet( true );
	( ( GarrisonContain * )this )->removeObjectFromGarrisonPoint( obj, -1 );
	obj->setStatus( MAKE_OBJECT_STATUS_MASK( 36 ), true );
	obj->clearCondition( 9 );
	( ( Thing * )obj )->setPosition( &( ( Thing * )m_object )->m_cachedPos );
}
