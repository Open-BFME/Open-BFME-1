// cl: /DNDEBUG /MD /EHs-c-
//
// Retail 0x00064BF0. Looks a time up in a sorted tree of curve keys. Outside
// the keyed range it copies the nearest key and returns false. Between two
// keys it eases the time with their tangents and blends the four surrounding
// keys with a Catmull-Rom curve. The class and member names come from the
// addresses, since no original name is known.

namespace _STL
{
struct _Rb_tree_node_base
{
	int _M_color;
	_Rb_tree_node_base *_M_parent;
	_Rb_tree_node_base *_M_left;
	_Rb_tree_node_base *_M_right;
};

template <class _Dummy> struct _Rb_global
{
	static _Rb_tree_node_base *_M_increment( _Rb_tree_node_base *node );
	static _Rb_tree_node_base *_M_decrement( _Rb_tree_node_base *node );
};
}

struct Rva000643F0Triple
{
	float x;
	float y;
	float z;
};

struct Rva00064410Point
{
	float x;
	float y;
	float z;
};

class Rva000643F0Value
{
public:
	Rva000643F0Triple *copyTo( Rva000643F0Triple *out ) const;
};

class Rva00063F90Blend : public Rva000643F0Value
{
public:
	float eval() const;
};

class Rva00063FD0Blend : public Rva00063F90Blend
{
public:
	float eval() const;
};

// One curve key: a position, a fourth channel, two ease weights and the time.
// The bases hold no data; they only name the helpers that read a key.
class Rva000643C0Value : public Rva00063FD0Blend
{
public:
	Rva000643C0Value( void *time );

	float m_x;
	float m_y;
	float m_z;
	float m_w;
	float m_easeOut;
	float m_easeIn;
	unsigned int m_time;
};

typedef Rva000643C0Value Rva00064BF0Value;

typedef _STL::_Rb_global<bool> TreeStep;

struct BfmeNodeZA : public _STL::_Rb_tree_node_base
{
	Rva00064BF0Value m_value;
};

struct BfmeWantZA : public Rva00064BF0Value
{
	BfmeWantZA( unsigned int time ) : Rva00064BF0Value( (void *)time ) {}
};

struct BfmeIterZA
{
	BfmeNodeZA *m_node;
};

class BfmeTreeZA
{
public:
	BfmeIterZA bfmeLowerZA( const BfmeWantZA *want ) const;

	BfmeNodeZA *m_header;
	unsigned int m_count;
};

class Rva00064BF0Tree
{
public:
	bool rva00064BF0( unsigned int time, Rva00064BF0Value *out );

private:
	BfmeTreeZA m_tree;
};

// The iterator steps, which retail calls out of line.
struct Rva00064140Iterator
{
	Rva00064140Iterator( BfmeNodeZA *node ) : m_node( node ) {}
	Rva00064140Iterator &rva00064140();
	Rva00064140Iterator &rva00064160();

	BfmeNodeZA *m_node;
};

inline __declspec(noinline) Rva00064140Iterator &Rva00064140Iterator::rva00064140()
{
	m_node = (BfmeNodeZA *)TreeStep::_M_increment( m_node );
	return *this;
}

inline __declspec(noinline) Rva00064140Iterator &Rva00064140Iterator::rva00064160()
{
	m_node = (BfmeNodeZA *)TreeStep::_M_decrement( m_node );
	return *this;
}

// The first entry that is not below the wanted time.
inline __declspec(noinline) BfmeIterZA BfmeTreeZA::bfmeLowerZA( const BfmeWantZA *want ) const
{
	BfmeNodeZA *found = m_header;
	BfmeNodeZA *node = (BfmeNodeZA *)m_header->_M_parent;
	while( node )
	{
		if( node->m_value.m_time >= want->m_time )
		{
			found = node;
			node = (BfmeNodeZA *)node->_M_left;
		}
		else
			node = (BfmeNodeZA *)node->_M_right;
	}
	BfmeIterZA result;
	result.m_node = found;
	return result;
}

float bfmeBezier( float p0, float p1, float p2, float p3, float t );

struct Rva00064410Catmull
{
	static float evaluate( float p0, float p1, float p2, float p3, float t );
};

// Retail 0x00063F10. The body is visible here because retail keeps the output
// pointer in ecx across the call, which this function never touches.
__declspec(noinline) float Rva00064410Catmull::evaluate( float p0, float p1, float p2, float p3, float t )
{
	return ( ( ( ( p1 * 3.0f - p0 - p2 * 3.0f + p3 ) * t
		+ ( p0 + p0 - p1 * 5.0f + p2 * 4.0f - p3 ) ) * t
		+ ( p2 - p0 ) ) * t
		+ ( p1 + p1 ) ) * 0.5f;
}

void calc( Rva00064410Point *out, const Rva00064410Point *p0, const Rva00064410Point *p1,
	const Rva00064410Point *p2, const Rva00064410Point *p3, float t );

// calc leaves its output pointer in eax and retail reads it from there.
typedef Rva00064410Point *( *Rva00064410CalcFunc )( Rva00064410Point *out, const Rva00064410Point *p0,
	const Rva00064410Point *p1, const Rva00064410Point *p2, const Rva00064410Point *p3, float t );

bool Rva00064BF0Tree::rva00064BF0( unsigned int time, Rva00064BF0Value *out )
{
	if( m_tree.m_count == 0 )
		return false;

	BfmeNodeZA *first = (BfmeNodeZA *)m_tree.m_header->_M_left;
	if( time <= first->m_value.m_time )
	{
		*out = first->m_value;
		return false;
	}

	BfmeNodeZA *last = (BfmeNodeZA *)TreeStep::_M_decrement( m_tree.m_header );
	if( time > last->m_value.m_time )
	{
		*out = last->m_value;
		return false;
	}

	BfmeWantZA want( time );
	BfmeIterZA it = m_tree.bfmeLowerZA( &want );
	BfmeNodeZA *next = it.m_node;
	if( next == first )
	{
		*out = first->m_value;
		return false;
	}
	if( next == m_tree.m_header )
	{
		*out = last->m_value;
		return false;
	}

	it.m_node = (BfmeNodeZA *)TreeStep::_M_decrement( next );
	BfmeNodeZA *prev = it.m_node;

	Rva00064140Iterator before( it.m_node );
	if( prev != first )
		before.rva00064160();

	Rva00064140Iterator after( next );
	if( next != last )
		after.rva00064140();

	const Rva00064BF0Value &from = prev->m_value;
	const Rva00064BF0Value &to = next->m_value;
	float t = bfmeBezier( 0.0f, from.eval(), to.Rva00063F90Blend::eval(), 1.0f,
		(float)( time - prev->m_value.m_time ) / (float)( next->m_value.m_time - prev->m_value.m_time ) );

	Rva000643F0Triple p0, p1, p2, p3;
	Rva00064410Point position;
	*(Rva00064410Point *)out = *( (Rva00064410CalcFunc)calc )( &position,
		(Rva00064410Point *)before.m_node->m_value.copyTo( &p0 ), (Rva00064410Point *)prev->m_value.copyTo( &p1 ),
		(Rva00064410Point *)next->m_value.copyTo( &p2 ), (Rva00064410Point *)after.m_node->m_value.copyTo( &p3 ), t );
	out->m_w = Rva00064410Catmull::evaluate( before.m_node->m_value.m_w, prev->m_value.m_w,
		next->m_value.m_w, after.m_node->m_value.m_w, t );
	out->m_time = time;
	return true;
}
